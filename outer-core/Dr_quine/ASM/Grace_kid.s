%define
%macro BOB
	lea rdi, [rel message]
	mov esi, 10
	mov edx, 34
	lea rcx, [rel message]
%endmacro
%define START section .data
; comment
START
