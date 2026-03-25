# Variables

#### Arguments :
rdi rsi rdx rcx r8 r9

#### Return value :
rax

#### Thrash :
ARGS RETURN r10 r11

#### Save :
rbx rbp r12 r13 r14 r15 rsp

# Instructions
### Data Movement
mov rax, 42

mov rax, rdi

mov rax, [rdi]

mov [rax], rdi 

### Arithmetic

add  rax, rbx       ; rax += rbx

sub  rax, rbx       ; rax -= rbx

inc  rax            ; rax++

dec  rax            ; rax--

### Comparison
cmp  rax, rbx       ; computes rax - rbx, discards result, keeps flags

test rax, rax       ; computes rax & rax → best way to check if rax == 0

### Jumps
jmp  label          ; unconditional jump

je   label          ; jump if equal       (ZF=1)

jne  label          ; jump if not equal   (ZF=0)

jl   label          ; jump if less        (signed)

jg   label          ; jump if greater     (signed)

jb   label          ; jump if below       (unsigned)

ja   label          ; jump if above       (unsigned)

### Stack
push rax            ; rsp -= 8 ; [rsp] = rax

pop  rax            ; rax = [rsp] ; rsp += 8

### Functions
call my_function    ; push return address, jump to label

ret                 ; pop return address, jump to it