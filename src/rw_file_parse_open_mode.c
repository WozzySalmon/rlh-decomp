/* rw_file_parse_open_mode 0x159988: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Turns an fopen-style mode string into Sony open flags (verified: disassembly): '+' read/write (3), else 'r' read
 * (1), else 'w' or 'a' write (2), anything else 0; then 'w' adds create and truncate (0x600), 'a' create (0x200),
 * 'n' no-wait (0x8000) and 'd' 0x20000000 (flag names inferred from the Sony values). */
#include "movie.h"
#include "system.h"

int rw_file_parse_open_mode(const char *mode)
{
    char *has_r;
    char *has_w;
    char *has_a;
    char *has_plus;
    char *has_n;
    char *has_d;
    int flags;

    has_r = strrchr(mode, 'r');
    has_w = strrchr(mode, 'w');
    has_a = strrchr(mode, 'a');
    has_plus = strrchr(mode, '+');
    has_n = strrchr(mode, 'n');
    has_d = strrchr(mode, 'd');
    if (has_plus)
        flags = 3;
    else if (has_r)
        flags = 1;
    else if (has_w)
        flags = 2;
    else if (has_a)
        flags = 2;
    else
        return 0;
    if (has_w)
        flags |= 0x600;
    if (has_a)
        flags |= 0x200;
    if (has_n)
        flags |= 0x8000;
    if (has_d)
        flags |= 0x20000000;
    return flags;
}
