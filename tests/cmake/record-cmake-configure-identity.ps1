$ErrorActionPreference = "Stop"

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
$buildRoot = Join-Path $repoRoot ".cyrastra/dev-build"
$cachePath = Join-Path $buildRoot "CMakeCache.txt"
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
    "CMAKE_C_COMPILER",
    "CMAKE_C_COMPILER_ID",
    "CMAKE_C_COMPILER_VERSION",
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
$metadataFiles = @(
    (Join-Path $buildRoot "CMakeFiles/CMakeCXXCompiler.cmake"),
    (Join-Path $buildRoot "CMakeFiles/CMakeCCompiler.cmake"),
    (Join-Path $buildRoot "CMakeFiles/CMakeSystem.cmake")
)
foreach ($file in $metadataFiles) {
    if (-not (Test-Path -LiteralPath $file -PathType Leaf)) {
        Write-Host "Metadata file not generated: $file"
        continue
    }
    Write-Host "Metadata file: $file"
    foreach ($line in Get-Content -LiteralPath $file) {
        if ($line -match "CMAKE_(CXX_)?COMPILER(_ID|_VERSION)?|CMAKE_SYSTEM_(NAME|VERSION)|CMAKE_VS_WINDOWS_TARGET_PLATFORM_VERSION|CMAKE_GENERATOR_PLATFORM") {
            Write-Host "  $line"
        }
    }
}

Write-Host "`nResolved configuration capture complete. Missing cache fields are reported as unavailable; no SDK or toolchain version is inferred or pinned."
