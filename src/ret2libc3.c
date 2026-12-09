#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

char stage[32];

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

