%include "io64.inc"
section .rodata

    delta:
     DD 0x9E3779B9
    key:
     DD 0xABCD
     DD 0xDCBA
     DD 0x1234
     DD 0x4321
    values:
    DD 1234567890
    DD 987654321
    

section .text
global CMAIN
;void xtea_encrypt_block(uint32_t v[2], const uint32_t key[4])
;Input pointer auf --value-- rdi, pointer auf --key-- rsi
;var: werte von v1 (rax), v2 (rcx), s (rdx)(delte als lokale variable)
;output: nix (void)
CMAIN:
    mov rbp, rsp; for correct debugging
;------------------Testenvironment
    ;mov eax, 806316111
    ;mov r10d, 1845438556
    ;mov r8d, eax
    ;mov r9d, eax
    mov rdi, values
    mov rsi, key
;----------------------------------------------

XTEA_DECRYPT_BLOCK:
;!!!!!!!!!Sicherungsroutine ebp esp nicht vergessen!!!!!!!!!!
push rbx    ;save ebx bc we need it as counter noch hinzufügen!!!!!
;nicht mehr notwendig;mov eax, [rdi]  ;store --v1-- in eax
;nicht mehr notwendig;mov ecx, [rdi+4]    ;store --v2-- in ecx
mov eax, [rdi]
mov r10d, [rdi+4]
mov r8d, eax
mov r9d, eax
mov edx, 0x9E3779B9  ;store --s-- in edx and initialize it with 0
shl edx, 6  ;s=delta*64
mov ebx, 0  ;ebx as --counter-- for then loop

loop:
cmp ebx, 64 ;iterate 64 times
jge endLoop


mov eax, r9d
mov r8d, r9d

shl eax, 4 ;(v1 << 4)
sar r8d, 5 ;(v1 >> 5)

xor eax, r8d ;((v1 << 4)xor(v1 >> 5))
add eax, r9d ;((v1 << 4)xor(v1 >> 5))+ v1

mov ecx, edx ; store s to work with it
sar ecx, 11 ;(s >> 11)
and ecx, 0x00000003 ;(=modulo 3) s and 3
add edx, [rsi+rcx*4]  ;(s+k[(s and 3)])
xor eax, edx    ;(((v1 << 4)xor(v1 >> 5))+ v1) xor (s+k[(s and 3)])
sub r10d, eax  ;neuer v2-Wert in r10d
sub edx, [rsi+4*rcx]  ; wiederherstellen von s


sub edx, 0x9E3779B9   ;s=s-delta



mov ecx, r10d ;store v2 to work with it
mov r11d, ecx ;store v2 to work with it

shl ecx, 4   ;(v2 << 4)
sar r11d, 5   ;(v2 >> 5)
xor r11d, ecx ;((v2 << 4)xor(v2 >> 5))
add r11d, r10d ;((v2 << 4)xor(v2 >> 5))+ v2

mov ecx, edx ; store s to work with it
and ecx, 0x00000003 ;(=modulo 3) s and 3
add edx, [rsi + rcx*4]  ;(s+k[(s and 3)])
xor r11d, edx    ;(((v2 << 4)xor(v2 >> 5))+ v2) xor (s+k[(s and 3)])
sub edx, [rsi + rcx*4]  ;wiederherstellen von --s--

sub r9d, r11d  ;überschreiben des v1 mit verschlüsseltem wert im speicher
;mov eax, [rdi]   ;überschreiben des lokalen wertes von v1 mit neuem



inc ebx ;increase counter
jmp loop    ;return to the condition

endLoop:  
pop rbx
mov  [rdi], r9d
mov [rdi + 4], r10d
ret