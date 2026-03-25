section .text
    global ft_strcmp

ft_strcmp:
    xor rax, rax
    xor r8, r8

loop:
    mov al, byte [rdi]
    mov r8b, byte [rsi]
    cmp al, r8b
    jne return
    cmp r8b, 0
    je  return
    inc rdi
    inc rsi
    jmp loop


return:
    sub rax, r8
    ret
