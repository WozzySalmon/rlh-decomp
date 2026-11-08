/* entry 0x100008: matching trial (NOT-C, 2026-11-08). The program entry point is crt0 assembly: it clears .bss with
 * 128-bit sq stores, issues the kernel syscalls 60 (SetupThread) and 61 (SetupHeap) with arguments in a0-a3/t0/v1,
 * then calls kernel_init_libs, FlushCache, executes ei and tail-jumps to libc_exit_to_kernel(game_init(...)).
 * GCC emits none of sq, syscall or ei, and sets gp/sp itself; not expressible as C. */
