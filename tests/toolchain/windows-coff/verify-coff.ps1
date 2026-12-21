param(
    [Parameter(Mandatory = $true)][string]$LlcPath,
    [Parameter(Mandatory = $true)][string]$ReadObjPath,
    [Parameter(Mandatory = $true)][string]$ObjDumpPath
)

$ErrorActionPreference = "Stop"
$fixture = Join-Path $PSScriptRoot "identity.ll"
$outputRoot = Join-Path $env:RUNNER_TEMP "cyrastra-windows-coff-smoke"
New-Item -ItemType Directory -Force -Path $outputRoot | Out-Null

foreach ($tool in @($LlcPath, $ReadObjPath, $ObjDumpPath)) {
    if (-not (Test-Path -LiteralPath $tool -PathType Leaf)) {
        throw "Required LLVM tool not found: $tool"
    }
}

$versionText = (& $LlcPath --version 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) { throw "llc --version failed" }
if ($versionText -notmatch "LLVM version 23\.1\.7") {
    throw "Expected LLVM 23.1.7, got: $versionText"
}
Write-Host "Verified LLVM version 23.1.7"

$amd64Object = Join-Path $outputRoot "identity-amd64.obj"
& $LlcPath "-mtriple=x86_64-pc-windows-msvc" "-filetype=obj" $fixture "-o" $amd64Object
if ($LASTEXITCODE -ne 0) { throw "llc failed to emit the AMD64 COFF object" }

$headers = (& $ReadObjPath --file-headers --sections --symbols $amd64Object 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) { throw "llvm-readobj failed for AMD64 object: $headers" }
if ($headers -notmatch "IMAGE_FILE_MACHINE_AMD64") {
    throw "Object is not IMAGE_FILE_MACHINE_AMD64: $headers"
}
if ($headers -notmatch "cyrastra_identity") {
    throw "Expected external symbol cyrastra_identity was not found: $headers"
}
if ($headers -notmatch "IMAGE_SCN_CNT_CODE|\.text") {
    throw "Expected code section was not found: $headers"
}

$disassembly = (& $ObjDumpPath -d $amd64Object 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) { throw "llvm-objdump failed: $disassembly" }
if ($disassembly -notmatch "cyrastra_identity") {
    throw "Disassembly does not contain cyrastra_identity: $disassembly"
}

Write-Host "AMD64 COFF object checks passed."
Write-Host $headers
Write-Host $disassembly


# ABI fixture: a five-argument direct call exercises the Microsoft x64
# integer argument lowering (including the fifth stack-passed argument) and
# the COFF relocation that connects caller and callee.
$abiFixture = Join-Path $PSScriptRoot "abi-calls.ll"
$abiObject = Join-Path $outputRoot "abi-calls-amd64.obj"
& $LlcPath "-mtriple=x86_64-pc-windows-msvc" "-filetype=obj" $abiFixture "-o" $abiObject
if ($LASTEXITCODE -ne 0) { throw "llc failed to emit the ABI calls fixture" }

$abiInspection = (& $ReadObjPath --file-headers --sections --symbols --relocations $abiObject 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) { throw "llvm-readobj failed for ABI fixture: $abiInspection" }
if ($abiInspection -notmatch "IMAGE_FILE_MACHINE_AMD64") {
    throw "ABI fixture is not AMD64 COFF: $abiInspection"
}
if ($abiInspection -notmatch "cyrastra_abi_caller") {
    throw "ABI caller symbol missing: $abiInspection"
}
if ($abiInspection -notmatch "cyrastra_abi_callee") {
    throw "ABI callee symbol missing: $abiInspection"
}
if ($abiInspection -notmatch "IMAGE_REL_AMD64_REL32") {
    throw "Expected AMD64 relative-call relocation missing: $abiInspection"
}

$abiDisassembly = (& $ObjDumpPath -d $abiObject 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) { throw "llvm-objdump failed for ABI fixture: $abiDisassembly" }
if ($abiDisassembly -notmatch "cyrastra_abi_caller" -or $abiDisassembly -notmatch "cyrastra_abi_callee") {
    throw "ABI disassembly is missing caller or callee: $abiDisassembly"
}
$callerMatch = [regex]::Match($abiDisassembly, '(?s)<cyrastra_abi_caller>:(.*?)(?=\r?\n\s*\r?\n|$)')
if (-not $callerMatch.Success) {
    throw "Could not isolate caller disassembly: $abiDisassembly"
}
$callerBody = $callerMatch.Groups[1].Value
if ($callerBody -notmatch '0x50\(%rsp\)' -or $callerBody -notmatch '0x20\(%rsp\)') {
    throw "Expected fifth incoming integer argument to be loaded from the caller's stack area and forwarded to the outgoing stack-argument slot: $callerBody"
}
if ($callerBody -notmatch 'subq\s+\$0x28,\s*%rsp' -or $callerBody -notmatch 'addq\s+\$0x28,\s*%rsp') {
    throw "Expected caller to reserve and restore 40 bytes (32-byte Microsoft x64 shadow space plus 8-byte alignment adjustment): $callerBody"
}
$calleeMatch = [regex]::Match($abiDisassembly, '(?s)<cyrastra_abi_callee>:(.*?)(?=\r?\n\s*\r?\n|$)')
if (-not $calleeMatch.Success) {
    throw "Could not isolate callee disassembly: $abiDisassembly"
}
$calleeBody = $calleeMatch.Groups[1].Value
if ($calleeBody -notmatch '0x28\(%rsp\)' -or $calleeBody -notmatch '%rax' -or $calleeBody -notmatch 'retq') {
    throw "Expected callee to load the fifth argument from the ABI-defined entry stack offset, return it in RAX, and return: $calleeBody"
}
Write-Host "Five-argument Microsoft x64 call, shadow space/alignment, stack argument, RAX return, and AMD64 COFF relocation checks passed."
Write-Host $abiInspection
Write-Host $abiDisassembly


# Six-argument ABI fixture: the fifth and sixth integer arguments are both
# stack-passed under Microsoft x64. This checks two outgoing stack slots,
# caller shadow space/alignment, and the callee's sixth-argument offset.
$sixFixture = Join-Path $PSScriptRoot "abi-six-args.ll"
$sixObject = Join-Path $outputRoot "abi-six-args-amd64.obj"
& $LlcPath "-mtriple=x86_64-pc-windows-msvc" "-filetype=obj" $sixFixture "-o" $sixObject
if ($LASTEXITCODE -ne 0) { throw "llc failed to emit the six-argument ABI fixture" }

$sixInspection = (& $ReadObjPath --file-headers --symbols --relocations $sixObject 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) { throw "llvm-readobj failed for six-argument ABI fixture: $sixInspection" }
if ($sixInspection -notmatch "IMAGE_FILE_MACHINE_AMD64" -or
    $sixInspection -notmatch "cyrastra_abi_six_caller" -or
    $sixInspection -notmatch "cyrastra_abi_six_callee" -or
    $sixInspection -notmatch "IMAGE_REL_AMD64_REL32") {
    throw "Six-argument fixture is missing AMD64 COFF identity, caller/callee symbols, or direct-call relocation: $sixInspection"
}

$sixDisassembly = (& $ObjDumpPath -d $sixObject 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) { throw "llvm-objdump failed for six-argument ABI fixture: $sixDisassembly" }
$sixCallerMatch = [regex]::Match($sixDisassembly, '(?s)<cyrastra_abi_six_caller>:(.*?)(?=\r?\n\s*\r?\n|$)')
$sixCalleeMatch = [regex]::Match($sixDisassembly, '(?s)<cyrastra_abi_six_callee>:(.*?)(?=\r?\n\s*\r?\n|$)')
if (-not $sixCallerMatch.Success -or -not $sixCalleeMatch.Success) {
    throw "Could not isolate six-argument caller/callee disassembly: $sixDisassembly"
}
$sixCallerBody = $sixCallerMatch.Groups[1].Value
$sixCalleeBody = $sixCalleeMatch.Groups[1].Value
if ($sixCallerBody -notmatch '0x60\(%rsp\)' -or
    $sixCallerBody -notmatch '0x68\(%rsp\)' -or
    $sixCallerBody -notmatch '0x20\(%rsp\)' -or
    $sixCallerBody -notmatch '0x28\(%rsp\)') {
    throw "Expected caller to forward both incoming stack arguments to outgoing stack slots: $sixCallerBody"
}
if ($sixCallerBody -notmatch 'subq\s+\$0x38,\s*%rsp' -or
    $sixCallerBody -notmatch 'addq\s+\$0x38,\s*%rsp') {
    throw "Expected 56-byte caller frame (32-byte shadow space, 16 bytes for two stack arguments, and 8-byte alignment adjustment): $sixCallerBody"
}
if ($sixCalleeBody -notmatch '0x30\(%rsp\)' -or
    $sixCalleeBody -notmatch '%rax' -or
    $sixCalleeBody -notmatch 'retq') {
    throw "Expected six-argument callee to load its sixth argument at 0x30(%rsp) and return it through RAX: $sixCalleeBody"
}
Write-Host "Six-argument Microsoft x64 ABI checks passed: two stack arguments, 32-byte shadow space, alignment, COFF relocation, and RAX return."
Write-Host $sixInspection
Write-Host $sixDisassembly


# External-symbol fixture: the called function is declared but intentionally
# undefined in this object. Check that the object preserves an external
# undefined symbol and a relocation for the call site.
$externalFixture = Join-Path $PSScriptRoot "external-symbol.ll"
$externalObject = Join-Path $outputRoot "external-symbol-amd64.obj"
& $LlcPath "-mtriple=x86_64-pc-windows-msvc" "-filetype=obj" $externalFixture "-o" $externalObject
if ($LASTEXITCODE -ne 0) { throw "llc failed to emit the external-symbol fixture" }

$externalInspection = (& $ReadObjPath --file-headers --symbols --relocations $externalObject 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) { throw "llvm-readobj failed for external-symbol fixture: $externalInspection" }
if ($externalInspection -notmatch "IMAGE_FILE_MACHINE_AMD64") {
    throw "External-symbol fixture is not AMD64 COFF: $externalInspection"
}
if ($externalInspection -notmatch "cyrastra_external_function") {
    throw "Undefined external function symbol is missing: $externalInspection"
}
if ($externalInspection -notmatch "IMAGE_SYM_UNDEFINED" -or
    $externalInspection -notmatch "StorageClass: External") {
    throw "Expected an undefined external COFF symbol: $externalInspection"
}
if ($externalInspection -notmatch "IMAGE_REL_AMD64_REL32") {
    throw "Expected AMD64 relative-call relocation to the external symbol: $externalInspection"
}
Write-Host "Undefined external symbol and AMD64 COFF call relocation checks passed."
Write-Host $externalInspection

# Negative architecture guard: LLVM can emit a different COFF architecture,
# but the Cyrastra Windows x86-64 harness must reject it.
$arm64Object = Join-Path $outputRoot "identity-arm64.obj"
& $LlcPath "-mtriple=aarch64-pc-windows-msvc" "-filetype=obj" $fixture "-o" $arm64Object
if ($LASTEXITCODE -ne 0) { throw "llc failed to emit the negative ARM64 fixture" }

$arm64Headers = (& $ReadObjPath --file-headers $arm64Object 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) { throw "llvm-readobj failed for ARM64 negative fixture" }
if ($arm64Headers -match "IMAGE_FILE_MACHINE_AMD64") {
    throw "Negative architecture guard failed: ARM64 fixture was reported as AMD64"
}
if ($arm64Headers -notmatch "IMAGE_FILE_MACHINE_ARM64") {
    throw "Negative fixture did not report IMAGE_FILE_MACHINE_ARM64: $arm64Headers"
}

Write-Host "Negative architecture guard passed: ARM64 object is distinguishable and rejected by the AMD64 assertion."


# Global-data fixture: verify writable/read-only storage classes and a
# pointer initializer relocation to another global symbol.
$globalFixture = Join-Path $PSScriptRoot "global-data.ll"
$globalObject = Join-Path $outputRoot "global-data-amd64.obj"
& $LlcPath "-mtriple=x86_64-pc-windows-msvc" "-filetype=obj" $globalFixture "-o" $globalObject
if ($LASTEXITCODE -ne 0) { throw "llc failed to emit the global-data fixture" }

$globalInspection = (& $ReadObjPath --file-headers --sections --symbols --relocations $globalObject 2>&1 | Out-String)
if ($LASTEXITCODE -ne 0) { throw "llvm-readobj failed for global-data fixture: $globalInspection" }
if ($globalInspection -notmatch "IMAGE_FILE_MACHINE_AMD64") {
    throw "Global-data fixture is not AMD64 COFF: $globalInspection"
}
foreach ($symbol in @("cyrastra_mutable_global", "cyrastra_readonly_global", "cyrastra_global_pointer", "cyrastra_read_mutable_global", "cyrastra_zero_initialized_global")) {
    if ($globalInspection -notmatch [regex]::Escape($symbol)) {
        throw "Expected global data symbol '$symbol' is missing: $globalInspection"
    }
}
if ($globalInspection -notmatch "\.data") {
    throw "Expected writable .data section is missing: $globalInspection"
}
if ($globalInspection -notmatch "\.rdata") {
    throw "Expected read-only .rdata section is missing: $globalInspection"
}
$bssSection = [regex]::Match($globalInspection, '(?s)Name: \.bss.*?Characteristics \[(.*?)\]')
if (-not $bssSection.Success) {
    throw "Could not inspect .bss section characteristics: $globalInspection"
}
$bssFlags = $bssSection.Groups[1].Value
foreach ($flag in @("IMAGE_SCN_ALIGN_8BYTES", "IMAGE_SCN_CNT_UNINITIALIZED_DATA", "IMAGE_SCN_MEM_READ", "IMAGE_SCN_MEM_WRITE")) {
    if ($bssFlags -notmatch [regex]::Escape($flag)) {
        throw "Zero-initialized writable .bss is missing expected characteristic '$flag': $bssFlags"
    }
}
$dataSection = [regex]::Match($globalInspection, '(?s)Name: \.data.*?Characteristics \[(.*?)\]')
if (-not $dataSection.Success) {
    throw "Could not inspect .data section characteristics: $globalInspection"
}
$dataFlags = $dataSection.Groups[1].Value
foreach ($flag in @("IMAGE_SCN_ALIGN_8BYTES", "IMAGE_SCN_CNT_INITIALIZED_DATA", "IMAGE_SCN_MEM_READ", "IMAGE_SCN_MEM_WRITE")) {
    if ($dataFlags -notmatch [regex]::Escape($flag)) {
        throw "Writable .data section is missing expected characteristic '$flag': $dataFlags"
    }
}

$readonlySection = [regex]::Match($globalInspection, '(?s)Name: \.rdata.*?Characteristics \[(.*?)\]')
if (-not $readonlySection.Success) {
    throw "Could not inspect .rdata section characteristics: $globalInspection"
}
$readonlyFlags = $readonlySection.Groups[1].Value
foreach ($flag in @("IMAGE_SCN_ALIGN_8BYTES", "IMAGE_SCN_CNT_INITIALIZED_DATA", "IMAGE_SCN_MEM_READ")) {
    if ($readonlyFlags -notmatch [regex]::Escape($flag)) {
        throw "Read-only .rdata section is missing expected characteristic '$flag': $readonlyFlags"
    }
}
if ($readonlyFlags -match "IMAGE_SCN_MEM_WRITE") {
    throw "Read-only .rdata unexpectedly has the write characteristic: $readonlyFlags"
}

if ($globalInspection -notmatch "IMAGE_REL_AMD64_ADDR64") {
    throw "Expected 64-bit AMD64 COFF relocation for the global pointer initializer is missing: $globalInspection"
}
if ($globalInspection -notmatch "cyrastra_read_mutable_global") {
    throw "Global-data reader function symbol is missing: $globalInspection"
}
if ($globalInspection -notmatch "IMAGE_REL_AMD64_REL32 cyrastra_mutable_global") {
    throw "Expected code-to-data AMD64 REL32 relocation to the writable global is missing: $globalInspection"
}
Write-Host "Global-data checks passed: .data/.rdata flags and 8-byte section alignment, five global symbols, initialized writable/read-only data, zero-initialized writable .bss, AMD64 ADDR64 pointer relocation, and code-to-data REL32 relocation."
Write-Host $globalInspection
