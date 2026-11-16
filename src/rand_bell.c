/* rand_bell 0x1cf778: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the file declares
 * rand_bell_index OWN(0x41060c) so its read is one gp-relative load, the table value is loaded into a local before
 * the index advances, and the next index is a local that turns the select into slt/movn).
 * The next of the 4096 bell-shaped numbers in -1..1, starting at a random index the first time (the index is
 * negative until then) and wrapping around at 4096 (verified: the words). */
#include "rand.h"
#include "system.h"

/* rand.h names it; the original reaches it gp-relative, so it is this file's own for the match build */
OWN(0x41060c, int rand_bell_index);

float rand_bell(void)
{
    int index = rand_bell_index;
    int next;
    int wrap;
    float value;

    if (index < 0) {
        index = rand() & 0xfff;
        rand_bell_index = index;
    }
    value = rand_bell_table[index];
    next = index + 1;
    wrap = next > -1 ? next : index + 0x1000;
    index = next - ((wrap >> 12) << 12);
    rand_bell_index = index;
    return value;
}
