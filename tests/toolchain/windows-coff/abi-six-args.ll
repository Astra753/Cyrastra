target triple = "x86_64-pc-windows-msvc"

; Six scalar arguments exercise two stack-passed integer arguments after
; the four Microsoft x64 integer argument registers.
define i64 @cyrastra_abi_six_callee(
    i64 %a, i64 %b, i64 %c, i64 %d, i64 %e, i64 %f
) noinline {
entry:
  ret i64 %f
}

define i64 @cyrastra_abi_six_caller(
    i64 %a, i64 %b, i64 %c, i64 %d, i64 %e, i64 %f
) noinline {
entry:
  %result = call i64 @cyrastra_abi_six_callee(
      i64 %a, i64 %b, i64 %c, i64 %d, i64 %e, i64 %f
  )
  ret i64 %result
}
