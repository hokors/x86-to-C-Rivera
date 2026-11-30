; Dustine Gian G. Rivera - S30D
; x86-64 dot product kernel using scalar SIMD instructions

section .text
bits 64
default rel

global asmdot               ; lets the C program call it

; void asmdot(long long int n, double* A, double* B, double* sdot)
; rcx = n, rdx = address of A, r8 = address of B, r9 = address of sdot
; xmm0 = running sum, xmm1 = current product
asmdot:
    mov rax, 0
    cvtsi2sd xmm0, rax      ; sum = 0.0

    cmp rcx, 0
    jle done                ; nothing to add if n <= 0

L1:
    movsd xmm1, [rdx]       ; xmm1 = A[i]
    mulsd xmm1, [r8]        ; xmm1 = A[i] * B[i]
    addsd xmm0, xmm1        ; sum += A[i] * B[i]
    add rdx, 8              ; next A (a double is 8 bytes)
    add r8, 8               ; next B
    dec rcx                 ; one less element
    jnz L1                  ; repeat until rcx = 0

done:
    movsd [r9], xmm0        ; store the result in sdot
    ret