.586
.model flat, stdcall
option casemap:none

includelib kernel32.lib
includelib runtime.lib

ExitProcess PROTO, dwExitCode:DWORD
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

.stack 4096

.const
	_empty byte 0
	_lit15 byte "asd", 0
	_lit19 byte "a", 0
	_lit23 byte "a", 0
	_lit24 byte "b", 0
	_lit25 byte "Date:     ", 0
	_lit26 byte "Time:              ", 0
	_lit32 byte "sa", 0
	_lit37 byte "max(10, 25) = ", 0
	_lit38 byte "after swap: a = ", 0
	_lit39 byte ", b = ", 0
	_lit47 byte "Sum of squares 1..10: ", 0
	_lit58 byte "fd", 0
	_lit59 byte "asd", 0
	_lit60 byte 0
	_lit61 byte 0
	_lit69 byte 0
	_lit71 byte 0

.data
	v_funci dword 0
	v_funcnow dword offset _empty
	v_xyx dword offset _empty
	v_fia dword offset _empty
	v_today dword offset _empty
	v_now dword offset _empty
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
	v_basic dword offset _empty
	v_bitOperation dword 0
	v_mask dword 0
	v_namea dword offset _empty
	v_greeting dword offset _empty
	repcnt_1 dword 0

.code
	; ======== func ========
	f_func PROC USES ebx
	push 100
	pop eax
	mov v_funci, eax
	call rt_time
	push eax
	pop eax
	mov v_funcnow, eax
	push 10
	push 1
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
	push offset _lit19
	pop eax
	ret
	xor eax, eax
	ret
	f_fi ENDP
	; ======== main ========
	main PROC
	push offset _lit15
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
	push offset _lit23
	call f_fi
	push eax
	push offset _lit24
	call f_fi
	push eax
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_concat
	push eax
	pop eax
	mov v_name, eax
	push v_name
	call rt_tell
	push eax
	pop eax
	push offset _lit25
	call rt_logStr
	push eax
	pop eax
	push v_today
	call rt_logLineStr
	push eax
	pop eax
	push offset _lit26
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
	push offset _lit32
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
	push offset _lit37
	call rt_logStr
	push eax
	pop eax
	push v_x
	push v_y
	call rt_maxUns
	push eax
	call rt_logLineInt
	push eax
	pop eax
	push offset v_x
	push offset v_y
	call rt_swap
	push offset _lit38
	call rt_logStr
	push eax
	pop eax
	push v_ga
	call rt_logUns
	push eax
	pop eax
	push offset _lit39
	call rt_logStr
	push eax
	pop eax
	push v_gb
	call rt_logLineUns
	push eax
	pop eax
	push 0
	pop eax
	mov v_total, eax
	push 1
	pop eax
	mov v_i, eax
	push 0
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
	push offset _lit47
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
	neg eax
	push eax
	pop eax
	mov v_j, eax
cycle_3:
	push v_j
	push 9
	pop ebx
	pop eax
	cmp eax, ebx
	setg al
	movzx eax, al
	push eax
	push v_x
	push 4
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
	jz endcycle_3
	push 20
	push 30
	pop eax
	neg eax
	push eax
	pop ebx
	pop eax
	add eax, ebx
	push eax
	push v_minusSum
	pop eax
	neg eax
	push eax
	pop ebx
	pop eax
	imul eax, ebx
	push eax
	push v_j
	pop eax
	neg eax
	push eax
	pop eax
	neg eax
	push eax
	pop ebx
	pop eax
	add eax, ebx
	push eax
	pop eax
	mov v_minusSum, eax
	push v_j
	push 1
	pop ebx
	pop eax
	sub eax, ebx
	push eax
	pop eax
	mov v_j, eax
	jmp cycle_3
endcycle_3:
	push offset _lit58
	call rt_logLineInt
	push eax
	pop eax
	mov v_basic, eax
	push v_basic
	push offset _lit59
	pop ebx
	pop eax
	push ebx
	push eax
	call rt_strcmp
	cmp eax, 0
	sete al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz else_4
	push offset _lit60
	call rt_logLineStr
	push eax
	pop eax
	jmp endif_4
else_4:
	push offset _lit61
	call rt_logLineStr
	push eax
	pop eax
endif_4:
while_5:
	push v_j
	push 10
	pop ebx
	pop eax
	cmp eax, ebx
	setne al
	movzx eax, al
	push eax
	pop eax
	test eax, eax
	jz endwhile_5
	push v_j
	call rt_logInt
	push eax
	pop eax
	jmp while_5
endwhile_5:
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
	push offset _lit69
	pop eax
	mov v_namea, eax
	push offset _lit71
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
	push eax
	call ExitProcess
	push 0
	call ExitProcess
	main ENDP

end main
