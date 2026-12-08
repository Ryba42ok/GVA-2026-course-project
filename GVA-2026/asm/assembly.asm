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
rt_tellInt PROTO :DWORD
rt_tellUns PROTO :DWORD
rt_tellStr PROTO :DWORD
rt_tellCh PROTO :DWORD

.stack 4096

s_struct STRUCT
	m_a dword ?
	m_b dword ?
s_struct ENDS

.const
	_empty byte 0
	_divzero byte "Error: division by zero", 0
	_repneg byte "Error: repeat count must be positive
", 0
	_lit17 byte "As above, so below", 0
	_lit18 byte "Dismantled piece by piece, what's left will not decease", 0
	_lit19 byte "As within, so without", 0
	_lit20 byte "The seasons bring relief, let me live and die in peace", 0
	_lit21 byte "asd", 0
	_lit29 byte "asd", 0
	_lit36 byte "vova", 0
	_lit38 byte "Введите поле str.a", 0
	_lit40 byte "Hello, World", 0
	_lit42 byte " Hello ", 0
	_lit43 byte "asdasd", 0
	_lit45 byte "Date:     ", 0
	_lit46 byte "Time:              ", 0
	_lit52 byte "sa", 0
	_lit57 byte "max(10, 25) = ", 0
	_lit58 byte "after swap: a = ", 0
	_lit59 byte ", b = ", 0
	_lit69 byte "REDACTED", 0
	_lit70 byte "Sum of squares 1..10: ", 0
	_lit80 byte "Привет", 0
	_lit85 byte "is equal", 0
	_lit86 byte "not equal", 0
	_lit98 byte 0
	_lit100 byte 0
	_lit101 byte 0
	_lit102 byte "name", 0
	_lit103 byte "asd", 0

.data
	v_funci dword 0
	v_funcnow dword offset _empty
	v_xyx dword offset _empty
	v_fia dword offset _empty
	v_today dword offset _empty
	v_now dword offset _empty
	v_name dword offset _empty
	v_str s_struct <0, offset _empty>
	v_res dword offset _empty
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
	v_v dword 0
	v_namea dword offset _empty
	v_greeting dword offset _empty
	repcnt_2 dword 0

.code
divzero_err PROC
	push offset _divzero
	call rt_logLineStr
	push 1
	call ExitProcess
divzero_err ENDP

repcnt_err PROC
	push offset _repneg
	call rt_logLineStr
	push 1
	call ExitProcess
repcnt_err ENDP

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
	test ebx, ebx
	jnz dz_ok_1
	call divzero_err
dz_ok_1:
	xor edx, edx
	div ebx
	push eax
	pop eax
	ret
	f_func ENDP
	; ======== memnt ========
	f_memnt PROC USES ebx
	push offset _lit17
	call rt_logLineStr
	push offset _lit18
	call rt_logStr
	push offset _lit19
	call rt_logLineStr
	push offset _lit20
	call rt_logStr
	push offset _lit21
	pop eax
	ret
	f_memnt ENDP
	; ======== structFunc ========
	f_structFunc PROC USES ebx, p_structFunca:DWORD
	push p_structFunca
	push 42
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	ret
	f_structFunc ENDP
	; ======== fi ========
	f_fi PROC USES ebx, p_fifi:DWORD
	push p_fifi
	pop eax
	ret
	f_fi ENDP
	; ======== main ========
	main PROC C USES ebx
	push 1251
	call SetConsoleOutputCP
	push 1251
	call SetConsoleCP
		push offset _lit29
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
	push offset _lit36
	pop eax
	mov v_name, eax
	push offset _lit38
	call rt_logLineStr
	push v_str.m_a
	push 2
	pop ebx
	pop eax
	add eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit40
	pop eax
	mov v_str.m_b, eax
	push offset _lit42
	push v_str.m_b
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	push offset _lit43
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
	push 2
	pop eax
	mov v_str.m_a, eax
	push v_str.m_a
	call f_structFunc
	push eax
	call rt_logLineInt
	push offset _lit45
	call rt_logStr
	push v_today
	call rt_logLineStr
	push offset _lit46
	call rt_logStr
	push v_now
	call rt_logLineStr
	push 1
	pop eax
	mov v_ga, eax
	push 0
	pop eax
	mov v_gb, eax
	push offset _lit52
	call f_fi
	push eax
	pop eax
	mov v_ident, eax
	push v_ident
	call rt_logLineStr
	push 10
	pop eax
	mov v_x, eax
	push 25
	pop eax
	mov v_y, eax
	push offset _lit57
	call rt_logStr
	push v_x
	push v_y
	call rt_maxUns
	push eax
	call rt_logLineUns
	push offset v_x
	push offset v_y
	call rt_swap
	push offset _lit58
	call rt_logStr
	push v_x
	call rt_logUns
	push offset _lit59
	call rt_logStr
	push v_y
	call rt_logLineUns
	push 0
	pop eax
	mov v_total, eax
	push 1
	pop eax
	mov v_i, eax
	push v_i
	push 1
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_i, eax
	push 5
	push 8
	pop ebx
	pop eax
	sub eax, ebx
	push eax
	pop eax
	cmp eax, 0
	jg rep_ok_2
	call repcnt_err
rep_ok_2:
	mov repcnt_2, eax
rep_2:
	cmp repcnt_2, 0
	jle endrep_2
	push v_total
	push v_i
	push 2
	pop ebx
	pop eax
	mov ecx, ebx
	mov ebx, eax
	mov eax, 1
pw_3:
	cmp ecx, 0
	jbe pwe_3
	imul eax, ebx
	dec ecx
	jmp pw_3
pwe_3:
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
	push offset _lit69
	call rt_logLineStr
	dec repcnt_2
	jmp rep_2
endrep_2:
	push offset _lit70
	call rt_logStr
	push v_total
	call rt_logLineUns
	push 5
	push 0
	pop ebx
	pop eax
	mov ecx, ebx
	mov ebx, eax
	mov eax, 1
pw_4:
	cmp ecx, 0
	jle pwe_4
	imul eax, ebx
	dec ecx
	jmp pw_4
pwe_4:
	push eax
	call rt_logLineInt
	push 2147483647
	pop eax
	mov v_minusSum, eax
	push 5
	pop eax
	mov v_j, eax
	push 1
	pop eax
	neg eax
	push eax
	pop eax
	mov v_j, eax
cycle_5:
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
	jz endcycle_5
	push offset _lit80
	call rt_logStr
	push v_j
	push 1
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_j, eax
	jmp cycle_5
endcycle_5:
	push 49
	pop eax
	mov v_char, eax
	push v_char
	call rt_logLineCh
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
	jz else_6
	push offset _lit85
	call rt_logLineStr
	jmp endif_6
else_6:
	push offset _lit86
	call rt_logLineStr
endif_6:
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
	push 4294967295
	pop eax
	mov v_mask, eax
	push 123
	pop eax
	mov v_v, eax
	push v_mask
	call rt_logLineUns
	push 100
	push 2
	push 1
	pop ebx
	pop eax
	sub eax, ebx
	push eax
	pop ebx
	pop eax
	test ebx, ebx
	jnz dz_ok_7
	call divzero_err
dz_ok_7:
	cdq
	idiv ebx
	push eax
	call rt_logLineInt
	push offset _lit98
	pop eax
	mov v_namea, eax
	push offset _lit100
	push offset _lit101
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	pop eax
	mov v_greeting, eax
	push offset _lit102
	push offset _lit103
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	call rt_logLineInt
	push 0
	pop eax
	ret
	xor eax, eax
	push 0
	call ExitProcess
	main ENDP

end
