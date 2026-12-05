.586
.model flat, stdcall
includelib kernel32.lib
includelib StandartLib.lib

ExitProcess PROTO, dwExitCode:DWORD
SetConsoleOutputCP PROTO, :DWORD
SetConsoleCP PROTO, :DWORD
rt_logInt PROTO :DWORD
rt_logUns PROTO :DWORD
rt_logStr PROTO :DWORD
rt_logLineInt PROTO :DWORD
rt_logLineUns PROTO :DWORD
rt_logLineStr PROTO :DWORD
rt_tell PROTO :DWORD
rt_date PROTO
rt_time PROTO
rt_swap PROTO :DWORD, :DWORD
rt_maxInt PROTO :DWORD, :DWORD
rt_maxUns PROTO :DWORD, :DWORD
rt_minInt PROTO :DWORD, :DWORD
rt_minUns PROTO :DWORD, :DWORD
rt_concat PROTO :DWORD, :DWORD
rt_strcmp PROTO :DWORD, :DWORD
rt_logCh PROTO :DWORD
rt_logLineCh PROTO :DWORD

.stack 4096

s_struct STRUCT
	m_a dword ?
	m_b dword ?
s_struct ENDS

.const
	_empty byte 0
	_lit20 byte "asd", 0
	_lit28 byte "Hello, World", 0
	_lit30 byte " Hello ", 0
	_lit31 byte "asdasd", 0
	_lit33 byte "hello", 0
	_lit34 byte "Date:     ", 0
	_lit35 byte "Time:              ", 0
	_lit41 byte "sa", 0
	_lit46 byte "max(10, 25) = ", 0
	_lit47 byte "after swap: a = ", 0
	_lit48 byte ", b = ", 0
	_lit56 byte "Sum of squares 1..10: ", 0
	_lit63 byte "Привет", 0
	_lit68 byte "is equal", 0
	_lit69 byte "not equal", 0
	_lit79 byte 0
	_lit81 byte 0

.data
	v_funci dword 0
	v_funcnow dword offset _empty
	v_xyx dword offset _empty
	v_fia dword offset _empty
	v_today dword offset _empty
	v_now dword offset _empty
	v_str s_struct <0, offset _empty>
	v_res dword offset _empty
	v_name dword offset _empty
	v_ga dword 0
	v_gb dword 0
	v_ident dword offset _empty
	v_x dword 0
	v_y dword 0
	v_total dword 0
	v_i dword 0
	v_minusSum dword 0
	v_j dword 0
	v_char dword 0
	v_bitOperation dword 0
	v_mask dword 0
	v_namea dword offset _empty
	v_greeting dword offset _empty
	repcnt_1 dword 0

.code
	; ======== func ========
	f_func PROC USES ebx, p_funca:DWORD
	push 100
	pop eax
	mov v_funci, eax
	call rt_time
	push eax
	pop eax
	mov v_funcnow, eax
	push 10
	push 1
	push 1
	pop ebx
	pop eax
	sub eax, ebx
	push eax
	pop ebx
	pop eax
	xor edx, edx
	div ebx
	push eax
	pop eax
	ret
	xor eax, eax
	ret
	f_func ENDP
	; ======== fi ========
	f_fi PROC USES ebx, p_fifi:DWORD
	push p_fifi
	pop eax
	ret
	xor eax, eax
	ret
	f_fi ENDP
	; ======== main ========
	main PROC C USES ebx
	push 1251
	call SetConsoleOutputCP
	push 1251
	call SetConsoleCP
	push offset _lit20
	pop eax
	mov v_xyx, eax
	call rt_date
	push eax
	pop eax
	mov v_today, eax
	call rt_time
	push eax
	pop eax
	mov v_now, eax
	push 1
	pop eax
	mov v_str.m_a, eax
	push offset _lit28
	pop eax
	mov v_str.m_b, eax
	push offset _lit30
	push v_str.m_b
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	push offset _lit31
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	pop eax
	mov v_res, eax
	push v_res
	call rt_logLineStr
	push eax
	pop eax
	push offset _lit33
	pop eax
	mov v_name, eax
	push offset _lit34
	call rt_logStr
	push eax
	pop eax
	push v_today
	call rt_logLineStr
	push eax
	pop eax
	push offset _lit35
	call rt_logStr
	push eax
	pop eax
	push v_now
	call rt_logLineStr
	push eax
	pop eax
	push 1
	pop eax
	mov v_ga, eax
	push 0
	pop eax
	mov v_gb, eax
	push offset _lit41
	call f_fi
	push eax
	pop eax
	mov v_ident, eax
	push 10
	pop eax
	mov v_x, eax
	push 25
	pop eax
	mov v_y, eax
	push offset _lit46
	call rt_logStr
	push eax
	pop eax
	push v_x
	push v_y
	call rt_maxUns
	push eax
	call rt_logLineUns
	push eax
	pop eax
	push offset v_x
	push offset v_y
	call rt_swap
	push offset _lit47
	call rt_logStr
	push eax
	pop eax
	push v_x
	call rt_logUns
	push eax
	pop eax
	push offset _lit48
	call rt_logStr
	push eax
	pop eax
	push v_y
	call rt_logLineUns
	push eax
	pop eax
	push 0
	pop eax
	mov v_total, eax
	push 1
	pop eax
	mov v_i, eax
	push 10
	pop eax
	mov repcnt_1, eax
rep_1:
	cmp repcnt_1, 0
	jle endrep_1
	push v_total
	push v_i
	push 2
	pop ebx
	pop eax
	mov ecx, ebx
	mov ebx, eax
	mov eax, 1
pw_2:
	cmp ecx, 0
	jbe pwe_2
	imul eax, ebx
	dec ecx
	jmp pw_2
pwe_2:
	push eax
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_total, eax
	push v_i
	push 1
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_i, eax
	dec repcnt_1
	jmp rep_1
endrep_1:
	push offset _lit56
	call rt_logStr
	push eax
	pop eax
	push v_total
	call rt_logLineUns
	push eax
	pop eax
	push 2147483647
	pop eax
	mov v_minusSum, eax
	push 0
	pop eax
	mov v_j, eax
cycle_3:
	push v_j
	push 9
	pop ebx
	pop eax
	cmp eax, ebx
	setl al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz endcycle_3
	push offset _lit63
	call rt_logStr
	push eax
	pop eax
	push v_j
	push 1
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_j, eax
	jmp cycle_3
endcycle_3:
	push 49
	pop eax
	mov v_char, eax
	push v_char
	call rt_logLineCh
	push eax
	pop eax
	push 97
	push 98
	pop ebx
	pop eax
	cmp eax, ebx
	setl al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz else_4
	push offset _lit68
	call rt_logLineStr
	push eax
	pop eax
	jmp endif_4
else_4:
	push offset _lit69
	call rt_logLineStr
	push eax
	pop eax
endif_4:
	push 5
	push 4
	pop ebx
	pop eax
	and eax, ebx
	push eax
	pop eax
	mov v_bitOperation, eax
	push v_bitOperation
	call rt_logLineInt
	push eax
	pop eax
	push 4294967295
	pop eax
	mov v_mask, eax
	push v_mask
	call rt_logLineUns
	push eax
	pop eax
	push 100
	push 2
	push 2
	pop ebx
	pop eax
	sub eax, ebx
	push eax
	pop ebx
	pop eax
	cdq
	idiv ebx
	push eax
	call rt_logLineInt
	push eax
	pop eax
	push offset _lit79
	pop eax
	mov v_namea, eax
	push offset _lit81
	push v_name
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	pop eax
	mov v_greeting, eax
	push v_greeting
	call rt_logLineStr
	push eax
	pop eax
	push 0
	pop eax
	ret
	xor eax, eax
	ret
	main ENDP

end
