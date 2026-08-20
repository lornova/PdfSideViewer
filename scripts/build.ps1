# Builds the app with the newest toolchain installed on THIS machine (VS 2022
# IDE, 2026 Build Tools, whatever comes next): no hardcoded MSBuild path and no
# pinned platform toolset, so the same command works on every dev box and is
# what .vscode\tasks.json invokes.
#
# Build the MuPDF static libs first, once per platform:
#     powershell scripts\get-mupdf.ps1 -Build -Platforms ARM64
param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug',
    [ValidateSet('x64', 'ARM64')]
    [string]$Platform,
    [switch]$Rebuild
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'vs-tools.ps1')

$root = Split-Path $PSScriptRoot -Parent
# Canonical casing, not the user's: ValidateSet matches case-insensitively and
# would let "arm64" through, and every message and path built from it would then
# carry that spelling. The @() is load-bearing: PowerShell flattens a one-element
# result to a scalar, and indexing a STRING with [0] yields its first letter.
$Platform = @(Expand-PlatformList $Platform)[0]

# The app links MuPDF statically and the link error alone ("cannot open
# libmupdf.lib") does not say which script produces it.
$lib = Join-Path $root "vendor\mupdf\platform\win32\$Platform\$Configuration\libmupdf.lib"
if (-not (Test-Path $lib)) {
    Write-Error ("MuPDF $Configuration|$Platform not built: " +
                 "run scripts\get-mupdf.ps1 -Build -Platforms $Platform")
    exit 1
}
# Libs from before the static-CRT switch are indistinguishable by name and turn
# the link into a wall of LNK4098 "MSVCRT conflicts with use of other libs". The
# vcxproj checks the marker too, for builds that never come through this script.
$marker = Join-Path $root "vendor\mupdf\platform\win32\$Platform\.psv-static-crt"
if (-not (Test-Path $marker)) {
    Write-Error ("MuPDF $Platform was built against the DLL CRT (before the /MT switch): " +
                 "re-run scripts\get-mupdf.ps1 -Build -Platforms $Platform")
    exit 1
}
# The marker names the version it was written for; a vendor tree replaced by hand
# would otherwise keep an inherited marker vouching for libraries nobody built.
# Anything unreadable is REFUSED rather than waved through: a check that only
# fires when both sides parse is a check that an empty file switches off.
$header = Join-Path $root 'vendor\mupdf\include\mupdf\fitz\version.h'
# [string] around each read: Get-Content on a missing file yields $null, and
# [regex]::Match($null, ...) throws "Value cannot be null" instead of letting the
# checks below report what is actually wrong.
$headerText = [string](Get-Content $header -Raw -ErrorAction SilentlyContinue)
$markerText = [string](Get-Content $marker -Raw -ErrorAction SilentlyContinue)
$tree = [regex]::Match($headerText, '#define FZ_VERSION "([^"]+)"').Groups[1].Value
$vouched = [regex]::Match($markerText, 'MuPDF (\S+) built with the static CRT').Groups[1].Value
if (-not $tree) {
    Write-Error "cannot read FZ_VERSION from $header : delete vendor\mupdf and re-run get-mupdf.ps1"
    exit 1
}
if (-not $vouched) {
    Write-Error ("$marker is empty or unrecognized: re-run " +
                 "scripts\get-mupdf.ps1 -Build -Platforms $Platform")
    exit 1
}
if ($tree -ne $vouched) {
    Write-Error ("vendor\mupdf holds MuPDF $tree but its $Platform libraries were built for " +
                 "$vouched : delete vendor\mupdf and re-run scripts\get-mupdf.ps1 -Build")
    exit 1
}

$msbuild = Get-MsBuildPath
$target = if ($Rebuild) { 'Rebuild' } else { 'Build' }
& $msbuild (Join-Path $root 'PdfSideViewer.sln') "/t:$target" `
    "/p:Configuration=$Configuration" "/p:Platform=$Platform" /m /v:m /nologo
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "built build\$Platform\$Configuration\PdfSideViewer.exe"
