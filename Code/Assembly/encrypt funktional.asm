%include "io64.inc"
section .data
;values for s:
;  0, 2147483647, -2, 2147483645, -4, 2147483643, -6, 2147483641,
; -8, 2147483639, -10, 2147483637, -12, 2147483635, -14, 2147483633,
; -16, 2147483631, -18, 2147483629, -20, 2147483627, -22, 2147483625,
; -24, 2147483623, -26, 2147483621, -28, 2147483619, -30, 2147483617,
; -32, 2147483615, -34, 2147483613, -36, 2147483611, -38, 2147483609,
; -40, 2147483607, -42, 2147483605, -44, 2147483603, -46, 2147483601,
; -48, 2147483599, -50, 2147483597, -52, 2147483595, -54, 2147483593,
; -56, 2147483591, -58, 2147483589, -60, 2147483587, -62, 2147483585, -64
;
;
;
    delta:
     DD 0x9E3779B9
    key:
     DD 0xABCD
     DD 0xDCBA
     DD 0x1234
     DD 0x4321
    

section .text
global CMAIN
;void xtea_encrypt_block(uint32_t v[2], const uint32_t key[4])
;Input pointer auf --value-- rdi, pointer auf --key-- rsi
;var: werte von v1 (rax), v2 (rcx), s (rdx)(delte als lokale variable)
;output: nix (void)
CMAIN:
    mov rbp, rsp; for correct debuggingä
    mov eax, 1346797643
    mov ecx, 976431346
    mov [rdi], eax
    mov [rdi+4], ecx
    mov rsi, key

XTEA_ENCRYPT_BLOCK:
;!!!!!!!!!Sicherungsroutine ebp esp nicht vergessen!!!!!!!!!!
;push ebx    ;save ebx bc we need it as counter noch hinzufügen!!!!!
mov eax, [rdi]  ;store --v1-- in eax
mov ecx, [rdi+4]    ;store --v2-- in ecx
mov edx, 0  ;store --s-- in edx and initialize it with 0
mov ebx, 0  ;ebx as --counter-- for then loop
xor r8,r8
xor r9, r9

loop:
cmp ebx, 64 ;iterate 64 times
jge endLoop
;-------------------------
mov r10d, edx
mov edx, [rdi]; v1
mov edx, [rdi+4]; v2
mov edx, r10d
;-------------------------
mov eax, [rdi+4] ;store v2 to work with it
mov ecx, [rdi+4] ;store v2 to work with it

shl eax, 4   ;(v2 << 4)
sar ecx, 5   ;(v2 >> 5)
xor eax, ecx ;((v2 << 4)xor(v2 >> 5))
add eax, [rdi+4] ;((v2 << 4)xor(v2 >> 5))+ v2

mov ecx, edx ; store s to work with it
and ecx, 0x00000003 ;(=modulo 3) s and 3
;-------------------------
mov r10d, edx
mov edx, [rsi + rcx*4]; key
mov edx, r10d
;-------------------------
add edx, [rsi + rcx*4]  ;(s+k[(s and 3)])
xor eax, edx    ;(((v2 << 4)xor(v2 >> 5))+ v2) xor (s+k[(s and 3)])
sub edx, [rsi + rcx*4]  ;wiederherstellen von --s--
;-------------------------
mov r10d, edx
mov edx, [rdi]; v1 alt
mov edx, r10d
;-------------------------
add [rdi], eax  ;überschreiben des v1 mit verschlüsseltem wert im speicher
mov eax, [rdi]   ;überschreiben des lokalen wertes von v1 mit neuem

add edx, [delta]    ;s=s+delta
; add edx, 0x9E3779B9   ;optimized version
;-------------------------
mov r10d, edx
mov edx, [delta]; delta
mov edx, r10d
;-------------------------
mov eax, [rdi] ; v1 to work with it
mov ecx, [rdi] ;store v1 to work with it

shl eax, 4   ;(v1 << 4)
sar ecx, 5   ;(v1 >> 5), eigentlich sar
xor eax, ecx ;((v1 << 4)xor(v1 >> 5))
add eax, [rdi] ;((v1 << 4)xor(v1 >> 5))+ v1
mov ecx, edx ; store s to work with it
sar ecx, 11 ;(s >> 11)
and ecx, 0x00000003 ;(=modulo 3) s and 3
add edx, [rsi+rcx*4]  ;(s+k[(s and 3)])
xor eax, edx    ;(((v1 << 4)xor(v1 >> 5))+ v1) xor (s+k[(s and 3)])
sub edx, [rsi + rcx*4]  ;wiederherstellen von --s--
add [rdi+4], eax  ;überschreiben des v2 mit verschlüsseltem wert im speicher
mov ecx, [rdi+4]    ;überschreiben des lokalen wertes von v2 mit neuem

inc ebx ;increase counter
jmp loop    ;return to the condition

endLoop:  
;pop ebx
mov eax, [rdi]
mov ecx, [rdi+4]
ret