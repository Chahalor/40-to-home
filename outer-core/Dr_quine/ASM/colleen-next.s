section .data
	message db "section .data%1$c	message db %2$c%3$s%2$c, 0%1$c%1$c%1$csection .text%1$c	global main%1$c	extern printf%1$c%1$c; comment outside (nice main bro)%1$cmain:%1$c	; comment inside (thx, it was a lot of work)%1$c	sub rsp, 8%1$c	lea rdi, [rel message]%1$c	mov esi, 10%1$c	mov edx, 34%1$c	lea rcx, [rel message]%1$c	xor eax, eax%1$c	call printf wrt ..plt%1$c	add rsp, 8%1$c	xor eax, eax%1$c	ret%1$c%1$csection .note.GNU-stack noalloc noexec nowrite progbits%1$c", 0


section .text
	global main
	extern printf

; comment outside (nice main bro)
main:
	; comment inside (thx, it was a lot of work)
	sub rsp, 8
	lea rdi, [rel message]
	mov esi, 10
	mov edx, 34
	lea rcx, [rel message]
	xor eax, eax
	call printf wrt ..plt
	add rsp, 8
	xor eax, eax
	ret

section .note.GNU-stack noalloc noexec nowrite progbits
