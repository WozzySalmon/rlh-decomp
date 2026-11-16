/* hive_update 0x12fb40: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Hive update (verified: disassembly; roles inferred). Keeps the hive at the position of the declared actor in
 * data +0x44 (looked up once into +0x5c). While trigger +0x3c is set it counts a release timer (+0x54) down and,
 * when it runs out and fewer swarms than +0x2c were released (counted in +0x48, or +0x50 when +0x38 is zero),
 * calls hive_release_swarm and reloads the timer from +0x28. While trigger +0x40 is set and message 0x71 to the
 * controlled actor answers 0, it counts an attack timer (+0x58) down and, when it runs out and fewer attackers
 * than +0x30 were sent (+0x4c), sends one (hive_send_attacker) and reloads the timer from +0x34. The answer is
 * loaded into $2, as the original loads it: without the block's register variable this compiler gives that load
 * $3 (it writes no instruction; see the results). */
#include "gameplay.h"
#include "attach.h"
#include "anim.h"
#include "player.h"

void hive_update(Actor *actor)
{
    char *d = ACTOR_DATA(actor);
    RwV3d pos;
    int reply;
    int count;
    RwV3d *p;

    if (*(int *)(d + 0x44) >= 0 && *(Actor **)(d + 0x5c) == 0)
        *(Actor **)(d + 0x5c) = actor_by_decl_index(*(int *)(d + 0x44));
    if (*(Actor **)(d + 0x5c)) {
        if ((*(Actor **)(d + 0x5c))->attach)
            p = actor_target_position((*(Actor **)(d + 0x5c))->attach);
        else
            p = &(*(Actor **)(d + 0x5c))->pos;
        pos.x = p->x;
        pos.y = p->y;
        pos.z = p->z;
        actor_set_body_position(actor, &pos);
    }
    if (trigger_get(*(int *)(d + 0x3c))) {
        *(float *)(d + 0x54) -= FRAME_TIME;
        if (*(int *)(d + 0x38))
            count = *(int *)(d + 0x48);
        else
            count = *(int *)(d + 0x50);
        if (*(float *)(d + 0x54) <= 0.0f && count < *(int *)(d + 0x2c)) {
            hive_release_swarm(actor, *(float *)(d + 0x18), *(float *)(d + 0x14), *(int *)(d + 0x1c), *(int *)(d + 0x20), *(int *)(d + 0x24));
            (*(int *)(d + 0x48))++;
            *(float *)(d + 0x54) = *(float *)(d + 0x28);
            (*(int *)(d + 0x50))++;
        }
    }
    if (trigger_get(*(int *)(d + 0x40))) {
        actor_send_message(controlled_actor, actor, MSG_IS_DOWN, (int)&reply, 0);
        {
            register int replied asm("$2");

            replied = reply;
            if (replied == 0) {
                *(float *)(d + 0x58) -= FRAME_TIME;
                if (*(float *)(d + 0x58) <= 0.0f && *(int *)(d + 0x4c) < *(int *)(d + 0x30)) {
                    if (hive_send_attacker(actor, controlled_actor)) {
                        (*(int *)(d + 0x4c))++;
                        *(float *)(d + 0x58) = *(float *)(d + 0x34);
                    }
                }
            }
        }
    }
}
