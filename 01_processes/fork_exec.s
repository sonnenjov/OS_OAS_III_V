	.file	"fork_exec.c"
	.text
	.section	.rodata
.LC0:
	.string	"Fork failed"
.LC1:
	.string	"-a"
.LC2:
	.string	"-l"
.LC3:
	.string	"ls"
.LC4:
	.string	"/bin/ls"
.LC5:
	.string	"Child Complete"
	.text
	.globl	main
	.type	main, @function
main:
.LFB6:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$32, %rsp
	movl	%edi, -20(%rbp)
	movq	%rsi, -32(%rbp)
	call	fork@PLT
	movl	%eax, -4(%rbp)
	cmpl	$0, -4(%rbp)
	jns	.L2
	movq	stderr(%rip), %rax
	leaq	.LC0(%rip), %rdi
	movq	%rax, %rcx
	movl	$11, %edx
	movl	$1, %esi
	call	fwrite@PLT
	movl	$1, %eax
	jmp	.L3
.L2:
	cmpl	$0, -4(%rbp)
	jne	.L4
	leaq	.LC1(%rip), %rcx
	leaq	.LC2(%rip), %rdx
	leaq	.LC3(%rip), %rsi
	leaq	.LC4(%rip), %rax
	movl	$0, %r8d
	movq	%rax, %rdi
	movl	$0, %eax
	call	execlp@PLT
	jmp	.L5
.L4:
	movl	$0, %edi
	call	wait@PLT
	leaq	.LC5(%rip), %rax
	movq	%rax, %rdi
	movl	$0, %eax
	call	printf@PLT
.L5:
	movl	$0, %eax
.L3:
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE6:
	.size	main, .-main
	.ident	"GCC: (GNU) 16.2.1 20260810"
	.section	.note.GNU-stack,"",@progbits
