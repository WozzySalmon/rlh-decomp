/* machinery_init 0x129ae0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Starts a machinery actor: gives it its model; for machines 0x52 and 0x53 turns it to the heading in degrees
 * at data word 6 and clears words 7 and 8 (verified: disassembly; the heading's unit is inferred). The unused
 * 16-byte local gives the frame the original's size. The goto stays for the match: the two compares to the
 * shared block written as one condition (`||`, `!= ... &&`, or a switch) fold into a range test or two slti,
 * and the words differ (verified). */
#include "machinery.h"

void machinery_init(Actor *actor)
{
    MachineryData *d = MACHINERY_DATA(actor);
    RwV3d unused[1];

    actor_change_model(actor, d->model);
    if (d->type == 0x52)
        goto turn;
    if (d->type == 0x53) {
turn:
        actor_rotate_y(actor, (int)(d->heading * 2048.0f / 360.0f));
        d->cleared_1c = 0;
        d->cleared_20 = 0;
    }
}
