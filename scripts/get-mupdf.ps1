# Downloads and unpacks the pinned MuPDF source release into vendor/mupdf
# (the tree is not tracked in git: ~0.5 GB of sources available upstream).
# With -Build, also compiles the static libraries the app links against.
#
# The release TARBALL, not a git clone: it is self-contained (thirdparty
# sources and the generated platform\win32\*.vcxproj included), while the
# repository needs its submodules fetched before it builds at all.
param(
    [string]$Version = '1.28.2',
    [switch]$Build,
    # Plain strings, validated by hand below, NOT [ValidateSet]: `pwsh
    # scripts\get-mupdf.ps1 -Platforms x64,ARM64` runs the script through -File,
    # which cannot pass an array and hands over the single literal "x64,ARM64".
    # A ValidateSet then rejects it with the memorable complaint that the
    # argument "x64,ARM64" does not belong to the set "x64,ARM64".
    [string[]]$Platforms
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'vs-tools.ps1')

$root = Split-Path $PSScriptRoot -Parent
$vendor = Join-Path $root 'vendor\mupdf'
# Host architecture by default, like build.ps1: an ARM64 machine defaulting to
# x64 would spend twenty minutes building libs it then cannot link natively.
$Platforms = @(Expand-PlatformList $Platforms)
$url = "https://mupdf.com/downloads/archive/mupdf-$Version-source.tar.gz"
$archive = Join-Path $env:TEMP "mupdf-$Version-source.tar.gz"

if (Test-Path (Join-Path $vendor 'platform\win32\mupdf.sln')) {
    # A tree left over from an earlier bump would be kept silently by the
    # "already present" check, and the app would link a MuPDF nobody named.
    $have = 'unknown'
    $versionHeader = Join-Path $vendor 'include\mupdf\fitz\version.h'
    if (Test-Path $versionHeader) {
        $m = [regex]::Match((Get-Content $versionHeader -Raw), '#define FZ_VERSION "([^"]+)"')
        if ($m.Success) { $have = $m.Groups[1].Value }
    }
    if ($have -ne $Version) {
        Write-Error "vendor\mupdf holds MuPDF $have, not ${Version}: delete vendor\mupdf and re-run"
        exit 1
    }
    Write-Host "vendor/mupdf already present (MuPDF $have), skipping download"
} else {
    Write-Host "downloading $url ..."
    curl.exe -sL -o $archive $url
    if ($LASTEXITCODE -ne 0) { Write-Error "download failed"; exit 1 }
    New-Item -ItemType Directory -Force $vendor | Out-Null
    Write-Host "extracting to $vendor ..."
    # The archive carries four symlinks (freeglut demos, the zxing-cpp python
    # and rust wrappers), none of them part of the Windows static libs, and tar
    # cannot create a symlink without SeCreateSymbolicLinkPrivilege: with
    # Developer Mode off that is "Can't create ... Invalid argument" and a
    # non-zero exit, with everything else extracted correctly. Skip them by name
    # instead of demanding a privilege, then judge by what we actually need.
    tar -xzf $archive -C $vendor --strip-components=1 `
        --exclude='*/thirdparty/freeglut/progs/*' `
        --exclude='*/thirdparty/zxing-cpp/wrappers/*'
    if ($LASTEXITCODE -ne 0) {
        Write-Warning "tar exited $LASTEXITCODE, checking the tree"
    }
    foreach ($needed in 'platform\win32\mupdf.sln', 'include\mupdf\fitz.h',
                        'source\fitz\draw-device.c', 'thirdparty\mujs\mujs.h') {
        if (-not (Test-Path (Join-Path $vendor $needed))) {
            Write-Error "extraction failed: $needed missing"; exit 1
        }
    }
    Remove-Item $archive -ErrorAction SilentlyContinue
}

if ($Build) {
    $vs = Get-VsInstallPath
    $msbuild = Get-MsBuildPath -VsPath $vs
    $sln = Join-Path $vendor 'platform\win32\mupdf.sln'
    # The vendored projects are set to /MD; the app is /MT and links them
    # statically, so they have to be rebuilt with the static CRT. Injected as a
    # forced import instead of editing vendor\ (untracked, and replaced by every
    # version bump). See scripts\static-crt.props.
    # `ForceImportBeforeCppTargets` is imported under Exists() by
    # Microsoft.Cpp.Current.targets, so a missing file is skipped WITHOUT a word:
    # the build would produce /MD libraries and the marker below would then
    # certify them as static. Refuse up front.
    $crtProps = Join-Path $PSScriptRoot 'static-crt.props'
    if (-not (Test-Path -LiteralPath $crtProps -PathType Leaf)) {
        Write-Error "missing $crtProps (needed to build MuPDF with the static CRT)"; exit 1
    }
    $dumpbin = Get-DumpbinPath -VsPath $vs
    foreach ($platform in $Platforms) {
        # The mupdf projects declare v142, which no current install ships:
        # build them with the newest toolset THIS instance has, which is also
        # what the app project asks for ($(DefaultPlatformToolset)), so the
        # static libs and the exe never disagree on compiler or CRT.
        $toolset = Get-LatestToolset -Platform $platform -VsPath $vs
        # Drop the marker BEFORE touching the libraries. Written after the probe
        # it can only ever appear on verified output, but left in place it would
        # keep vouching for the libraries this run is about to overwrite: a build
        # that fails, or a probe that catches a /MD regression, would exit while
        # the stale marker tells build.ps1 and the vcxproj that all is well.
        $marker = Join-Path $vendor "platform\win32\$platform\.psv-static-crt"
        Remove-Item $marker -Force -ErrorAction SilentlyContinue
        foreach ($config in 'Release', 'Debug') {
            # libresources (pure data) only exists in Release.
            $targets = if ($config -eq 'Release') { 'libmupdf;libthirdparty;libresources' }
                       else { 'libmupdf;libthirdparty' }
            Write-Host "building MuPDF $config|$platform with $toolset (static CRT) ..."
            & $msbuild $sln "/t:$targets" "/p:Configuration=$config" "/p:Platform=$platform" `
                "/p:PlatformToolset=$toolset" "/p:ForceImportBeforeCppTargets=$crtProps" `
                /m /v:m /nologo
            if ($LASTEXITCODE -ne 0) { Write-Error "MuPDF build failed ($config|$platform)"; exit 1 }
        }
        # Do not take the flag's word for it: ask a produced library what it
        # DECLARES. The Debug one is the probe because Release is built with LTCG
        # and its members carry no linker directives at all.
        $probe = Join-Path $vendor "platform\win32\$platform\Debug\libthirdparty.lib"
        $directives = & $dumpbin /directives $probe 2>&1
        # A dumpbin that dies partway can still have printed a LIBCMTD line, and
        # judging half an inspection is how a marker ends up vouching for
        # libraries nobody actually looked at.
        if ($LASTEXITCODE -ne 0) {
            Write-Error ("dumpbin failed on $probe (exit $LASTEXITCODE): " +
                         ($directives | Select-Object -Last 1))
            exit 1
        }
        $declared = ($directives |
            Select-String -Pattern 'DEFAULTLIB:(LIBCMTD?|MSVCRTD?)' -AllMatches |
            ForEach-Object { $_.Matches.Value } | Sort-Object -Unique) -join ', '
        if ($declared -notmatch 'LIBCMT') {
            Write-Error "MuPDF $platform did not pick up the static CRT (probe says: '$declared')"
            exit 1
        }
        if ($declared -match 'MSVCRT') {
            Write-Error "MuPDF $platform mixes CRTs (probe says: '$declared')"; exit 1
        }
        # Libs built before the static-CRT switch look exactly like current ones
        # and fail the app link with a wall of LNK4098: now that the output has
        # been inspected, write the marker build.ps1 and the vcxproj look for,
        # naming the version it belongs to.
        Set-Content -Path $marker -Value "MuPDF $Version built with the static CRT" -Encoding ASCII
    }
    Write-Host "done: now build PdfSideViewer.sln (scripts\build.ps1)"
}
