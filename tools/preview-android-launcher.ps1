param(
    [ValidateSet('launcher', 'setup', 'shots')]
    [string] $Scenario = 'launcher',
    [string] $Version = '0.2.2',
    [string] $Artwork = $env:AWAKENOWLINK_ART_DIR
)

$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$work = Join-Path $repo '.local-build/preview'
$out = Join-Path $repo 'dist'
$imgui = Join-Path $repo 'third_party/imgui'
$font = Join-Path $repo 'third_party/fonts/Baloo2/Baloo2-SemiBold.ttf'
$art = if ($Artwork) { $Artwork } else { Join-Path $repo 'android/artwork' }
$edition = if ($Artwork) { 'personal' } else { 'public' }
$wallpaper = Join-Path $art 'wallpaper.png'
New-Item -ItemType Directory -Force $work,$out | Out-Null
$env:TEMP = $work
$env:TMP = $work
$sdl = Join-Path $work 'SDL3-3.4.16'
if (-not (Test-Path "$sdl/lib/x64/SDL3.lib")) {
    $zip = Join-Path $work 'sdl.zip'
    Invoke-WebRequest 'https://github.com/libsdl-org/SDL/releases/download/release-3.4.16/SDL3-devel-3.4.16-VC.zip' -OutFile $zip
    Expand-Archive -LiteralPath $zip -DestinationPath $work -Force
    Remove-Item -LiteralPath $zip
}
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'Visual Studio Build Tools with MSVC x64 are required to render the preview.' }
$vcvars = Join-Path $vs 'VC/Auxiliary/Build/vcvars64.bat'
$sources = @("$repo/tools/preview-android-launcher.cpp", "$imgui/imgui.cpp", "$imgui/imgui_draw.cpp",
             "$imgui/imgui_tables.cpp", "$imgui/imgui_widgets.cpp", "$imgui/backends/imgui_impl_sdlrenderer3.cpp")
$sources = ($sources | ForEach-Object { '"' + $_ + '"' }) -join ' '
$command = Join-Path $work 'compile.cmd'
@(
    '@echo off'
    "call `"$vcvars`" >nul || exit /b 1"
    "cl /nologo /EHsc /std:c++17 /O2 /utf-8 /I`"$repo`" /I`"$imgui`" /I`"$imgui/backends`" /I`"$sdl/include`" $sources /link /OUT:preview.exe `"$sdl/lib/x64/SDL3.lib`""
) | Set-Content -LiteralPath $command
Copy-Item -LiteralPath "$sdl/lib/x64/SDL3.dll" -Destination $work -Force
Push-Location -LiteralPath $work
try {
    & $env:ComSpec /d /c compile.cmd
    if ($LASTEXITCODE) { throw 'Launcher preview compilation failed.' }
    $scenarios = if ($Scenario -eq 'shots') { @('launcher', 'setup') } else { @($Scenario) }
    foreach ($mode in $scenarios) {
        & ./preview.exe $mode $font "$work/$mode.bmp" $wallpaper $Version $edition
        if ($LASTEXITCODE) { throw 'Launcher preview rendering failed.' }
        python -c 'from PIL import Image; import sys; Image.open(sys.argv[1]).save(sys.argv[2])' "$work/$mode.bmp" "$out/$mode-$edition.png"
        if ($LASTEXITCODE) { throw 'PNG export failed.' }
        Get-Item -LiteralPath "$out/$mode-$edition.png"
    }
} finally {
    Pop-Location
}
