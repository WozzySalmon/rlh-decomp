/* rand_bell 0x1cf778: the next of the 4096 bell-shaped numbers in -1..1, starting at a random index the first time and wrapping around. */
#include "rand.h"
#include "system.h"

float rand_bell(void)
{
    int index = rand_bell_index;
    int next;

    if (index < 0) {
        index = rand() & 0xfff;
        rand_bell_index = index;
    }
    next = index + 1;
    rand_bell_index = next - ((next > -1 ? next : index + 0x1000) >> 12 << 12);
    return rand_bell_table[index];
}
