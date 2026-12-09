#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

__asm__(
    ".text\n"
    ".global csu_pop\n"
    ".type csu_pop, @function\n"
    "csu_pop:\n"
    "    pop %rbx\n"
    "    pop %rbp\n"
    "    pop %r12\n"
    "    pop %r13\n"
    "    pop %r14\n"
    "    pop %r15\n"
    "    ret\n"
    ".global csu_call\n"
    ".type csu_call, @function\n"
    "csu_call:\n"
    "    mov %r15, %rdx\n"
    "    mov %r14, %rsi\n"
    "    mov %r13d, %edi\n"
    "    call *(%r12,%rbx,8)\n"
    "    add $1, %rbx\n"
    "    cmp %rbp, %rbx\n"
    "    jne csu_call\n"
    "    add $8, %rsp\n"
    "    pop %rbx\n"
    "    pop %rbp\n"
    "    pop %r12\n"
    "    pop %r13\n"
    "    pop %r14\n"
    "    pop %r15\n"
    "    ret\n"
    ".global pop_rdi_ret\n"
    ".type pop_rdi_ret, @function\n"
    "pop_rdi_ret:\n"
    "    pop %rdi\n"
    "    ret\n"
    ".global ret_gadget\n"
    ".type ret_gadget, @function\n"
    "ret_gadget:\n"
    "    ret\n"
);

__attribute__((noinline)) void vulnerable(void) {
    char buffer[64];
    puts("ret2csu: ready");
    fflush(stdout);
    read(STDIN_FILENO, buffer, 400);
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    write(STDOUT_FILENO, "ret2csu: ready\n", 15);
    vulnerable();
    return 0;
}

