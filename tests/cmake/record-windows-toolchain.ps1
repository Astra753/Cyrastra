$ErrorActionPreference = "Stop"

Write-Host "=== Cyrastra Windows host/toolchain inventory ==="
Write-Host "Runner OS: $env:RUNNER_OS"
Write-Host "Runner architecture: $env:RUNNER_ARCH"
Write-Host "Runner image version: $env:ImageVersion"

Write-Host "`n--- CMake / CTest ---"
cmake --version
if ($LASTEXITCODE -ne 0) { throw "CMake is unavailable" }
ctest --version
if ($LASTEXITCODE -ne 0) { throw "CTest is unavailable" }

Write-Host "`n--- Visual Studio installation ---"
$vswhere = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio/Installer/vswhere.exe"
if (-not (Test-Path -LiteralPath $vswhere -PathType Leaf)) { throw "vswhere.exe is unavailable" }
$vsPath = & $vswhere -latest -products "*" -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if ($LASTEXITCODE -ne 0 -or -not $vsPath) { throw "No Visual Studio installation with x64 C++ tools was found" }
$vsVersion = & $vswhere -latest -products "*" -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationVersion
Write-Host "Visual Studio installation: $vsPath"
Write-Host "Visual Studio version: $vsVersion"
$toolsetFile = Join-Path $vsPath "VC/Auxiliary/Build/Microsoft.VCToolsVersion.default.txt"
if (-not (Test-Path -LiteralPath $toolsetFile -PathType Leaf)) { throw "MSVC toolset version file is missing: $toolsetFile" }
$toolsetVersion = (Get-Content -LiteralPath $toolsetFile -Raw).Trim()
Write-Host "MSVC toolset version: $toolsetVersion"
$vcvarsall = Join-Path $vsPath "VC/Auxiliary/Build/vcvarsall.bat"
if (-not (Test-Path -LiteralPath $vcvarsall -PathType Leaf)) { throw "vcvarsall.bat is missing" }
$clOutput = & cmd.exe /d /s /c "`"$vcvarsall`" x64 >nul && cl.exe /Bv 2>&1"
if ($LASTEXITCODE -ne 0) { throw "MSVC compiler version query failed" }
$clOutput | ForEach-Object { Write-Host $_ }
$linkOutput = & cmd.exe /d /s /c "`"$vcvarsall`" x64 >nul && link.exe /? 2>&1"
if ($LASTEXITCODE -ne 0) { throw "MSVC linker version query failed" }
$linkOutput | Select-Object -First 8 | ForEach-Object { Write-Host $_ }

Write-Host "`n--- Windows SDK installations ---"
$sdkRoots = @()
foreach ($key in @("HKLM:\SOFTWARE\Microsoft\Windows Kits\Installed Roots", "HKLM:\SOFTWARE\WOW6432Node\Microsoft\Windows Kits\Installed Roots")) {
    if (Test-Path $key) {
        $root = (Get-ItemProperty -Path $key -ErrorAction Stop).KitsRoot10
        if ($root -and (Test-Path $root)) { $sdkRoots += $root }
    }
}
$sdkRoots = $sdkRoots | Select-Object -Unique
if ($sdkRoots.Count -eq 0) { throw "No Windows 10/11 SDK root was found in the installed-roots registry" }
foreach ($root in $sdkRoots) {
    Write-Host "Windows SDK root: $root"
    $include = Join-Path $root "Include"
    if (Test-Path $include) {
        Get-ChildItem -LiteralPath $include -Directory | Where-Object { $_.Name -match "^10\.0\." } | Sort-Object Name | ForEach-Object { Write-Host "Installed SDK version: $($_.Name)" }
    }
}
if ($env:WindowsSDKVersion) { Write-Host "WindowsSDKVersion environment: $env:WindowsSDKVersion" }
else { Write-Host "WindowsSDKVersion environment: not set in this process; Visual Studio may select an installed SDK during generation/build." }

Write-Host "`n--- vcpkg package state ---"
if (-not $env:VCPKG_INSTALLATION_ROOT) { throw "VCPKG_INSTALLATION_ROOT is unavailable" }
$vcpkg = Join-Path $env:VCPKG_INSTALLATION_ROOT "vcpkg.exe"
if (-not (Test-Path -LiteralPath $vcpkg -PathType Leaf)) { throw "vcpkg.exe is unavailable" }
& $vcpkg version
if ($LASTEXITCODE -ne 0) { throw "vcpkg version query failed" }
& $vcpkg list
if ($LASTEXITCODE -ne 0) { throw "vcpkg package inventory failed" }

Write-Host "`nInventory complete. Values are observations, not approved version pins."
