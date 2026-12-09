#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

__attribute__((noinline)) void vulnerable(void) {
    char buffer[100];
    printf("ret2shellcode: buf=%p\n", (void *)buffer);
    fflush(stdout);
    read(STDIN_FILENO, buffer, 400);
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    vulnerable();
    puts("ret2shellcode: returned normally");
    return 0;
}

