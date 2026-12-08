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

.const
	_empty byte 0
	_divzero byte "Error: division by zero", 0
	_repneg byte "Error: repeat count must be positive", 0
	_lit13 byte "a", 0

.data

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

	; ======== len ========
	f_len PROC USES ebx, p_len_s:DWORD
	push 1
	pop eax
	ret
	f_len ENDP
	; ======== g ========
	f_g PROC USES ebx, p_g_s:DWORD
	push p_g_s
	call f_len
	push eax
	pop eax
	ret
	f_g ENDP
	; ======== main ========
	main PROC C USES ebx
	push 1251
	call SetConsoleOutputCP
	push 1251
	call SetConsoleCP
	
	push offset _lit13
	call f_g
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
