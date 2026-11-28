section .data

section .text
bits 64
default rel

global x86_SAXPY

x86_SAXPY:
	; Argument list:
	;   1st:  float a --> xmm0
	;   2nd: float* x --> rdx
	;   3rd: float* y --> r8
	;   4th: float* z --> r9
	;   5th: int size --> [rbp+32]

	push rbp
	mov rbp, rsp
	add rbp, 16

	mov r10, 0  ; current index (i)
	mov r11d, [rbp+32]  ; size (note: zeros out upper 32 bits of r11)

loop_start:
	movss xmm1, [rdx+4*r10]  ; x[i]
	movss xmm2, [r8+4*r10]   ; y[i]
	
	vmulss xmm3, xmm0, xmm1  ; temp = a * x[i]
	addss xmm3, xmm2         ; temp += y[i]

	movss [r9+4*r10], xmm3   ; z[i] = temp
	inc r10                  ; increment i

	; if i is not equal to size, go back to start of loop
	cmp r10, r11
	jne loop_start

	pop rbp
	ret
