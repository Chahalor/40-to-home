%macro SECTIONS_BEGIN 0
section .data
	child db "Grace_kid.s", 0
	mode db "w", 0
	code db "%%macro SECTIONS_BEGIN 0%1$csection .data%1$c%2$cchild db %3$cGrace_kid.s%3$c, 0%1$c%2$cmode db %3$cw%3$c, 0%1$c%2$ccode db %3$c%4$s%3$c, 0%1$c%1$csection .text%1$c%2$cglobal main%1$c%2$cextern fprintf%1$c%2$cextern fopen%1$c%2$cextern fclose%1$c%%endmacro%1$c%1$c%%macro SECTIONS_END 0%1$csection .note.GNU-stack noalloc noexec nowrite progbits%1$c%%endmacro%1$c%1$c%%macro RUN 0%1$cmain:%1$c%2$cpush rbp%1$c%2$cmov rbp, rsp%1$c%2$csub rsp, 16%1$c%2$clea rdi, [rel child]%1$c%2$clea rsi, [rel mode]%1$c%2$ccall fopen wrt ..plt%1$c%2$ctest rax, rax%1$c%2$cjz end_if%1$c%2$cmov [rbp - 8], rax%1$c%2$cmov rdi, rax%1$c%2$clea rsi, [rel code]%1$c%2$cmov edx, 10%1$c%2$cmov ecx, 9%1$c%2$cmov r8d, 34%1$c%2$clea r9, [rel code]%1$c%2$cxor eax, eax%1$c%2$ccall fprintf wrt ..plt%1$c%2$cmov rdi, [rbp - 8]%1$c%2$ccall fclose wrt ..plt%1$cend_if:%1$c%2$cxor eax, eax%1$c%2$cmov rsp, rbp%1$c%2$cpop rbp%1$c%2$cret%1$c%%endmacro%1$c%1$cSECTIONS_BEGIN%1$c; Ce programme ecrit son propre code source dans Grace_kid.s%1$cRUN%1$cSECTIONS_END%1$c", 0

section .text
	global main
	extern fprintf
	extern fopen
	extern fclose
%endmacro

%macro SECTIONS_END 0
section .note.GNU-stack noalloc noexec nowrite progbits
%endmacro

%macro RUN 0
main:
	push rbp
	mov rbp, rsp
	sub rsp, 16
	lea rdi, [rel child]
	lea rsi, [rel mode]
	call fopen wrt ..plt
	test rax, rax
	jz end_if
	mov [rbp - 8], rax
	mov rdi, rax
	lea rsi, [rel code]
	mov edx, 10
	mov ecx, 9
	mov r8d, 34
	lea r9, [rel code]
	xor eax, eax
	call fprintf wrt ..plt
	mov rdi, [rbp - 8]
	call fclose wrt ..plt
end_if:
	xor eax, eax
	mov rsp, rbp
	pop rbp
	ret
%endmacro

SECTIONS_BEGIN
; Ce programme ecrit son propre code source dans Grace_kid.s
RUN
SECTIONS_END
