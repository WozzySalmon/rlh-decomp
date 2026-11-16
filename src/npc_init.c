/* npc_init 0x131b18: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the data-block base kept in
 * a register, the dispatch written as the original's compare tree with its four bodies after it, and types 17 and
 * 20 tested through a long copy of the kind, which GCC keeps in a1).
 * A character starts up: its model, then by its type the
 * hooks (types 12 and 20 take player_build_input as pre-update and
 * npc_update; 13 and 17 their own first-update functions and
 * npc_delete_with_weapon) and flags, then the type's stats, NPC_STATE_IDLE
 * and clip 1. The character's data block (+0x168: model +0x00, kind +0x0c,
 * +0x60, voice +0xc0; the original works from that base).
 * The dispatch's 8 gotos stay: the original has its four bodies after the
 * tests, which plain C cannot place there (a switch gets the same tree and
 * bodies but tests every type in one register: 4 words differ). */
#include "npc.h"

void npc_init(Actor *actor)
{
    Npc *npc = (Npc *)actor;
    char *d = ACTOR_DATA(actor);   /* +0x00 npc->model, +0x0c npc->kind, +0x60 npc->field_1c8, +0xc0 npc->voice */
    int kind;
    /* a 64-bit copy of the kind (an int copy is folded into kind's register); the original keeps it in a1 */
    long high;
    char *record = npc_type_stats(*(int *)(d + 0x0c));

    actor_change_model(actor, *(int *)d);
    kind = *(int *)(d + 0x0c);
    high = kind;
    if ((unsigned int)(kind - 12) >= 2)
        actor->flags |= 0x10000000;
    if (kind == 13)
        goto set_alt;
    if (kind < 14) {
        if (kind == 12)
            goto set_update;
    } else if (high == 17) {
        goto set_arm;
    } else if (high == 20) {
        goto set_update;
    }
    goto set_default;
set_arm:   /* 17 */
    actor->update = npc_arm_on_first_update;
    actor->destroy = npc_delete_with_weapon;
    actor->flags2 |= 0x40;
    goto done;
set_update:   /* 12 and 20 */
    actor->pre_update = player_build_input;
    actor->update = npc_update;
    goto done;
set_alt:   /* 13 */
    actor->pre_update = player_build_input;
    actor->update = npc_arm_on_first_update_alt;
    actor->destroy = npc_delete_with_weapon;
    goto done;
set_default:
    actor->update = npc_update;
    actor->flags2 |= 0x40;
done:
    if (record != 0)
        npc_init_stats(actor, record, d);
    npc->state = NPC_STATE_IDLE;
    *(float *)(d + 0x60) = 1.0f;
    actor_start_clip(actor, 1, 0x11);
    if (actor->type == 12)
        *(int *)(d + 0xc0) = -1;
}
