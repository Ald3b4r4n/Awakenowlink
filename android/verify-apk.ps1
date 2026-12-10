param(
    [string] $Apk,
    [string] $Sdk = $env:ANDROID_HOME
)

$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
if (-not $Apk) {
    $latest = Get-ChildItem -Path "$repo/dist/Awakenowlink-*-arm64.apk" -File |
        Sort-Object LastWriteTime -Descending | Select-Object -First 1
    if (-not $latest) { throw 'Build an Awakenowlink APK first.' }
    $Apk = $latest.FullName
}
$Apk = (Resolve-Path -LiteralPath $Apk).Path
if (-not $Sdk) { $Sdk = 'D:/Android_SDK' }
if (-not $env:JAVA_HOME) {
    $jdk = Get-ChildItem -Directory (Join-Path $Sdk 'jdk17') -ErrorAction SilentlyContinue |
        Where-Object { Test-Path (Join-Path $_.FullName 'bin/java.exe') } | Select-Object -First 1
    if ($jdk) { $env:JAVA_HOME = $jdk.FullName }
}
$buildTools = Get-ChildItem -Directory (Join-Path $Sdk 'build-tools') |
    Where-Object { Test-Path (Join-Path $_.FullName 'apksigner.bat') } |
    Sort-Object { [version] $_.Name } | Select-Object -Last 1
if (-not $buildTools) { throw 'Android build-tools with apksigner are required.' }

& "$($buildTools.FullName)/apksigner.bat" verify --verbose $Apk
if ($LASTEXITCODE) { throw 'APK signature verification failed.' }
& "$($buildTools.FullName)/zipalign.exe" -c -P 16 4 $Apk
if ($LASTEXITCODE) { throw 'APK alignment verification failed.' }

$badging = & "$($buildTools.FullName)/aapt.exe" dump badging $Apk
if ($LASTEXITCODE -or -not ($badging -match "^package: name='com\.awakenowlink\.android'") -or
    -not ($badging -match "^application-label:'Awakenowlink'$") -or
    -not ($badging -match "^native-code: 'arm64-v8a'$")) {
    throw 'The APK package, name or ABI is incorrect.'
}
$badging | Select-String '^package:|^application-label:|^native-code:'

$gitBin = Split-Path (Get-Command git.exe).Source
$bash = Join-Path $gitBin '../bin/bash.exe'
if (-not (Test-Path $bash)) { $bash = Join-Path $gitBin 'bash.exe' }
$env:TMPDIR = Join-Path $repo '.local-build'
$env:TEMP = $env:TMPDIR
$env:TMP = $env:TMPDIR
& $bash "$repo/tools/check_apk.sh" $Apk
if ($LASTEXITCODE) { throw 'Unexpected files in the APK.' }
python "$repo/tools/notices.py" package $Apk
if ($LASTEXITCODE) { throw 'APK notices verification failed.' }
