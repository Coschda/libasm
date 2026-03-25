section .text
    global ft_strcpy

ft_strcpy:
    xor rcx, rcx

loop:
    cmp byte [rsi + rcx], 0
    je  return

    mov r8b, byte [rsi + rcx]
    mov byte [rdi + rcx], r8b

    inc rcx
    jmp loop


return:
    mov byte [rdi + rcx], 0

    mov rax, rdi
    ret