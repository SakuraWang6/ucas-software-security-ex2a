#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

__attribute__((noinline)) void win(void) {
    puts("ret2text: win() reached");
    fflush(stdout);
    _exit(0);
}

__attribute__((noinline)) void vulnerable(void) {
    char buffer[100];
    puts("ret2text: ready");
    fflush(stdout);
    read(STDIN_FILENO, buffer, 400);
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    vulnerable();
    return 0;
}

