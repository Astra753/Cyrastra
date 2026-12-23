$ErrorActionPreference = "Stop"

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
$cachePath = Join-Path $repoRoot ".cyrastra/dev-build/CMakeCache.txt"
if (-not (Test-Path -LiteralPath $cachePath -PathType Leaf)) { throw "CMakeCache.txt was not generated: $cachePath" }

$cache = @{}
foreach ($line in Get-Content -LiteralPath $cachePath) {
    if ($line -match "^([^:#][^:]*):[^=]*=(.*)$") {
        $cache[$Matches[1]] = $Matches[2]
    }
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
    if ($cache.ContainsKey($key) -and $cache[$key]) {
        Write-Host "$key=$($cache[$key])"
    } else {
        Write-Host "$key=<not present in CMakeCache>"
    }
}

Write-Host "CMake configure identity capture complete. This reports resolved cache values; it does not pin or approve them."
