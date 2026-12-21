target triple = "x86_64-pc-windows-msvc"

; Five scalar arguments deliberately cross the four-register integer
; argument boundary of the Microsoft x64 ABI.
define i64 @cyrastra_abi_callee(i64 %a, i64 %b, i64 %c, i64 %d, i64 %e) noinline {
entry:
  ret i64 %e
}

define i64 @cyrastra_abi_caller(i64 %a, i64 %b, i64 %c, i64 %d, i64 %e) noinline {
entry:
  %result = call i64 @cyrastra_abi_callee(i64 %a, i64 %b, i64 %c, i64 %d, i64 %e)
  ret i64 %result
}
