# Compiles the winget/direct-download installer (scripts\PdfSideViewer.iss)
# into build\PdfSideViewer-Setup-<platform>.exe, one per architecture (the two
# share an AppId, so the native ARM64 setup upgrades an emulated x64 install in
# place). Build Release for that platform first. The version is read from
# app\res\resource.h so it can never drift from VERSIONINFO.
#
# Needs Inno Setup 6.3 or newer: "x64compatible" does not exist before it.
param(
    # Plain strings, normalized by Expand-PlatformList: through `pwsh script.ps1`
    # the -File host cannot pass an array, so -Platforms x64,ARM64 arrives as one
    # literal that a [ValidateSet] would reject. See scripts\vs-tools.ps1.
    [string[]]$Platforms
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'vs-tools.ps1')

$root = Split-Path $PSScriptRoot -Parent
$Platforms = @(Expand-PlatformList $Platforms)

foreach ($platform in $Platforms) {
    $exe = Join-Path $root "build\$platform\Release\PdfSideViewer.exe"
    if (-not (Test-Path $exe)) {
        Write-Error "Build Release $platform first: $exe not found"
        exit 1
    }
}

# ISCC: winget installs per-user, the classic setup per-machine.
$iscc = @(
    "$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe",
    "$env:ProgramFiles\Inno Setup 6\ISCC.exe",
    "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe"
) | Where-Object { Test-Path $_ } | Select-Object -First 1
if (-not $iscc) { $iscc = (Get-Command iscc -ErrorAction SilentlyContinue).Source }
if (-not $iscc) {
    Write-Error 'Inno Setup 6 not found (winget install JRSoftware.InnoSetup)'
    exit 1
}

$resource = Get-Content (Join-Path $root 'app\res\resource.h') -Raw
$ver = @{}
foreach ($part in 'MAJOR', 'MINOR', 'PATCH', 'BUILD') {
    if ($resource -notmatch "#define PSV_VERSION_$part (\d+)") {
        Write-Error "PSV_VERSION_$part not found in resource.h"
        exit 1
    }
    $ver[$part] = [int]$Matches[1]
}
$appVersion = '{0}.{1}.{2}' -f $ver.MAJOR, $ver.MINOR, $ver.PATCH
$fileVersion = "$appVersion.$($ver.BUILD)"

foreach ($platform in $Platforms) {
    # "x64os" and not "x64compatible": the latter is TRUE on ARM64, since that is
    # exactly where x64 runs emulated, and with a shared AppId plus ignoreversion
    # it lets the x64 setup REPLACE a native ARM64 installation with the emulated
    # build, which is the migration the shared AppId exists to make impossible in
    # that direction. On ARM64 the native setup is the only one that installs;
    # Windows 10 on ARM has no x64 emulation, so neither identifier matched there
    # to begin with.
    $archAllowed = if ($platform -eq 'ARM64') { 'arm64' } else { 'x64os' }
    $suffix = $platform.ToLower()
    & $iscc /Qp (Join-Path $root 'scripts\PdfSideViewer.iss') `
        "/DAppVersion=$appVersion" "/DFileVersion=$fileVersion" "/DRepoRoot=$root" `
        "/DPlatform=$platform" "/DArchAllowed=$archAllowed" "/DSetupSuffix=$suffix"
    if ($LASTEXITCODE -ne 0) {
        Write-Error "ISCC failed with exit code $LASTEXITCODE ($platform)"
        exit 1
    }

    $setup = Join-Path $root "build\PdfSideViewer-Setup-$suffix.exe"
    $size = [math]::Round((Get-Item $setup).Length / 1MB, 1)
    Write-Host "created $setup ($size MB, version $appVersion)"
}
