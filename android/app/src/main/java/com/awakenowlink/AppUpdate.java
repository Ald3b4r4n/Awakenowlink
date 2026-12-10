package com.awakenowlink;

import android.app.AlertDialog;
import android.app.PendingIntent;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageInfo;
import android.content.pm.PackageInstaller;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Build;
import android.provider.Settings;
import android.widget.Toast;

import org.json.JSONArray;
import org.json.JSONObject;

import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.util.Arrays;
import java.util.concurrent.atomic.AtomicBoolean;

/** Checks stable releases and delegates installation to Android. */
public final class AppUpdate {
    private static final String REPO = "Ald3b4r4n/Awakenowlink";
    private static final int MAX_APK_SIZE = 250 * 1024 * 1024;
    private final AwakenowlinkActivity activity;
    private final AtomicBoolean working = new AtomicBoolean();
    private Release permissionPending;

    private record Release(String tag, String digest, int size, int versionCode) {}

    AppUpdate(AwakenowlinkActivity activity) { this.activity = activity; }

    private static HttpURLConnection get(String url) throws IOException {
        HttpURLConnection conn = (HttpURLConnection) new URL(url).openConnection();
        conn.setConnectTimeout(10000);
        conn.setReadTimeout(25000);
        conn.setRequestProperty("User-Agent", "Awakenowlink-Android");
        return conn;
    }

    private static Release latest() throws Exception {
        HttpURLConnection conn = get("https://api.github.com/repos/" + REPO + "/releases/latest");
        conn.setRequestProperty("Accept", "application/vnd.github+json");
        try {
            if (conn.getResponseCode() == 404) return null;
            JSONObject info;
            try (InputStream in = conn.getInputStream(); ByteArrayOutputStream json = new ByteArrayOutputStream()) {
                byte[] buffer = new byte[8192];
                for (int n; (n = in.read(buffer)) != -1; ) {
                    if (json.size() + n > 1024 * 1024) throw new IOException("Release metadata is too large");
                    json.write(buffer, 0, n);
                }
                info = new JSONObject(new String(json.toByteArray(), StandardCharsets.UTF_8));
            }
            String tag = info.getString("tag_name");
            if (!tag.matches("v[0-9]{1,3}\\.[0-9]{1,3}\\.[0-9]{1,3}")) return null;
            String[] version = tag.substring(1).split("\\.");
            int code = 1000000 * Integer.parseInt(version[0]) + 1000 * Integer.parseInt(version[1]) +
                       Integer.parseInt(version[2]);
            if (code <= BuildConfig.VERSION_CODE) return null;
            String name = "Awakenowlink-" + tag.substring(1) + "-arm64.apk";
            JSONArray assets = info.getJSONArray("assets");
            for (int i = 0; i < assets.length(); i++) {
                JSONObject asset = assets.getJSONObject(i);
                if (!name.equals(asset.optString("name"))) continue;
                int bytes = asset.getInt("size");
                String digest = asset.optString("digest");
                if (bytes <= 0 || bytes > MAX_APK_SIZE || !digest.matches("sha256:[0-9a-f]{64}"))
                    throw new IOException("Invalid release metadata");
                return new Release(tag, digest.substring(7), bytes, code);
            }
            return null;
        } finally {
            conn.disconnect();
        }
    }

    void check(boolean manual) {
        if (!working.compareAndSet(false, true)) return;
        new Thread(() -> {
            try {
                Release release = latest();
                if (release == null) { if (manual) message("Awakenowlink is up to date."); return; }
                activity.runOnUiThread(() -> {
                    if (!active()) return;
                    new AlertDialog.Builder(activity).setTitle("Awakenowlink " + release.tag())
                        .setMessage("Download and install the update?")
                        .setNegativeButton(android.R.string.cancel, null)
                        .setPositiveButton("Download", (dialog, which) -> install(release))
                        .show();
                });
            } catch (Exception e) {
                if (manual) message("Could not check for updates.");
            } finally {
                working.set(false);
            }
        }, "app-update-check").start();
    }

    private boolean active() { return !activity.isFinishing() && !activity.isDestroyed(); }

    void resume() {
        if (permissionPending == null) return;
        Release release = permissionPending;
        permissionPending = null;
        if (activity.getPackageManager().canRequestPackageInstalls()) install(release);
    }

    private void install(Release release) {
        if (!activity.getPackageManager().canRequestPackageInstalls()) {
            permissionPending = release;
            activity.startActivity(new Intent(Settings.ACTION_MANAGE_UNKNOWN_APP_SOURCES,
                                             Uri.parse("package:" + activity.getPackageName())));
            return;
        }
        if (!working.compareAndSet(false, true)) return;
        message("Downloading Awakenowlink update…");
        new Thread(() -> {
            File file = null;
            try {
                file = File.createTempFile("update-", ".apk", activity.getCacheDir());
                download(release, file);
                installVerified(release, file);
            } catch (Exception e) {
                message("The update could not be verified or installed.");
            } finally {
                if (file != null) file.delete();
                working.set(false);
            }
        }, "app-update-download").start();
    }

    private static void download(Release release, File file) throws Exception {
        String version = release.tag().substring(1);
        String name = "Awakenowlink-" + version + "-arm64.apk";
        HttpURLConnection conn = get("https://github.com/" + REPO + "/releases/download/" + release.tag() + "/" + name);
        MessageDigest sha = MessageDigest.getInstance("SHA-256");
        int total = 0;
        try (InputStream in = conn.getInputStream(); OutputStream out = new FileOutputStream(file)) {
            byte[] buf = new byte[1 << 16];
            for (int n; (n = in.read(buf)) != -1; ) {
                total += n;
                if (total > release.size()) throw new IOException("Unexpected APK size");
                sha.update(buf, 0, n);
                out.write(buf, 0, n);
            }
        } finally {
            conn.disconnect();
        }
        StringBuilder digest = new StringBuilder(64);
        for (byte b : sha.digest()) {
            digest.append(Character.forDigit((b >> 4) & 15, 16)).append(Character.forDigit(b & 15, 16));
        }
        if (total != release.size() || !release.digest().contentEquals(digest))
            throw new IOException("APK digest did not match");
    }

    private void installVerified(Release release, File file) throws Exception {
        PackageManager pm = activity.getPackageManager();
        String name = activity.getPackageName();
        PackageInfo installed = pm.getPackageInfo(name, PackageManager.GET_SIGNING_CERTIFICATES);
        PackageInfo update = pm.getPackageArchiveInfo(file.getAbsolutePath(), PackageManager.GET_SIGNING_CERTIFICATES);
        if (update == null || !name.equals(update.packageName) || update.getLongVersionCode() != release.versionCode() ||
                update.getLongVersionCode() <= installed.getLongVersionCode() || update.signingInfo == null ||
                !Arrays.equals(installed.signingInfo.getApkContentsSigners(), update.signingInfo.getApkContentsSigners()))
            throw new IOException("Incorrect update identity");

        PackageInstaller installer = pm.getPackageInstaller();
        PackageInstaller.SessionParams params = new PackageInstaller.SessionParams(PackageInstaller.SessionParams.MODE_FULL_INSTALL);
        params.setAppPackageName(name);
        params.setSize(file.length());
        if (Build.VERSION.SDK_INT >= 31) params.setRequireUserAction(PackageInstaller.SessionParams.USER_ACTION_REQUIRED);
        int sessionId = installer.createSession(params);
        boolean committed = false;
        try (PackageInstaller.Session session = installer.openSession(sessionId)) {
            try (InputStream in = new FileInputStream(file); OutputStream out = session.openWrite("base.apk", 0, file.length())) {
                byte[] buffer = new byte[1 << 16];
                for (int n; (n = in.read(buffer)) != -1; ) out.write(buffer, 0, n);
                session.fsync(out);
            }
            Intent callback = new Intent(activity, InstallResult.class);
            session.commit(PendingIntent.getBroadcast(activity, sessionId, callback,
                PendingIntent.FLAG_UPDATE_CURRENT | PendingIntent.FLAG_MUTABLE).getIntentSender());
            committed = true;
        } finally {
            if (!committed) installer.abandonSession(sessionId);
        }
    }

    private void message(String text) {
        activity.runOnUiThread(() -> { if (active()) Toast.makeText(activity, text, Toast.LENGTH_LONG).show(); });
    }

    public static final class InstallResult extends BroadcastReceiver {
        @Override public void onReceive(Context context, Intent result) {
            int status = result.getIntExtra(PackageInstaller.EXTRA_STATUS, PackageInstaller.STATUS_FAILURE);
            if (status == PackageInstaller.STATUS_PENDING_USER_ACTION) {
                Intent prompt = result.getParcelableExtra(Intent.EXTRA_INTENT);
                if (prompt != null) context.startActivity(prompt.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK));
            } else if (status != PackageInstaller.STATUS_SUCCESS) {
                Toast.makeText(context, "Awakenowlink update was not installed.", Toast.LENGTH_LONG).show();
            }
        }
    }
}
