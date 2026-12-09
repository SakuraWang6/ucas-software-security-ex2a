CC ?= gcc

CFLAGS32 := -m32 -O0 -g -fno-stack-protector -fno-omit-frame-pointer -mpreferred-stack-boundary=2 -no-pie
CFLAGS64 := -O0 -g -fno-stack-protector -fno-omit-frame-pointer -no-pie
LDFLAGS_NX := -Wl,-z,noexecstack
LDFLAGS_X := -Wl,-z,execstack

BINARIES := ret2text ret2shellcode ret2syscall ret2libc1 ret2libc2 ret2libc3 ret2csu

.PHONY: all clean

all: $(BINARIES)

ret2text: src/ret2text.c
	$(CC) $(CFLAGS32) $(LDFLAGS_NX) $< -o $@

ret2shellcode: src/ret2shellcode.c
	$(CC) $(CFLAGS32) $(LDFLAGS_X) $< -o $@

ret2syscall: src/ret2syscall.c
	$(CC) $(CFLAGS32) $(LDFLAGS_NX) $< -o $@

ret2libc1: src/ret2libc1.c
	$(CC) $(CFLAGS32) $(LDFLAGS_NX) $< -o $@

ret2libc2: src/ret2libc2.c
	$(CC) $(CFLAGS32) $(LDFLAGS_NX) $< -o $@

ret2libc3: src/ret2libc3.c
	$(CC) $(CFLAGS32) $(LDFLAGS_NX) $< -o $@

ret2csu: src/ret2csu.c
	$(CC) $(CFLAGS64) $(LDFLAGS_NX) $< -o $@

clean:
	rm -f $(BINARIES)

