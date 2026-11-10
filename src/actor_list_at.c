/* actor_list_at 0x195660: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * The actor at an index of a list whose first word
 * points at the record holding the array (+0x18). */
#include "save.h"

Actor *actor_list_at(void *list, int index)
{
    return (*(Actor ***)((char *)(*(void **)list) + 0x18))[index];
}
