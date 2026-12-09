#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

const char binsh[] = "/bin/sh";

__asm__(
    ".text\n"
    ".global pop_rax_ret\n"
    ".type pop_rax_ret, @function\n"
    "pop_rax_ret:\n"
    "    pop %rax\n"
    "    ret\n"
    ".global pop_rdx_rsi_rdi_ret\n"
    ".type pop_rdx_rsi_rdi_ret, @function\n"
    "pop_rdx_rsi_rdi_ret:\n"
    "    pop %rdx\n"
    "    pop %rsi\n"
    "    pop %rdi\n"
    "    ret\n"
    ".global syscall_ret\n"
    ".type syscall_ret, @function\n"
    "syscall_ret:\n"
    "    syscall\n"
    "    ret\n"
);

__attribute__((noinline)) void vulnerable(void) {
    char buffer[100];
    puts("ret2syscall: ready");
    fflush(stdout);
    read(STDIN_FILENO, buffer, 400);
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    vulnerable();
    return 0;
}

