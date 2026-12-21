target triple = "x86_64-pc-windows-msvc"

; The callee is intentionally declared but not defined in this object.
; This verifies that LLVM preserves an undefined external COFF symbol and
; emits a relocation for the direct call.
declare i64 @cyrastra_external_function(i64)

define i64 @cyrastra_external_caller(i64 %value) noinline {
entry:
  %result = call i64 @cyrastra_external_function(i64 %value)
  ret i64 %result
}
