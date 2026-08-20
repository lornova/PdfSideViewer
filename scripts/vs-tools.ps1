# Locating the toolchain, shared by get-mupdf.ps1 and build.ps1. Dot-source it:
#     . (Join-Path $PSScriptRoot 'vs-tools.ps1')
#
# Nothing here hardcodes a Visual Studio version or an install path: the project
# is built on machines that have the VS 2022 IDE and on machines that only have
# the 2026 Build Tools, and it must use whatever the newest installed toolset is
# on each of them.

# The newest install carrying the C++ compilers. NativeDesktop is the IDE's
# "Desktop development with C++" workload, VCTools the Build Tools counterpart
# of the same thing: a Build Tools box has no NativeDesktop at all, so asking
# for that alone reports "no C++ workload" on a machine that has everything.
# -requiresAny, or vswhere ANDs the two ids and matches neither install.
function Get-VsInstallPath {
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (-not (Test-Path $vswhere)) {
        throw "vswhere.exe not found: install Visual Studio or the C++ Build Tools"
    }
    $vs = & $vswhere -latest -prerelease -products * `
        -requires Microsoft.VisualStudio.Workload.NativeDesktop `
                  Microsoft.VisualStudio.Workload.VCTools `
        -requiresAny -property installationPath | Select-Object -First 1
    if (-not $vs) { throw "no Visual Studio / Build Tools with the C++ toolchain found" }
    return $vs
}

# MSBuild of that install, native host where one exists: Bin\MSBuild.exe is the
# x86 build and would run emulated on an ARM64 machine.
function Get-MsBuildPath {
    param([string]$VsPath = (Get-VsInstallPath))
    $hostDir = switch (Get-HostArchitecture) {
        'ARM64' { 'arm64' }
        'x64'   { 'amd64' }
        default { '' }
    }
    $msbuild = Join-Path $VsPath "MSBuild\Current\Bin\$hostDir\MSBuild.exe"
    if (-not (Test-Path $msbuild)) {
        $msbuild = Join-Path $VsPath 'MSBuild\Current\Bin\MSBuild.exe'
    }
    if (-not (Test-Path $msbuild)) { throw "MSBuild.exe not found under $VsPath" }
    return $msbuild
}

# The OS architecture, never PROCESSOR_ARCHITECTURE: an emulated x64 process on
# an ARM64 machine reports AMD64, and picking tools from that answer silently
# builds (and debugs) the emulated flavour of everything.
# Anything else THROWS rather than falling back to x64: the solution builds x64
# and ARM64 only, so an unknown host is a machine nobody has thought about, and a
# silent default would quietly build, package and test the wrong target there.
function Get-HostArchitecture {
    $arch = [System.Runtime.InteropServices.RuntimeInformation]::OSArchitecture.ToString()
    switch ($arch) {
        'Arm64' { 'ARM64' }
        'X64'   { 'x64' }
        default { throw "unsupported host architecture '$arch': this project builds x64 and ARM64" }
    }
}

# Newest v### toolset that install ships for the target platform. The app project
# asks for $(DefaultPlatformToolset), which resolves to the same one, so this is
# only needed for the vendored MuPDF projects, which declare v142 and would fail
# MSB8020 everywhere.
function Get-LatestToolset {
    param([Parameter(Mandatory)][string]$Platform, [string]$VsPath = (Get-VsInstallPath))
    $toolset = Get-ChildItem -Directory -ErrorAction SilentlyContinue `
            "$VsPath\MSBuild\Microsoft\VC\v*\Platforms\$Platform\PlatformToolsets\v*" |
        Sort-Object { [int]($_.Name -replace '\D') } | Select-Object -Last 1
    if (-not $toolset) { throw "no v### platform toolset for $Platform in $VsPath" }
    return $toolset.Name
}

# Normalizes a platform list that may have arrived as one comma-joined string.
# Scripts run through `pwsh script.ps1 -Platforms x64,ARM64` get exactly that,
# because -File cannot pass an array, so the splitting happens here instead of
# in a [ValidateSet] that would reject the literal outright. Empty means "this
# machine's architecture". Unknown names throw rather than being ignored.
function Expand-PlatformList {
    param([string[]]$Platforms)
    $names = @($Platforms | ForEach-Object { $_ -split ',' } |
        ForEach-Object { $_.Trim() } | Where-Object { $_ })
    if (-not $names) { return @(Get-HostArchitecture) }
    return @($names | ForEach-Object {
        $name = $_
        $canonical = @('x64', 'ARM64') | Where-Object { $_ -eq $name }
        if (-not $canonical) { throw "unknown platform '$name': expected x64 or ARM64" }
        $canonical
    })
}

# dumpbin from the same install, native host build. Used to CHECK what a built
# library actually declares instead of trusting that a build flag was applied.
function Get-DumpbinPath {
    param([string]$VsPath = (Get-VsInstallPath))
    $hostArch = if ((Get-HostArchitecture) -eq 'ARM64') { 'arm64' } else { 'x64' }
    # ...\VC\Tools\MSVC\<version>\bin\Host<arch>\<arch>\dumpbin.exe, so the version
    # directory is three levels above the file's own directory.
    $exe = Get-ChildItem -ErrorAction SilentlyContinue `
            "$VsPath\VC\Tools\MSVC\*\bin\Host$hostArch\$hostArch\dumpbin.exe" |
        Sort-Object { [version]$_.Directory.Parent.Parent.Parent.Name } | Select-Object -Last 1
    if (-not $exe) { throw "dumpbin.exe not found under $VsPath" }
    return $exe.FullName
}
