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
CMAIN:
    mov rbp, rsp; for correct debugging
    mov eax, 1346797643
    mov ecx, 976431346
    mov [rdi], eax
    mov [rdi+4], ecx
    mov rsi, key

        push    rbp
        mov     rbp, rsp
        mov     [rbp-40], rdi;
        mov     [rbp-48], rsi
        mov     rax, [rbp-40]
        mov     eax,[rax]
        mov     [rbp-4], eax
        mov     rax, [rbp-40]
        mov     eax, [rax+4]
        mov     [rbp-8], eax
        mov     ecx, 0
        mov     [rbp-12] , ecx
        mov     ecx, -1640531527
        mov     [rbp-20], ecx
        mov     ecx, 0
        mov     [rbp-16], ecx
.L3:
        mov     ecx, 63
        cmp     [rbp-16], ecx
        jg      .L2
        mov     eax, [rbp-8]
        sal     eax, 4
        mov     edx, eax
        mov     eax, [rbp-8]
        sar     eax, 5
        xor     edx, eax
        mov     eax, [rbp-8]
        lea     ecx, [rdx+rax]
        mov     eax, [rbp-12]
        cdqe
        and     eax, 3
        lea     rdx, [0+rax*4]
        mov     rax, [rbp-48]
        add     rax, rdx
        mov     edx, [rax]
        mov     eax, [rbp-12]
        add     eax, edx
        xor     eax, ecx
        add     [rbp-4], eax
        mov     eax, [rbp-20]
        add     [rbp-12], eax
        mov     eax, [rbp-4]
        sal     eax, 4
        mov     edx, eax
        mov     eax, [rbp-4]
        sar     eax, 5
        xor     edx, eax
        mov     eax, [rbp-4]
        lea     ecx, [rdx+rax]
        mov     eax,   [rbp-12]
        sar     eax, 11
        cdqe
        and     eax, 3
        lea     rdx, [0+rax*4]
        mov     rax,   [rbp-48]
        add     rax, rdx
        mov     edx,   [rax]
        mov     eax,   [rbp-12]
        add     eax, edx
        xor     eax, ecx
        add       [rbp-8], eax
        mov     ecx, 1
        add       [rbp-16], ecx
        jmp     .L3
.L2:
        mov     rax,   [rbp-40]
        mov     edx,   [rbp-4]
        mov       [rax], edx
        mov     rax,   [rbp-40]
        lea     rdx, [rax+4]
        mov     eax,   [rbp-8]
        mov       [rdx], eax
        nop
        pop     rbp
        ret