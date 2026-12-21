target triple = "x86_64-pc-windows-msvc"

; Writable scalar data belongs in a writable data section.
@cyrastra_mutable_global = global i64 42, align 8

; Constant scalar data belongs in a read-only data section.
@cyrastra_readonly_global = constant i64 99, align 8

; A pointer initializer requires an AMD64 COFF address relocation to the
; externally visible writable global symbol.
@cyrastra_global_pointer = global ptr @cyrastra_mutable_global, align 8

; A function that reads the writable global exercises a code-to-data
; PC-relative relocation in addition to the absolute pointer initializer.
define i64 @cyrastra_read_mutable_global() {
entry:
  %value = load i64, ptr @cyrastra_mutable_global, align 8
  ret i64 %value
}

; Zero-initialized writable storage should be emitted as uninitialized data.
@cyrastra_zero_initialized_global = global i64 0, align 8
