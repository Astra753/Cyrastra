$ErrorActionPreference = "Stop"

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
$buildRoot = Join-Path $repoRoot ".cyrastra/dev-build"
$cachePath = Join-Path $buildRoot "CMakeCache.txt"
$cmakeFilesRoot = Join-Path $buildRoot "CMakeFiles"
if (-not (Test-Path -LiteralPath $cachePath -PathType Leaf)) { throw "CMakeCache.txt was not generated: $cachePath" }

$cache = @{}
foreach ($line in Get-Content -LiteralPath $cachePath) {
    if ([string]::IsNullOrWhiteSpace($line) -or $line.StartsWith("#") -or $line.StartsWith("//")) { continue }
    $equals = $line.IndexOf("=")
    $colon = $line.IndexOf(":")
    if ($equals -le 0 -or $colon -le 0 -or $colon -ge $equals) { continue }
    $key = $line.Substring(0, $colon)
    $value = $line.Substring($equals + 1)
    $cache[$key] = $value
}

Write-Host "=== Cyrastra resolved CMake/toolchain configuration ==="
$keys = @(
    "CMAKE_GENERATOR",
    "CMAKE_GENERATOR_INSTANCE",
    "CMAKE_GENERATOR_PLATFORM",
    "CMAKE_GENERATOR_TOOLSET",
    "CMAKE_VS_PLATFORM_NAME",
    "CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION",
    "CMAKE_SYSTEM_NAME",
    "CMAKE_SYSTEM_VERSION",
    "CMAKE_CXX_COMPILER",
    "CMAKE_CXX_COMPILER_ID",
    "CMAKE_CXX_COMPILER_VERSION",
    "CMAKE_TOOLCHAIN_FILE",
    "VCPKG_TARGET_TRIPLET",
    "VCPKG_HOST_TRIPLET",
    "VCPKG_MANIFEST_MODE",
    "LLVM_DIR"
)
foreach ($key in $keys) {
    if ($cache.ContainsKey($key) -and -not [string]::IsNullOrWhiteSpace([string]$cache[$key])) {
        Write-Host "$key=$($cache[$key])"
    } else {
        Write-Host "$key=<not present in CMakeCache>"
    }
}

Write-Host "`n--- Generated compiler and system metadata ---"
if (Test-Path -LiteralPath $cmakeFilesRoot -PathType Container) {
    $metadataNames = @("CMakeCXXCompiler.cmake", "CMakeCCompiler.cmake", "CMakeSystem.cmake")
    foreach ($name in $metadataNames) {
        $files = @(Get-ChildItem -LiteralPath $cmakeFilesRoot -Recurse -File -Filter $name -ErrorAction Stop)
        if ($files.Count -eq 0) {
            Write-Host "Metadata file not generated: $name"
            continue
        }
        foreach ($file in $files) {
            Write-Host "Metadata file: $($file.FullName)"
            foreach ($line in Get-Content -LiteralPath $file.FullName) {
                if ($line -match "CMAKE_(CXX_)?COMPILER(_ID|_VERSION)?|CMAKE_SYSTEM_(NAME|VERSION)|CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION|CMAKE_GENERATOR_PLATFORM") {
                    Write-Host "  $line"
                }
            }
        }
    }
} else {
    Write-Host "CMakeFiles directory not found: $cmakeFilesRoot"
}

Write-Host "`n--- Generated Visual Studio project settings ---"
$projectFiles = @(Get-ChildItem -LiteralPath $buildRoot -Recurse -File -Filter "*.vcxproj" -ErrorAction SilentlyContinue)
$sdkVersions = @()
$platformToolsets = @()
foreach ($projectFile in $projectFiles) {
    $projectText = Get-Content -LiteralPath $projectFile.FullName -Raw
    foreach ($match in [regex]::Matches($projectText, "<WindowsTargetPlatformVersion>\s*([^<]+)\s*</WindowsTargetPlatformVersion>")) {
        $sdkVersions += $match.Groups[1].Value.Trim()
    }
    foreach ($match in [regex]::Matches($projectText, "<PlatformToolset>\s*([^<]+)\s*</PlatformToolset>")) {
        $platformToolsets += $match.Groups[1].Value.Trim()
    }
}
$sdkVersions = @($sdkVersions | Sort-Object -Unique)
$platformToolsets = @($platformToolsets | Sort-Object -Unique)
if ($sdkVersions.Count -gt 0) { Write-Host "WindowsTargetPlatformVersion=$($sdkVersions -join ", ")" }
else { Write-Host "WindowsTargetPlatformVersion=<not found in generated .vcxproj files>" }
if ($platformToolsets.Count -gt 0) { Write-Host "PlatformToolset=$($platformToolsets -join ", ")" }
else { Write-Host "PlatformToolset=<not found in generated .vcxproj files>" }
Write-Host "Generated Visual Studio project count: $($projectFiles.Count)"

Write-Host "`nResolved configuration capture complete. Missing values are reported as unavailable; no SDK or toolchain version is inferred or pinned."
