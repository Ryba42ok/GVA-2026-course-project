.586
.model flat, stdcall
option casemap:none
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

s_student STRUCT
	m_name dword ?
	m_age dword ?
	m_score dword ?
	m_grade dword ?
s_student ENDS

.const
	_empty byte 0
	_divzero byte "Error: division by zero", 0
	_repneg byte "Error: repeat count must be positive", 0
	_lit16 byte "GVA-2026", 0
	_lit40 byte "Привет, ", 0
	_lit41 byte "!", 0
	_lit51 byte "=== Контрольный пример GVA-2026 ===", 0
	_lit65 byte 0
	_lit68 byte "dec = ", 0
	_lit69 byte "0d100 = ", 0
	_lit70 byte "0o17 = ", 0
	_lit71 byte "uns = ", 0
	_lit72 byte "0o777u = ", 0
	_lit73 byte "neg = ", 0
	_lit74 byte "symbol = ", 0
	_lit79 byte "a + b = ", 0
	_lit80 byte "a - b = ", 0
	_lit81 byte "a * b = ", 0
	_lit82 byte "a / b = ", 0
	_lit83 byte "2 ^^ 10 = ", 0
	_lit86 byte "a & b = ", 0
	_lit87 byte "a or b = ", 0
	_lit88 byte "a xor b = ", 0
	_lit89 byte "~a = ", 0
	_lit90 byte "-(a+b)*2 = ", 0
	_lit92 byte "приоритеты: ", 0
	_lit100 byte "Hello", 0
	_lit102 byte ", ", 0
	_lit103 byte "World", 0
	_lit104 byte "GVA", 0
	_lit106 byte "Vova", 0
	_lit110 byte "student: ", 0
	_lit111 byte "age + 1 = ", 0
	_lit113 byte "score = ", 0
	_lit114 byte "grade = ", 0
	_lit115 byte "sum(3, 4) = ", 0
	_lit118 byte "fact(6) = ", 0
	_lit120 byte "sum(fact(3), sum(1, 2)) = ", 0
	_lit124 byte "a > b", 0
	_lit125 byte "a < b", 0
	_lit126 byte "a >= b", 0
	_lit129 byte "a == 17 and b != 0", 0
	_lit132 byte "a <= 0 or b >= 5", 0
	_lit133 byte "not a == b", 0
	_lit136 byte "'a' < 'b'", 0
	_lit144 byte "cycle: 1+..+10 = ", 0
	_lit149 byte "until: gcounter = ", 0
	_lit154 byte "repeat: cnt = ", 0
	_lit157 byte 0
	_lit158 byte "max(a, b) = ", 0
	_lit159 byte "min(a, b) = ", 0
	_lit163 byte "swap: x = ", 0
	_lit164 byte ", y = ", 0
	_lit165 byte "date: ", 0
	_lit166 byte "time: ", 0
	_lit169 byte "Введите число: ", 0
	_lit170 byte "userNum * 2 = ", 0

.data
	v_gcounter dword 0
	v_gtitle dword offset _empty
	v_glimit dword 0
	v_gmark dword 0
	v_sum_r dword 0
	v_fact_r dword 0
	v_square_u dword 0
	v_hello_s dword offset _empty
	v_mark_c dword 0
	v_variable dword 0
	v_dec dword 0
	v_dlit dword 0
	v_oct dword 0
	v_ulit dword 0
	v_uoct dword 0
	v_neg dword 0
	v_empty dword offset _empty
	v_ch dword 0
	v_a dword 0
	v_b dword 0
	v_first dword offset _empty
	v_full dword offset _empty
	v_st s_student <offset _empty, 0, 0, 0>
	v_i dword 0
	v_total dword 0
	v_k dword 0
	v_cnt dword 0
	v_x dword 0
	v_y dword 0
	v_userNum dword 0
	v_maxValue dword 0
	v_maxValue2 dword 0
	repcnt_2 dword 0
	repcnt_15 dword 0
	repcnt_16 dword 0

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

	; ======== sum ========
	f_sum PROC USES ebx, p_sum_b:DWORD, p_sum_a:DWORD
	push p_sum_a
	push p_sum_b
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_sum_r, eax
	push v_sum_r
	pop eax
	ret
	f_sum ENDP
	; ======== fact ========
	f_fact PROC USES ebx, p_fact_n:DWORD
	push 1
	pop eax
	mov v_fact_r, eax
	push p_fact_n
	push 1
	pop ebx
	pop eax
	cmp eax, ebx
	setg al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz else_1
	push p_fact_n
	push p_fact_n
	push 1
	pop ebx
	pop eax
	sub eax, ebx
	push eax
	call f_fact
	push eax
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	pop eax
	mov v_fact_r, eax
else_1:
	push v_fact_r
	pop eax
	ret
	f_fact ENDP
	; ======== square ========
	f_square PROC USES ebx, p_square_v:DWORD
	push 0
	pop eax
	mov v_square_u, eax
	push 0
	pop eax
	mov v_square_u, eax
	push p_square_v
	pop eax
	cmp eax, 0
	jg rep_ok_2
	call repcnt_err
rep_ok_2:
	mov repcnt_2, eax
rep_2:
	cmp repcnt_2, 0
	jle endrep_2
	push v_square_u
	push 1
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_square_u, eax
	dec repcnt_2
	jmp rep_2
endrep_2:
	push v_square_u
	push v_square_u
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	pop eax
	ret
	f_square ENDP
	; ======== hello ========
	f_hello PROC USES ebx, p_hello_who:DWORD
	push offset _lit40
	push p_hello_who
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	push offset _lit41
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
	; ======== mark ========
	f_mark PROC USES ebx, p_mark_points:DWORD
	push 70
	pop eax
	mov v_mark_c, eax
	push p_mark_points
	push 90
	pop ebx
	pop eax
	cmp eax, ebx
	setge al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz else_3
	push 65
	pop eax
	mov v_mark_c, eax
	jmp endif_3
else_3:
	push 66
	pop eax
	mov v_mark_c, eax
endif_3:
	push v_mark_c
	pop eax
	ret
	f_mark ENDP
	; ======== main ========
	main PROC C USES ebx
	push 1251
	call SetConsoleOutputCP
	push 1251
	call SetConsoleCP
		push 0
	pop eax
	mov v_gcounter, eax
	push offset _lit16
	pop eax
	mov v_gtitle, eax
	push 100
	pop eax
	mov v_glimit, eax
	push 42
	pop eax
	mov v_gmark, eax
	push 1
	pop eax
	mov v_variable, eax

	push offset _lit51
	call rt_logLineStr
	push v_gtitle
	call rt_logLineStr
	push 255
	pop eax
	mov v_dec, eax
	push 100
	pop eax
	mov v_dlit, eax
	push 15
	pop eax
	mov v_oct, eax
	push 4000000000
	pop eax
	mov v_ulit, eax
	push 511
	pop eax
	mov v_uoct, eax
	push 42
	pop eax
	neg eax
	push eax
	pop eax
	mov v_neg, eax
	push offset _lit65
	pop eax
	mov v_empty, eax
	push 103
	pop eax
	mov v_ch, eax
	push offset _lit68
	call rt_logStr
	push v_dec
	call rt_logLineInt
	push offset _lit69
	call rt_logStr
	push v_dlit
	call rt_logLineInt
	push offset _lit70
	call rt_logStr
	push v_oct
	call rt_logLineInt
	push offset _lit71
	call rt_logStr
	push v_ulit
	call rt_logLineUns
	push offset _lit72
	call rt_logStr
	push v_uoct
	call rt_logLineUns
	push offset _lit73
	call rt_logStr
	push v_neg
	call rt_logLineInt
	push offset _lit74
	call rt_logStr
	push v_ch
	call rt_logLineCh
	push v_empty
	call rt_logLineStr
	push 17
	pop eax
	mov v_a, eax
	push 5
	pop eax
	mov v_b, eax
	push offset _lit79
	call rt_logStr
	push v_a
	push v_b
	pop ebx
	pop eax
	add eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit80
	call rt_logStr
	push v_a
	push v_b
	pop ebx
	pop eax
	sub eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit81
	call rt_logStr
	push v_a
	push v_b
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit82
	call rt_logStr
	push v_a
	push v_b
	pop ebx
	pop eax
	test ebx, ebx
	jnz dz_ok_4
	call divzero_err
dz_ok_4:
	cdq
	idiv ebx
	push eax
	call rt_logLineInt
	push offset _lit83
	call rt_logStr
	push 2
	push 10
	pop ebx
	pop eax
	mov ecx, ebx
	mov ebx, eax
	mov eax, 1
pw_5:
	cmp ecx, 0
	jle pwe_5
	imul eax, ebx
	dec ecx
	jmp pw_5
pwe_5:
	push eax
	call rt_logLineInt
	push offset _lit86
	call rt_logStr
	push v_a
	push v_b
	pop ebx
	pop eax
	and eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit87
	call rt_logStr
	push v_a
	push v_b
	pop ebx
	pop eax
	or eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit88
	call rt_logStr
	push v_a
	push v_b
	pop ebx
	pop eax
	xor eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit89
	call rt_logStr
	push v_a
	pop eax
	not eax
	push eax
	call rt_logLineInt
	push offset _lit90
	call rt_logStr
	push v_a
	push v_b
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	neg eax
	push eax
	push 2
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit92
	call rt_logStr
	push 2
	push 3
	push 4
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	pop ebx
	pop eax
	add eax, ebx
	push eax
	push 10
	push 4
	pop ebx
	pop eax
	sub eax, ebx
	push eax
	push 2
	pop ebx
	pop eax
	test ebx, ebx
	jnz dz_ok_6
	call divzero_err
dz_ok_6:
	cdq
	idiv ebx
	push eax
	pop ebx
	pop eax
	sub eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit100
	pop eax
	mov v_first, eax
	push v_first
	push offset _lit102
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	push offset _lit103
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	pop eax
	mov v_full, eax
	push v_full
	call rt_logLineStr
	push offset _lit104
	call f_hello
	push eax
	call rt_logLineStr
	push offset _lit106
	pop eax
	mov v_st.m_name, eax
	push 20
	pop eax
	mov v_st.m_age, eax
	push 9
	call f_square
	push eax
	pop eax
	mov v_st.m_score, eax
	push 95
	call f_mark
	push eax
	pop eax
	mov v_st.m_grade, eax
	push offset _lit110
	call rt_logStr
	push v_st.m_name
	call rt_logLineStr
	push offset _lit111
	call rt_logStr
	push v_st.m_age
	push 1
	pop ebx
	pop eax
	add eax, ebx
	push eax
	call rt_logLineInt
	push offset _lit113
	call rt_logStr
	push v_st.m_score
	call rt_logLineUns
	push offset _lit114
	call rt_logStr
	push v_st.m_grade
	call rt_logLineCh
	push offset _lit115
	call rt_logStr
	push 3
	push 4
	call f_sum
	push eax
	call rt_logLineInt
	push offset _lit118
	call rt_logStr
	push 6
	call f_fact
	push eax
	call rt_logLineInt
	push offset _lit120
	call rt_logStr
	push 3
	call f_fact
	push eax
	push 1
	push 2
	call f_sum
	push eax
	call f_sum
	push eax
	call rt_logLineInt
	push v_a
	push v_b
	pop ebx
	pop eax
	cmp eax, ebx
	setg al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz else_7
	push offset _lit124
	call rt_logLineStr
else_7:
	push v_a
	push v_b
	pop ebx
	pop eax
	cmp eax, ebx
	setl al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz else_8
	push offset _lit125
	call rt_logLineStr
	jmp endif_8
else_8:
	push offset _lit126
	call rt_logLineStr
endif_8:
	push v_a
	push 17
	pop ebx
	pop eax
	cmp eax, ebx
	sete al
	movzx eax, al
	push eax
	push v_b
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
	jz else_9
	push offset _lit129
	call rt_logLineStr
else_9:
	push v_a
	push 0
	pop ebx
	pop eax
	cmp eax, ebx
	setle al
	movzx eax, al
	push eax
	push v_b
	push 5
	pop ebx
	pop eax
	cmp eax, ebx
	setge al
	movzx eax, al
	push eax
	pop ebx
	pop eax
	test eax, eax
	setnz al
	test ebx, ebx
	setnz bl
	or al, bl
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz else_10
	push offset _lit132
	call rt_logLineStr
else_10:
	push v_a
	pop eax
	test eax, eax
	setz al
	movzx eax, al
	push eax
	push v_b
	pop ebx
	pop eax
	cmp eax, ebx
	sete al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz else_11
	push offset _lit133
	call rt_logLineStr
else_11:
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
	jz else_12
	push offset _lit136
	call rt_logLineStr
else_12:
	push 0
	pop eax
	mov v_i, eax
	push 0
	pop eax
	mov v_total, eax
	push 1
	pop eax
	mov v_i, eax
cycle_13:
	push v_i
	push 10
	pop ebx
	pop eax
	cmp eax, ebx
	setle al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz endcycle_13
	push v_total
	push v_i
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
	jmp cycle_13
endcycle_13:
	push offset _lit144
	call rt_logStr
	push v_total
	call rt_logLineInt
	push 0
	pop eax
	mov v_k, eax
while_14:
	push v_k
	push 5
	pop ebx
	pop eax
	cmp eax, ebx
	setl al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz endwhile_14
	push v_k
	push 1
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_k, eax
	push v_gcounter
	push v_k
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_gcounter, eax
	jmp while_14
endwhile_14:
	push offset _lit149
	call rt_logStr
	push v_gcounter
	call rt_logLineInt
	push 0
	pop eax
	mov v_cnt, eax
	push 4
	pop eax
	cmp eax, 0
	jg rep_ok_15
	call repcnt_err
rep_ok_15:
	mov repcnt_15, eax
rep_15:
	cmp repcnt_15, 0
	jle endrep_15
	push v_cnt
	push 2
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_cnt, eax
	dec repcnt_15
	jmp rep_15
endrep_15:
	push offset _lit154
	call rt_logStr
	push v_cnt
	call rt_logLineUns
	push 1
	push 2
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	cmp eax, 0
	jg rep_ok_16
	call repcnt_err
rep_ok_16:
	mov repcnt_16, eax
rep_16:
	cmp repcnt_16, 0
	jle endrep_16
	push v_gmark
	call rt_logCh
	dec repcnt_16
	jmp rep_16
endrep_16:
	push offset _lit157
	call rt_logLineStr
	push offset _lit158
	call rt_logStr
	push v_a
	push v_b
	call rt_maxInt
	push eax
	call rt_logLineInt
	push offset _lit159
	call rt_logStr
	push v_a
	push v_b
	call rt_minInt
	push eax
	call rt_logLineInt
	push 10
	pop eax
	mov v_x, eax
	push v_glimit
	pop eax
	mov v_y, eax
	push offset v_x
	push offset v_y
	call rt_swap
	push offset _lit163
	call rt_logStr
	push v_x
	call rt_logUns
	push offset _lit164
	call rt_logStr
	push v_y
	call rt_logLineUns
	push offset _lit165
	call rt_logStr
	call rt_date
	push eax
	call rt_logLineStr
	push offset _lit166
	call rt_logStr
	call rt_time
	push eax
	call rt_logLineStr
	push 0
	pop eax
	mov v_userNum, eax
	push offset _lit169
	call rt_logStr
	lea eax, v_userNum
	push eax
	call rt_tellInt
	push offset _lit170
	call rt_logStr
	push v_userNum
	push 2
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	call rt_logLineInt
	push 2000000000
	pop eax
	mov v_maxValue, eax
	push 2147483647
	pop eax
	mov v_maxValue2, eax
	push 1
	push v_maxValue2
	pop ebx
	pop eax
	add eax, ebx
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
