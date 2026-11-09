/* examine_init 0x101e68: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Init of the examine entity: clears `played` (data +0x58, actor +0x1c0; verified: disassembly), then the common
 * script entity init (a tail call; verified). */
#include "container.h"

void examine_init(Actor *actor)
{
    ExamineData *d = EXAMINE_DATA(actor);

    d->played = 0;
    scriptent_init_common(actor);
}
