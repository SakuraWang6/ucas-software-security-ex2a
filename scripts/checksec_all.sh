#!/usr/bin/env bash
set -euo pipefail

for binary in ret2text ret2shellcode ret2syscall ret2libc1 ret2libc2 ret2libc3 ret2csu; do
    echo "===== ${binary} ====="
    pwn checksec --file "./${binary}"
done

echo "===== ctfwiki-ret2csu/level5 ====="
pwn checksec --file "./extension/ctfwiki-ret2csu/level5"

