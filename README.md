# 实验 2A：栈溢出与 ROP 利用

本目录是中国科学院大学《软件与系统安全》实验 2A 的可复现实验源码。

## 内容

- `ret2text`：覆盖返回地址跳转到程序已有的 `win` 函数。
- `ret2shellcode`：在可执行栈上注入并执行 shellcode。
- `ret2syscall`：利用现有 gadget 设置寄存器，执行 `execve` 系统调用。
- `ret2libc1`：直接调用程序中的 `system@plt`。
- `ret2libc2`：先向 `.bss` 写入 `/bin/sh`，再调用 `system`。
- `ret2libc3`：泄露 libc 地址后计算 `system` 与 `/bin/sh` 地址。
- `ret2csu`：课堂拓展思路的可控最小样例，使用显式 csu gadget 完成一次任意函数调用和 libc 泄露。
- `extension/ctfwiki-ret2csu/level5`：CTF Wiki 中级 ROP 页面对应的 HITCON level5 官方题目二进制；`exploits/ret2csu_ctfwiki.py` 使用该原题完成三阶段 ret2csu 与 execve。

## 复现

```sh
docker build --platform linux/amd64 -t ucas-ex2a .
docker run --rm -it --platform linux/amd64 -v "$PWD:/work" ucas-ex2a
make clean all
PWNLIB_NOTERM=1 ./scripts/checksec_all.sh
PWNLIB_NOTERM=1 python3 exploits/run_all.py
```

`run_all.py` 会依次运行 6 个课堂案例、课堂 ret2csu 对照样例和 CTF Wiki 官方
level5 拓展题。官方题目二进制来自
`ctf-wiki/ctf-challenges/pwn/linux/user-mode/stackoverflow/ret2__libc_csu_init/hitcon-level5`；
仓库同时保留题目源代码、原始利用脚本和原始 `libc.so.6` 作为出处记录。为保证在
Debian bookworm 容器中可复现，官方二进制使用容器实际加载的 libc，脚本根据运行时
泄露的 `write` 地址计算 `execve` 地址，不依赖历史 libc 的固定基址。

实验程序均为教学用最小样例，只在本地容器中运行。编译选项故意呈现不同的 NX、PIE、Canary 与 RELRO 组合，便于对照分析。

