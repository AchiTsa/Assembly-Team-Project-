%include "io64.inc"
section .data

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
    mov rbp, rsp; for correct debugging
;------------------Testenvironment
    mov eax, 806316111
    mov ecx, 1845438556
    mov [rdi], eax
    mov [rdi+4], ecx
    mov rsi, key
;----------------------------------------------

XTEA_DECRYPT_BLOCK:
;!!!!!!!!!Sicherungsroutine ebp esp nicht vergessen!!!!!!!!!!
;push ebx    ;save ebx bc we need it as counter noch hinzufügen!!!!!
mov eax, [rdi]  ;store --v1-- in eax
mov ecx, [rdi+4]    ;store --v2-- in ecx
mov edx, [delta]  ;store --s-- in edx and initialize it with 0
shl edx, 8  ;s=delta*64
mov ebx, 0  ;ebx as --counter-- for then loop
xor r8, r8
xor r9, r9

loop:
cmp ebx, 64 ;iterate 64 times
jge endLoop



mov r8d, eax ;store v1 to work with it
mov r9d, eax ;store v1 to work with it

shl r8D, 4   ;(v1 << 4)
sar r9D, 5   ;(v1 >> 5)
xor r8D, r9D ;((v1 << 4)xor(v1 >> 5))
add r8D, eax ;((v1 << 4)xor(v1 >> 5))+ v1
mov r9D, edx ; store s to work with it
sar r9D, 11 ;(s >> 11)
and r9D, 0x00000003 ;(=modulo 3) s and 3
add edx, [rsi+r9*4]  ;(s+k[(s and 3)])
xor r8D, edx    ;(((v1 << 4)xor(v1 >> 5))+ v1) xor (s+k[(s and 3)])
sub edx, [rsi + r9*4]  ;wiederherstellen von --s--
sub [rdi+4], r8D  ;überschreiben des v2 mit verschlüsseltem wert im speicher
mov ecx, [rdi+4]    ;überschreiben des lokalen wertes von v2 mit neuem


sub edx, [delta]    ;s=s-delta



mov r8d, ecx ;store v2 to work with it
mov r9d, ecx ;store v2 to work with it

shl r8D, 4   ;(v2 << 4)
sar r9D, 5   ;(v2 >> 5)
xor r8D, r9D ;((v2 << 4)xor(v2 >> 5))
add r8D, ecx ;((v2 << 4)xor(v2 >> 5))+ v2

mov r9D, edx ; store s to work with it
and r9D, 0x00000003 ;(=modulo 3) s and 3
add edx, [rsi + r9*4]  ;(s+k[(s and 3)])
xor r8D, edx    ;(((v2 << 4)xor(v2 >> 5))+ v2) xor (s+k[(s and 3)])
sub edx, [rsi + r9*4]  ;wiederherstellen von --s--
sub [rdi], r8D  ;überschreiben des v1 mit verschlüsseltem wert im speicher
mov eax, [rdi]   ;überschreiben des lokalen wertes von v1 mit neuem



inc ebx ;increase counter
jmp loop    ;return to the condition

endLoop:  
;pop ebx
mov eax, [rdi]
mov ecx, [rdi+4]
ret