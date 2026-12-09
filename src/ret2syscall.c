#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

const char binsh[] = "/bin/sh";

__asm__(
    ".text\n"
    ".global pop_eax_ret\n"
    ".type pop_eax_ret, @function\n"
    "pop_eax_ret:\n"
    "    pop %eax\n"
    "    ret\n"
    ".global pop_edx_ecx_ebx_ret\n"
    ".type pop_edx_ecx_ebx_ret, @function\n"
    "pop_edx_ecx_ebx_ret:\n"
    "    pop %edx\n"
    "    pop %ecx\n"
    "    pop %ebx\n"
    "    ret\n"
    ".global int_0x80_ret\n"
    ".type int_0x80_ret, @function\n"
    "int_0x80_ret:\n"
    "    int $0x80\n"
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

