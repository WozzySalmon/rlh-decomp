/* The float test on a real PS2: runs the kernel (kernel.c) and writes its
 * results to the memory card, mc0:/RLHFPU/RESULTS.BIN (mc1: if slot 1
 * has no card or no room). Launch it from uLaunchELF; copy the file off
 * with uLaunchELF's file browser to a USB stick. The screen shows each
 * section's checksum, so the results can also be read off the TV. */
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <iopcontrol.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <debug.h>
#include <stdio.h>

typedef unsigned int u32;

int kernel(u32 *out, u32 *in);

static u32 results[160 * 1024] __attribute__((aligned(64)));

static u32 fnv(const u32 *w, u32 n)
{
    u32 h = 2166136261u, i;
    for (i = 0; i < n; i++) {
        h ^= w[i];
        h *= 16777619u;
    }
    return h;
}

static int save(const char *dir, const char *path, int bytes)
{
    int fd, written;

    mkdir(dir, 0777);
    fd = open(path, O_WRONLY | O_CREAT | O_TRUNC);
    if (fd < 0)
        return fd;
    written = write(fd, results, bytes);
    close(fd);
    return written == bytes ? 0 : -1;
}

int main(void)
{
    int words, bytes, r;
    u32 *p, k, count;

    SifInitRpc(0);
    while (!SifIopReset("", 0))
        ;
    while (!SifIopSync())
        ;
    SifInitRpc(0);
    SifLoadModule("rom0:SIO2MAN", 0, NULL);
    SifLoadModule("rom0:MCMAN", 0, NULL);
    SifLoadModule("rom0:MCSERV", 0, NULL);

    init_scr();
    scr_printf("RLH float test: running...\n");
    words = kernel(results, 0);
    bytes = words * 4;
    FlushCache(0);

    count = results[2];
    scr_printf("version %u, %u sections, %d bytes, all %08x\n", results[1], count, bytes, fnv(results, words));
    p = results + 3;
    for (k = 0; k < count; k++) {
        u32 tag = p[0], n = p[1] * p[2];
        scr_printf("  %c%c%c%c %08x%s", tag & 0xFF, tag >> 8 & 0xFF, tag >> 16 & 0xFF, tag >> 24, fnv(p + 4, n),
                   k % 3 == 2 ? "\n" : "");
        p += 4 + n;
    }
    scr_printf("\n");

    r = save("mc0:/RLHFPU", "mc0:/RLHFPU/RESULTS.BIN", bytes);
    if (r == 0)
        scr_printf("Saved to mc0:/RLHFPU/RESULTS.BIN\n");
    else {
        scr_printf("mc0 failed (%d), trying mc1\n", r);
        r = save("mc1:/RLHFPU", "mc1:/RLHFPU/RESULTS.BIN", bytes);
        scr_printf(r == 0 ? "Saved to mc1:/RLHFPU/RESULTS.BIN\n" : "mc1 failed too (%d)\n", r);
    }
    scr_printf("Done. Reset the console to leave.\n");
    for (;;)
        ;
    return 0;
}
