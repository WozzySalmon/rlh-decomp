/* bfg_update 0x1068f0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Per-update of the BFG (the actor's update hook). On the first update (flag 2) creates the beam, the dart, missile
 * and shot guns, and clears the in-flight count, overcharge and charge; then runs the handler of its state (+0x270):
 * 0 bfg_idle, 1 bfg_charge, 2 the beam routine (bfg_beam_update, unexported), 3 bfg_missile_recoil, 4 bfg_shot_recoil
 * (jump table at 0x3f5730; each a tail call) (verified: disassembly). */
#include "bfg.h"
#include "gameplay.h"

void bfg_update(Actor *actor)
{
    BfgData *d = BFG(actor);

    if (actor->flags & 2) {
        bfg_make_beam(actor);
        bfg_make_dart_gun(actor);
        bfg_make_missile_gun(actor);
        bfg_make_shot_gun(actor);
        d->overcharge = 0.0f;
        d->charge = 0.0f;
        d->missiles_in_flight = 0;
    }
    switch (ACTOR_STATE(actor)) {
    case 0:
        bfg_idle(actor);
        break;
    case 1:
        bfg_charge(actor);
        break;
    case 2:
        bfg_beam_update(actor);
        break;
    case 4:
        bfg_shot_recoil(actor);
        break;
    case 3:
        bfg_missile_recoil(actor);
        break;
    }
}
