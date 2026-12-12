.586
.model flat, stdcall
option casemap:none
includelib kernel32.lib
includelib StandartLib.lib

includelib ucrtd.lib
includelib vcruntimed.lib
includelib msvcrtd.lib
includelib msvcprtd.lib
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

s_point STRUCT
	m_x dword ?
	m_y dword ?
s_point ENDS

.const
	_empty byte 0
	_divzero byte "Error: division by zero", 0
	_repneg byte "Error: repeat count must be positive", 0
	_overflow byte "Error: integer overflow", 0
	_lit21 byte "Привет, ", 0
	_lit22 byte "!", 0
	_lit39 byte "GVA", 0
	_lit40 byte "oct = ", 0
	_lit41 byte "big = ", 0
	_lit42 byte "ch = ", 0
	_lit43 byte "p.y = ", 0
	_lit44 byte "2 ^^ 5 = ", 0
	_lit47 byte "12 & 10 = ", 0
	_lit50 byte "grade = ", 0
	_lit53 byte "x < y", 0
	_lit54 byte "x >= y", 0
	_lit60 byte "cycle: ", 0
	_lit65 byte "until: ", 0
	_lit67 byte 0
	_lit68 byte "max = ", 0
	_lit69 byte "min = ", 0
	_lit71 byte "Введите целое число", 0
	_lit72 byte "Удвоенный результат: ", 0
	_lit74 byte "Дата завершения: ", 0
	_lit75 byte " Время завершения: ", 0

.data
	v_Total dword 0
	v_gmark dword 0
	v_hello_s dword offset _empty
	v_grade_c dword 0
	v_oct dword 0
	v_big dword 0
	v_ch dword 0
	v_p s_point <0, 0>
	v_i dword 0
	v_k dword 0
	v_userVal dword 0
	repcnt_11 dword 0

.code
divzero_err PROC
	push offset _divzero
	call rt_logLineStr
	push 1
	call ExitProcess
divzero_err ENDP

overflow_err PROC
	push offset _overflow
	call rt_logLineStr
	push 1
	call ExitProcess
overflow_err ENDP

repcnt_err PROC
	push offset _repneg
	call rt_logLineStr
	push 1
	call ExitProcess
repcnt_err ENDP

	; ======== sum ========
	f_sum PROC USES ebx, p_sum_b:DWORD, p_sum_a:DWORD
	push p_sum_a
	push p_sum_b
	pop ebx
	pop eax
	add eax, ebx
	jno ovf_ok_1
	call overflow_err
ovf_ok_1:
	push eax
	pop eax
	ret
	f_sum ENDP
	; ======== hello ========
	f_hello PROC USES ebx, p_hello_who:DWORD
	push offset _lit21
	push p_hello_who
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	push offset _lit22
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	pop eax
	mov v_hello_s, eax
	push v_hello_s
	pop eax
	ret
	f_hello ENDP
	; ======== grade ========
	f_grade PROC USES ebx, p_grade_points:DWORD
	push 66
	pop eax
	mov v_grade_c, eax
	push p_grade_points
	push 90
	pop ebx
	pop eax
	cmp eax, ebx
	setge al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz else_2
	push 65
	pop eax
	mov v_grade_c, eax
else_2:
	push v_grade_c
	pop eax
	ret
	f_grade ENDP
	; ======== main ========
	main PROC C USES ebx
	push 1251
	call SetConsoleOutputCP
	push 1251
	call SetConsoleCP
		push 0
	pop eax
	mov v_Total, eax
	push 42
	pop eax
	mov v_gmark, eax

	push 15
	pop eax
	mov v_oct, eax
	push 4294967295
	pop eax
	mov v_big, eax
	push 124
	pop eax
	mov v_ch, eax
	push 2
	push 3
	call f_sum
	push eax
	pop eax
	mov v_p.m_x, eax
	push 20
	pop eax
	mov v_p.m_y, eax
	push offset _lit39
	call f_hello
	push eax
	call rt_logLineStr
	push offset _lit40
	call rt_logStr
	push v_oct
	call rt_logLineInt
	push offset _lit41
	call rt_logStr
	push v_big
	call rt_logLineUns
	push offset _lit42
	call rt_logStr
	push v_ch
	call rt_logLineCh
	push offset _lit43
	call rt_logStr
	push v_p.m_y
	call rt_logLineInt
	push offset _lit44
	call rt_logStr
	push 2
	push 5
	pop ebx
	pop eax
	mov ecx, ebx
	mov ebx, eax
	mov eax, 1
pw_3:
	cmp ecx, 0
	jle pwe_3
	imul eax, ebx
	jno ovf_ok_4
	call overflow_err
ovf_ok_4:
	dec ecx
	jmp pw_3
pwe_3:
	push eax
	call rt_logLineInt
	push offset _lit47
	call rt_logStr
	push 12
	push 10
	pop ebx
	pop eax
	and eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit50
	call rt_logStr
	push 95
	call f_grade
	push eax
	call rt_logLineCh
	push v_p.m_x
	push v_p.m_y
	pop ebx
	pop eax
	cmp eax, ebx
	setl al
	movzx eax, al
	push eax
	push v_p.m_x
	push 0
	pop ebx
	pop eax
	cmp eax, ebx
	setne al
	movzx eax, al
	push eax
	pop ebx
	pop eax
	test eax, eax
	setnz al
	test ebx, ebx
	setnz bl
	and al, bl
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz else_5
	push offset _lit53
	call rt_logLineStr
	jmp endif_5
else_5:
	push offset _lit54
	call rt_logLineStr
endif_5:
	push 0
	pop eax
	mov v_i, eax
	push 1
	pop eax
	mov v_i, eax
cycle_6:
	push v_i
	push 3
	pop ebx
	pop eax
	cmp eax, ebx
	setle al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz endcycle_6
	push v_Total
	push v_i
	pop ebx
	pop eax
	add eax, ebx
	jno ovf_ok_8
	call overflow_err
ovf_ok_8:
	push eax
	pop eax
	mov v_Total, eax
	push v_i
	push 1
	pop ebx
	pop eax
	add eax, ebx
	jno ovf_ok_7
	call overflow_err
ovf_ok_7:
	push eax
	pop eax
	mov v_i, eax
	jmp cycle_6
endcycle_6:
	push offset _lit60
	call rt_logStr
	push v_Total
	call rt_logLineInt
	push 234
	pop eax
	mov v_k, eax
	push v_k
	call rt_logLineInt
while_9:
	push v_k
	push 4
	pop ebx
	pop eax
	cmp eax, ebx
	setl al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz endwhile_9
	push v_k
	push 1
	pop ebx
	pop eax
	add eax, ebx
	jno ovf_ok_10
	call overflow_err
ovf_ok_10:
	push eax
	pop eax
	mov v_k, eax
	jmp while_9
endwhile_9:
	push offset _lit65
	call rt_logStr
	push v_k
	call rt_logLineInt
	push 1
	pop eax
	cmp eax, 0
	jg rep_ok_11
	call repcnt_err
rep_ok_11:
	mov repcnt_11, eax
rep_11:
	cmp repcnt_11, 0
	jle endrep_11
	push v_gmark
	call rt_logCh
	dec repcnt_11
	jmp rep_11
endrep_11:
	push offset _lit67
	call rt_logLineStr
	push offset _lit68
	call rt_logStr
	push v_p.m_x
	push v_p.m_y
	call rt_maxInt
	push eax
	call rt_logLineInt
	push offset _lit69
	call rt_logStr
	push v_p.m_x
	push v_p.m_y
	call rt_minInt
	push eax
	call rt_logLineInt
	push offset _lit71
	call rt_logLineStr
	lea eax, v_userVal
	push eax
	call rt_tellInt
	push offset _lit72
	call rt_logLineStr
	push v_userVal
	push 2
	pop ebx
	pop eax
	imul eax, ebx
	jno ovf_ok_12
	call overflow_err
ovf_ok_12:
	push eax
	call rt_logLineInt
	push offset _lit74
	call rt_date
	push eax
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	push offset _lit75
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	call rt_time
	push eax
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	call rt_logLineStr
	push 0
	pop eax
	ret
	xor eax, eax
	push 0
	call ExitProcess
	main ENDP

end
