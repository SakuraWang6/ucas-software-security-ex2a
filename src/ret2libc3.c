#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char stage[32];

__asm__(
    ".text\n"
    ".global pop_rdi_ret\n"
    ".type pop_rdi_ret, @function\n"
    "pop_rdi_ret:\n"
    "    pop %rdi\n"
    "    ret\n"
    ".global pop_rsi_ret\n"
    ".type pop_rsi_ret, @function\n"
    "pop_rsi_ret:\n"
    "    pop %rsi\n"
    "    ret\n"
    ".global pop_rdx_ret\n"
    ".type pop_rdx_ret, @function\n"
    "pop_rdx_ret:\n"
    "    pop %rdx\n"
    "    ret\n"
    ".global ret_gadget\n"
    ".type ret_gadget, @function\n"
    "ret_gadget:\n"
    "    ret\n"
);

__attribute__((noinline)) void keep_write(void) {
    const char *enabled = getenv("UCAS_EX2A_KEEP_WRITE");
    if (enabled != NULL) {
        write(STDOUT_FILENO, stage, 1);
    }
}

__attribute__((noinline)) void vulnerable(void) {
    char buffer[100];
    puts("ret2libc3: ready");
    fflush(stdout);
    read(STDIN_FILENO, buffer, 400);
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    keep_write();
    vulnerable();
    return 0;
}

