	.file	"row_update.cpp"
	.intel_syntax noprefix
	.text
	.p2align 4
	.globl	row_update
	.type	row_update, @function
row_update:
.LFB0:
	.cfi_startproc
	mov	rcx, rdi
	mov	edi, edx
	test	edx, edx
	jle	.L14
	lea	eax, -1[rdx]
	cmp	eax, 6
	jbe	.L8
	shr	edx, 3
	vbroadcastss	ymm2, xmm0
	xor	eax, eax
	sal	rdx, 5
	.p2align 5
	.p2align 4
	.p2align 3
.L4:
	vmulps	ymm1, ymm2, YMMWORD PTR [rsi+rax]
	vaddps	ymm1, ymm1, YMMWORD PTR [rcx+rax]
	vmovups	YMMWORD PTR [rcx+rax], ymm1
	add	rax, 32
	cmp	rax, rdx
	jne	.L4
	mov	eax, edi
	and	eax, -8
	mov	edx, eax
	cmp	edi, eax
	je	.L16
	vzeroupper
.L3:
	mov	r8d, edi
	sub	r8d, edx
	lea	r9d, -1[r8]
	cmp	r9d, 2
	jbe	.L6
	lea	r9, [rcx+rdx*4]
	vbroadcastss	xmm1, xmm0
	vmulps	xmm1, xmm1, XMMWORD PTR [rsi+rdx*4]
	mov	edx, r8d
	vaddps	xmm1, xmm1, XMMWORD PTR [r9]
	and	edx, -4
	add	eax, edx
	and	r8d, 3
	vmovups	XMMWORD PTR [r9], xmm1
	je	.L14
.L6:
	movsx	r9, eax
	lea	rdx, 0[0+r9*4]
	vmulss	xmm1, xmm0, DWORD PTR [rsi+r9*4]
	lea	r8, [rcx+rdx]
	vaddss	xmm1, xmm1, DWORD PTR [r8]
	vmovss	DWORD PTR [r8], xmm1
	lea	r8d, 1[rax]
	cmp	edi, r8d
	jle	.L14
	lea	r8, 4[rcx+rdx]
	vmulss	xmm1, xmm0, DWORD PTR 4[rsi+rdx]
	add	eax, 2
	vaddss	xmm1, xmm1, DWORD PTR [r8]
	vmovss	DWORD PTR [r8], xmm1
	cmp	edi, eax
	jle	.L14
	lea	rax, 8[rcx+rdx]
	vmulss	xmm0, xmm0, DWORD PTR 8[rsi+rdx]
	vaddss	xmm0, xmm0, DWORD PTR [rax]
	vmovss	DWORD PTR [rax], xmm0
.L14:
	ret
	.p2align 4,,10
	.p2align 3
.L16:
	vzeroupper
	ret
.L8:
	xor	edx, edx
	xor	eax, eax
	jmp	.L3
	.cfi_endproc
.LFE0:
	.size	row_update, .-row_update
	.ident	"GCC: (Debian 14.2.0-19) 14.2.0"
	.section	.note.GNU-stack,"",@progbits
