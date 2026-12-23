$ErrorActionPreference = "Stop"

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "../..")).Path
$buildRoot = Join-Path $repoRoot ".cyrastra/test-options"
New-Item -ItemType Directory -Force -Path $buildRoot | Out-Null

$cases = @(
    @{ Name = "cyrastra-tests-off"; CyrastraTests = "OFF"; CTest = "ON" },
    @{ Name = "ctest-off"; CyrastraTests = "ON"; CTest = "OFF" },
    @{ Name = "both-off"; CyrastraTests = "OFF"; CTest = "OFF" }
)

foreach ($case in $cases) {
    $buildDir = Join-Path $buildRoot $case.Name
    if (Test-Path -LiteralPath $buildDir) {
        Remove-Item -LiteralPath $buildDir -Recurse -Force
    }

    Write-Host "Configuring option combination: $($case.Name)"
    cmake -S $repoRoot -B $buildDir -G "Visual Studio 18 2026" -A x64 "-DCYRASTRA_BUILD_TESTS=$($case.CyrastraTests)" "-DBUILD_TESTING=$($case.CTest)" -DCYRASTRA_ENABLE_LLVM_LINK_SMOKE=OFF
    if ($LASTEXITCODE -ne 0) {
        throw "CMake configure failed for $($case.Name)"
    }

    $ctestJson = ctest --test-dir $buildDir --show-only=json-v1
    if ($LASTEXITCODE -ne 0) {
        throw "CTest enumeration failed for $($case.Name)"
    }
    $listing = ($ctestJson -join "`n") | ConvertFrom-Json
    if ($listing.tests.Count -ne 0) {
        throw "Expected zero registered tests for $($case.Name), found $($listing.tests.Count)"
    }

    $gtestSource = Join-Path $buildDir "_deps/googletest-src"
    if (Test-Path -LiteralPath $gtestSource) {
        throw "GoogleTest was unexpectedly fetched for $($case.Name)"
    }

    Write-Host "Verified: zero tests registered and GoogleTest not fetched for $($case.Name)."
}
