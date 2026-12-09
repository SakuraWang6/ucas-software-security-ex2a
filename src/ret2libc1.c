#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

const char binsh[] = "/bin/sh";

__asm__(
    ".text\n"
    ".global pop_rdi_ret\n"
    ".type pop_rdi_ret, @function\n"
    "pop_rdi_ret:\n"
    "    pop %rdi\n"
    "    ret\n"
);

__attribute__((noinline)) void keep_system(void) {
    const char *command = getenv("UCAS_EX2A_KEEP_SYSTEM");
    if (command != NULL) {
        system(command);
    }
}

__attribute__((noinline)) void vulnerable(void) {
    char buffer[100];
    puts("ret2libc1: ready");
    fflush(stdout);
    read(STDIN_FILENO, buffer, 400);
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    keep_system();
    vulnerable();
    return 0;
}

