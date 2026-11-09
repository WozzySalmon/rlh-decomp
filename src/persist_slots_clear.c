/* persist_slots_clear 0x18b008: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Resets the 81 sixteen-byte kind lists (kind_lists, 0x33d9e0): count, first and last actor to 0 and the
 * fourth word to 49 (verified from the disassembly; the word's role is open). */
#include "actor_create.h"

void persist_slots_clear(void)
{
    int i;
    KindList *list;

    list = kind_lists;
    i = 0;
    do {
        list->count = 0;
        list->first = 0;
        list->last = 0;
        *(int *)list->unknown_0c = 49;
        list++;
    } while (++i < 81);
}
