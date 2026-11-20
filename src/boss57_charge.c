/* boss57_charge 0x107de0: UNCHECKED (match_check.py: NO MATCH, 6 words differ, ours 148 words, original 148;
 * 2026-11-20: the VU0 blocks are u_long128 locals filled through a float pointer, as in npc_distance_at_least, and
 * the VU0 asm leaves $2 off its clobbers (was 96 words off)).
 * The forced match's notes: the VU0 distance is a file-
 * local inline over one pinned float[8] (as scriptent_update_common), the two points are copied once more into
 * locals before it, the player's height is set before the message call, mode = 0 is set after the idle call, and
 * the walk/run test is written as !(range * 1.2f < distance).
 * Boss 0x57 closes on the player. Asks the player
 * its state (message 0x39); the distance on the ground plane is compared
 * with 3x the boss's scale (verified). Within it and with the state under
 * 1.0 the boss stops (idle) when its clip is 41 or 42 and the player is
 * inside 0.9 of it; the move mode is 0 (turn) there, 2 (run) when the
 * state is 2.0, when clip 42 is on and the player is beyond the range, or
 * when the player is beyond 1.2x it, else 1 (walk). Then it closes in and returns that call's result. */
#include "creature.h"
#include "gameplay.h"
#include "creature_update.h"

/* The VU0 distance as this file inlines it (as npc_distance_at_least): the two points in two 16-byte blocks,
 * u_long128 locals (maths.h) filled through a float pointer to the first, the second point at pa[4]. GCC can't
 * fold that pointer onto sp, so the stores go through it and the caller's copies are read back from their stack
 * slots, as in the original. */
static __inline__ float boss57_distance(RwV3d *a, RwV3d *b)
{
    u_long128 va, vb;
    float *pa;
    float r;

    pa = (float *)&va;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"((float *)&vb) : "memory");
    return r;
}

int boss57_charge(Creature *creature)
{
    Actor *player = controlled_actor;
    RwV3d boss_pos, player_pos, *p;
    RwV3d a, b;
    float state;
    float range;
    float distance;
    int mode;

    p = creature->attach ? actor_target_position(creature->attach) : &creature->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    p = player->attach ? actor_target_position(player->attach) : &player->pos;
    player_pos.x = p->x;
    player_pos.y = p->y;
    player_pos.z = p->z;
    player_pos.y = boss_pos.y;      /* the plane test: the player's height is the boss's */
    range = creature->model_scale * 3.0f;
    state = 0.0f;
    actor_send_message(player, (Actor *)creature, MSG_MOVE_SPEED, (int)&state, 0);
    /* inferred: the original copies both points once more before the distance (its copies sit at sp+32 and sp+48) */
    a.x = boss_pos.x; a.y = boss_pos.y; a.z = boss_pos.z;
    b.x = player_pos.x; b.y = player_pos.y; b.z = player_pos.z;
    distance = boss57_distance(&a, &b);
    if (distance <= range && state < 1.0f) {
        if (creature->anim->clip - 41U < 2U && distance <= range * 0.9f)
            actor_start_idle((Actor *)creature);
        mode = 0;
    } else if (state == 2.0f) {
        mode = 2;
    } else if (creature->anim->clip == 42 && range < distance) {
        mode = 2;
    } else if (!(range * 1.2f < distance)) {
        mode = 1;
    } else {
        mode = 2;
    }
    return actor_close_in_on_target((Actor *)creature, player, range, 0.0f, mode);
}
