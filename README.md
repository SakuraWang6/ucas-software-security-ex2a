# 实验 2A：栈溢出与 ROP 利用

本目录是中国科学院大学《软件与系统安全》实验 2A 的可复现实验源码。

## 内容

- `ret2text`：覆盖返回地址跳转到程序已有的 `win` 函数。
- `ret2shellcode`：在可执行栈上注入并执行 shellcode。
- `ret2syscall`：利用现有 gadget 设置寄存器，执行 `execve` 系统调用。
- `ret2libc1`：直接调用程序中的 `system@plt`。
- `ret2libc2`：先向 `.bss` 写入 `/bin/sh`，再调用 `system`。
- `ret2libc3`：泄露 libc 地址后计算 `system` 与 `/bin/sh` 地址。
- `ret2csu`：中级拓展题，使用 csu gadget 完成一次任意函数调用和 libc 泄露。

## 复现

```sh
docker build --platform linux/amd64 -t ucas-ex2a .
docker run --rm -it --platform linux/amd64 -v "$PWD:/work" ucas-ex2a
make clean all
PWNLIB_NOTERM=1 ./scripts/checksec_all.sh
PWNLIB_NOTERM=1 python3 exploits/run_all.py
```

实验程序均为教学用最小样例，只在本地容器中运行。编译选项故意呈现不同的 NX、PIE、Canary 与 RELRO 组合，便于对照分析。

