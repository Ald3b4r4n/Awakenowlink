param(
    [ValidatePattern('^[0-9A-Za-z][0-9A-Za-z.-]*$')]
    [string] $Version = '0.2.6',
    [ValidateRange(1, 2100000000)]
    [int] $VersionCode = 2006,
    [switch] $Offline
)

$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
if ([IO.Path]::GetPathRoot($repo) -ine 'D:\') {
    throw 'This build must run from a checkout on drive D:.'
}
if (-not $env:ANDROID_HOME -or [IO.Path]::GetPathRoot($env:ANDROID_HOME) -ine 'D:\') {
    throw 'Set ANDROID_HOME to the Android SDK on drive D:.'
}
if (-not (Test-Path "$PSScriptRoot/deps/out/lib/libSDL3.so")) {
    throw 'Prepare the Android dependencies described in docs/android.md first.'
}

$work = Join-Path $repo '.local-build'
$out = Join-Path $repo 'dist'
$env:GRADLE_USER_HOME = Join-Path $work 'gradle'
$env:ANDROID_USER_HOME = Join-Path $work 'android-home'
$env:TEMP = Join-Path $work 'tmp'
$env:TMP = $env:TEMP
$env:JAVA_TOOL_OPTIONS = '-Djava.io.tmpdir="' + $env:TEMP + '"'
$env:LARECOMP_VERSION_NAME = $Version
$env:LARECOMP_VERSION_CODE = [string] $VersionCode
New-Item -Force -ItemType Directory $out,$env:TEMP,$env:ANDROID_USER_HOME | Out-Null

if (-not $env:LARECOMP_KEYSTORE) {
    $env:LARECOMP_KEYSTORE = Join-Path $work 'awakenowlink.jks'
    $env:LARECOMP_KEYSTORE_PASSWORD = 'android'
    if (-not (Test-Path -LiteralPath $env:LARECOMP_KEYSTORE)) {
        $keytool = Join-Path $env:JAVA_HOME 'bin/keytool.exe'
        $keyArgs = @('-genkeypair', '-keystore', $env:LARECOMP_KEYSTORE, '-storepass', 'android', '-keypass', 'android',
                     '-alias', 'lasrecomp', '-keyalg', 'RSA', '-keysize', '2048', '-validity', '10000',
                     '-dname', 'CN=Awakenowlink Local')
        & $keytool @keyArgs
        if ($LASTEXITCODE) { throw 'Key generation failed.' }
    }
}

$gradleFlags = @()
if ($Offline) { $gradleFlags += '--offline' }
& "$PSScriptRoot/gradlew.bat" @gradleFlags -p $PSScriptRoot ':app:assembleRelease' --no-daemon --console=plain --max-workers=8
if ($LASTEXITCODE) { throw 'Gradle failed. Build output has been kept for diagnosis.' }

$art = $env:AWAKENOWLINK_ART_DIR
$edition = if ($art -and ((Test-Path -LiteralPath (Join-Path $art 'icon.png')) -or
                         (Test-Path -LiteralPath (Join-Path $art 'wallpaper.png')))) { '-personal' } else { '' }
$apk = Join-Path $out "Awakenowlink-$Version$edition-arm64.apk"
$builtApk = Join-Path $PSScriptRoot 'app/build/outputs/apk/release/app-release.apk'
$signer = Get-ChildItem -Path (Join-Path $env:ANDROID_HOME 'build-tools/*/apksigner.bat') -File |
    Sort-Object { [version] $_.Directory.Name } | Select-Object -Last 1
if (-not $signer) { throw 'Android build-tools with apksigner are required.' }
& $signer.FullName verify $builtApk
if ($LASTEXITCODE) { throw 'APK signature verification failed.' }
Copy-Item -LiteralPath $builtApk -Destination $apk -Force

# Keep the SDK, dependency inputs, Gradle downloads and signing key for future builds.
foreach ($relative in @('android\app\build', 'android\app\.cxx', 'android\build', 'android\.gradle', '.local-build\tmp')) {
    $expected = Join-Path $repo $relative
    if (Test-Path -LiteralPath $expected) {
        $resolved = (Resolve-Path -LiteralPath $expected).Path
        if ($resolved -ine $expected -or -not $resolved.StartsWith("$repo\", [StringComparison]::OrdinalIgnoreCase)) {
            throw "Unexpected cleanup path: $resolved"
        }
        Remove-Item -LiteralPath $resolved -Recurse -Force
    }
}

Get-FileHash -Algorithm SHA256 -LiteralPath $apk

# Only rotate artifacts after the new APK is signed and copied to dist.
$dist = Get-Item -LiteralPath $out
if ($dist.FullName -ine $out -or ($dist.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
    throw "Unexpected APK cleanup path: $($dist.FullName)"
}
Get-ChildItem -LiteralPath $dist.FullName -File -Filter 'Awakenowlink-*-arm64.apk' |
    Where-Object { $_.FullName -ine $apk -and $_.Name -match '^Awakenowlink-[0-9A-Za-z][0-9A-Za-z.-]*-arm64\.apk$' } |
    ForEach-Object { Remove-Item -LiteralPath $_.FullName }
