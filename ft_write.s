section .text
    global ft_write
	extern __errno_location

ft_write:
    mov rax, 1
    syscall
    cmp rax, 0
    jl fail
    ret

fail:
    neg rax
    push rax
    call __errno_location wrt ..plt
    pop r8
    mov [rax], r8
    mov rax, -1
    ret