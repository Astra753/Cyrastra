target triple = "x86_64-pc-windows-msvc"

; Writable scalar data belongs in a writable data section.
@cyrastra_mutable_global = global i64 42, align 8

; Constant scalar data belongs in a read-only data section.
@cyrastra_readonly_global = constant i64 99, align 8

; A pointer initializer requires an AMD64 COFF address relocation to the
; externally visible writable global symbol.
@cyrastra_global_pointer = global ptr @cyrastra_mutable_global, align 8
