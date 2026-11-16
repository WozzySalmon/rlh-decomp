/* npc_idle_clip 0x134108: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the data block is
 * read by byte offset off actor+0x168, $2 pins the shared 'otherwise 1' result to v0, and a named 0x38 gives the
 * tail's movn (not movz)).
 * The clip a character idles in: the playing one if it must not be interrupted, else 0x38 when it holds a gun
 * (other than type 0x132) and its arm state is 0, otherwise 1. */
#include "npc.h"
#include "weapon.h"

int npc_idle_clip(Actor *actor)
{
    /* The character's data block read by byte offset: the original builds the
     * block address (actor +0x168) once and loads 0x6c (held_type), 0x74
     * (weapon) and 0xb4 (arm_state) off it, where naming the Npc fields would
     * give absolute offsets off `actor`. */
    char *d = ACTOR_DATA(actor);
    /* $2: the original materialises the "otherwise 1" result once, in v0, and
     * branches to the epilogue on each of the three tests; without the pin the
     * two early returns share a block of their own. */
    register int clip asm("$2");
    /* A named 0x38 keeps it out of the if-converted tail's true value (movn
     * with v0 = 0x38 and v1 = 1); the literal alone gives movz the other way. */
    int idle = 0x38;
    int armed;

    if (!npc_clip_interruptible(actor))
        return actor->anim->clip;
    armed = actor_is_weapon(*(Actor **)(d + 0x74));
    clip = 1;
    if (!armed)
        return clip;
    if (*(int *)(d + 0x6c) == 0x132)
        return clip;
    if (*(int *)(d + 0xb4))
        return 1;
    return idle;
}
