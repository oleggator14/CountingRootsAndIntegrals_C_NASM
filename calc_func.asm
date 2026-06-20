section .rodata
    const2 dd 2
    const3 dd 3
    const_minus2 dd -2

section .text
global f1, f2, f3, df1, df2, df3

; e^x + 2
f1:
    push ebp
    mov ebp, esp

    ; load x and log2e and multiply
    fld qword [ebp + 8]
    fldl2e
    fmulp

    ; get int and frac part
    fld st0
    frndint
    fsub st1, st0
    fxch st1         ; st0 - frac, st1 - int

    ; (2^frac-1) + 1
    f2xm1
    fld1
    faddp

    ; scale - 2^frac * 2^int
    fscale
    
    ; add 2
    fiadd dword [const2]

    ; clear stack
    fstp st1

    mov esp, ebp
    pop ebp
    ret

; -1/x
f2:
    push ebp
    mov ebp, esp

    ; load 1, change sign, load x, divide by x
    fld1
    fchs
    fld qword [ebp + 8]
    fdivp

    mov esp, ebp
    pop ebp
    ret

; -2(x + 1) / 3
f3:
    push ebp
    mov ebp, esp

    ; load 1, load x, add
    fld1
    fld qword [ebp + 8]
    faddp

    ; multiply by -2, divide by 3
    fimul dword [const_minus2] ; st0 = st0 * (-2)
    fidiv dword [const3]      ; st0 = st0 / 3

    mov esp, ebp
    pop ebp
    ret

; e^x
df1:
    push ebp
    mov ebp, esp

    ; load x and log2e and multiply
    fld qword [ebp + 8]
    fldl2e
    fmulp

    ; get int and frac part
    fld st0
    frndint
    fsub st1, st0
    fxch st1         ; st0 - frac, st1 - int

    ; (2^frac-1) + 1
    f2xm1
    fld1
    faddp

    ; scale - 2^frac * 2^int
    fscale

    ; clear stack
    fstp st1

    mov esp, ebp
    pop ebp
    ret

; 1/x^2
df2:
    push ebp
    mov ebp, esp

    ; load 1, load x, square x, divide by x^2
    fld1
    fld qword [ebp + 8]
    fmul st0
    fdivp

    mov esp, ebp
    pop ebp
    ret

; -2/3
df3:
    push ebp
    mov ebp, esp

    ; load -2, divide by 3
    fild dword [const_minus2]
    fidiv dword [const3]

    mov esp, ebp
    pop ebp
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
