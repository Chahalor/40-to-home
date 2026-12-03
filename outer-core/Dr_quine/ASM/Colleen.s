section .data
	message db "section .data%1$c%2$cmessage db %3$c%4$s%3$c, 0%1$c%1$csection .text%1$c%2$cglobal main%1$c%2$cextern printf%1$c%1$csend_programm:%1$c%2$clea rax, [rel message]%1$c%2$cret%1$c%1$c; comment%1$cmain:%1$c%2$c; comment%1$c%2$csub rsp, 8%1$c%1$c	call send_programm%1$c%2$cmov rdi, rax%1$c%1$c%2$cmov esi, 10%1$c%2$cmov edx, 9%1$c%2$cmov ecx, 34%1$c%2$cmov r8, rdi%1$c%1$c%2$cxor eax, eax%1$c%2$ccall printf wrt ..plt%1$c%1$c%2$cadd rsp, 8%1$c%2$cxor eax, eax%1$c%2$cret%1$c%1$csection .note.GNU-stack noalloc noexec nowrite progbits%1$c", 0

section .text
	global main
	extern printf

send_programm:
	lea rax, [rel message]
	ret

; comment
main:
	; comment
	sub rsp, 8

	call send_programm
	mov rdi, rax

	mov esi, 10
	mov edx, 9
	mov ecx, 34
	mov r8, rdi

	xor eax, eax
	call printf wrt ..plt

	add rsp, 8
	xor eax, eax
	ret

section .note.GNU-stack noalloc noexec nowrite progbits
