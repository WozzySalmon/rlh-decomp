/* bfg_message 0x1071c0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Message handler of the BFG. 1 fires the gun of the current mode (0 beam, 1 dart, 2 shot, 3 missile); 0x49 answers
 * bfg_ready into *data; 0x4a (when data is not 0) answers whether the BFG is idle: modes 0 and 1 state == 1, mode 2
 * state == 0, mode 3 state == 0 and no missiles in flight; 0x57 in mode 0 sets the overcharge to 1/30 over the +0x18
 * time; 0x8d sets the mode from *data, tells the beam message 1 when in state 2, and sets the state to 1 for modes 0
 * and 1, else 0. Returns 1 for these, 0 for others (verified: disassembly; roles inferred). */
#include "bfg.h"
#include "gameplay.h"

#define BFG_WORD_F(d, off) (*(float *)((char *)(d) + (off)))

int bfg_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    BfgData *d = BFG(actor);
    int *out = (int *)data;

    switch (message) {
    case 1:
        switch (d->mode) {
        case 0:
            bfg_fire_beam(actor);
            break;
        case 1:
            bfg_fire_dart(actor);
            break;
        case 3:
            bfg_fire_missile(actor);
            break;
        case 2:
            bfg_fire_shot(actor);
            break;
        }
        return 1;
    case 0x8d:
        d->mode = *out;
        if (ACTOR_STATE(actor) == 2)
            actor_send_message(d->beam, actor, 1, 0, 0);
        if (d->mode < 0)
            ACTOR_STATE(actor) = 0;
        else if (d->mode < 2)
            ACTOR_STATE(actor) = 1;
        else
            ACTOR_STATE(actor) = 0;
        return 1;
    case 0x49:
        *out = bfg_ready(actor);
        break;
    case 0x4a:
        if (out) {
            switch (d->mode) {
            case 0:
            case 1:
                *out = ACTOR_STATE(actor) == 1;
                break;
            case 3:
                *out = ACTOR_STATE(actor) == 0 && d->missiles_in_flight == 0;
                break;
            case 2:
                *out = ACTOR_STATE(actor) == 0;
                break;
            }
        }
        break;
    case 0x57:
        if (d->mode == 0)
            d->overcharge = FRAME_TIME / BFG_WORD_F(d, 0x18);
        return 1;
    default:
        return 0;
    }
    return 1;
}
