/* sndcmd_set_master 0x15c1b0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the arguments are
 * read as shorts, which is the sign extension the original does).
 * Command 61 (set master volume), two arguments. */
#include "sound.h"

void sndcmd_set_master(int a, int b)
{
    /* the original's parameters are 16-bit: it sign-extends both once, at the top */
    short sa = a;
    short sb = b;

    sndcmd_begin(61);
    sndcmd_arg(sa);
    sndcmd_arg(sb);
    sndcmd_send();
}
