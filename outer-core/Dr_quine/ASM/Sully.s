%define COUNT 5
%ifidn __FILE__, "Sully.s"
%assign NEXT COUNT
%else
%assign NEXT COUNT - 1
%endif
%defstr NEXT_STR NEXT

section .data
	code db "%%define COUNT %5$d%1$c%%ifidn __FILE__, %3$cSully.s%3$c%1$c%%assign NEXT COUNT%1$c%%else%1$c%%assign NEXT COUNT - 1%1$c%%endif%1$c%%defstr NEXT_STR NEXT%1$c%1$csection .data%1$c%2$ccode db %3$c%4$s%3$c, 0%1$c%2$cchild db %3$cSully_%3$c, NEXT_STR, %3$c.s%3$c, 0%1$c%2$ccmd db %3$cnasm -f elf64 Sully_%3$c, NEXT_STR, %3$c.s -o Sully_%3$c, NEXT_STR, %3$c.o && gcc Sully_%3$c, NEXT_STR, %3$c.o -o Sully_%3$c, NEXT_STR, %3$c && ./Sully_%3$c, NEXT_STR, 0%1$c%2$cmode db %3$cw%3$c, 0%1$c%1$csection .text%1$c%2$cglobal main%1$c%2$cextern fprintf%1$c%2$cextern fopen%1$c%2$cextern fclose%1$c%2$cextern system%1$c%1$c%%macro FOPEN 2%1$c%2$clea rdi, [rel %%1]%1$c%2$clea rsi, [rel %%2]%1$c%2$ccall fopen wrt ..plt%1$c%%endmacro%1$c%1$c%%macro FPRINTF 2%1$c%2$cmov rdi, %%1%1$c%2$clea rsi, [rel %%2]%1$c%2$cmov edx, 10%1$c%2$cmov ecx, 9%1$c%2$cmov r8d, 34%1$c%2$clea r9, [rel %%2]%1$c%2$csub rsp, 16%1$c%2$cmov qword [rsp], NEXT%1$c%2$cxor eax, eax%1$c%2$ccall fprintf wrt ..plt%1$c%2$cadd rsp, 16%1$c%%endmacro%1$c%1$c%%macro SYSTEM 1%1$c%2$clea rdi, [rel %%1]%1$c%2$ccall system wrt ..plt%1$c%%endmacro%1$c%1$cmain:%1$c%2$cpush rbp%1$c%2$cmov rbp, rsp%1$c%2$csub rsp, 16%1$c%2$cmov eax, NEXT%1$c%2$ccmp eax, 0%1$c%2$cjl end%1$c%2$cFOPEN child, mode%1$c%2$ctest rax, rax%1$c%2$cjz end%1$c%2$cmov [rbp - 8], rax%1$c%2$cFPRINTF rax, code%1$c%2$cmov rdi, [rbp - 8]%1$c%2$ccall fclose wrt ..plt%1$c%2$cSYSTEM cmd%1$cend:%1$c%2$cxor eax, eax%1$c%2$cmov rsp, rbp%1$c%2$cpop rbp%1$c%2$cret%1$c%1$csection .note.GNU-stack noalloc noexec nowrite progbits%1$c", 0
	child db "Sully_", NEXT_STR, ".s", 0
	cmd db "nasm -f elf64 Sully_", NEXT_STR, ".s -o Sully_", NEXT_STR, ".o && gcc Sully_", NEXT_STR, ".o -o Sully_", NEXT_STR, " && ./Sully_", NEXT_STR, 0
	mode db "w", 0

section .text
	global main
	extern fprintf
	extern fopen
	extern fclose
	extern system

%macro FOPEN 2
	lea rdi, [rel %1]
	lea rsi, [rel %2]
	call fopen wrt ..plt
%endmacro

%macro FPRINTF 2
	mov rdi, %1
	lea rsi, [rel %2]
	mov edx, 10
	mov ecx, 9
	mov r8d, 34
	lea r9, [rel %2]
	sub rsp, 16
	mov qword [rsp], NEXT
	xor eax, eax
	call fprintf wrt ..plt
	add rsp, 16
%endmacro

%macro SYSTEM 1
	lea rdi, [rel %1]
	call system wrt ..plt
%endmacro

main:
	push rbp
	mov rbp, rsp
	sub rsp, 16
	mov eax, NEXT
	cmp eax, 0
	jl end
	FOPEN child, mode
	test rax, rax
	jz end
	mov [rbp - 8], rax
	FPRINTF rax, code
	mov rdi, [rbp - 8]
	call fclose wrt ..plt
	SYSTEM cmd
end:
	xor eax, eax
	mov rsp, rbp
	pop rbp
	ret

section .note.GNU-stack noalloc noexec nowrite progbits
