/* section_slot_init 0x1e8ca0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Fills section slot `section`: flags SECTION_UNNEEDED, loaded 0, the radius and build_bytes words 0, the +0x9c word set
 * to `pool`, and the name copied in (emptied when name is 0) (verified: disassembly). */
#include "world.h"
#include "system.h"

void section_slot_init(char *name, int section, void *pool)
{
    WorldSection *s = &world_sections[section];

    s->flags = SECTION_UNNEEDED;
    s->pool = pool;
    s->loaded = 0;
    s->radius = 0;
    s->build_bytes = 0;
    if (name)
        strcpy(s->name, name);
    else
        s->name[0] = 0;
}
