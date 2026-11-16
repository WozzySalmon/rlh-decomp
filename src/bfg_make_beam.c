/* bfg_make_beam 0x105208: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Creates the BFG's beam, a Prop (kind 21, type 0), at the position of model frame 2 with the BFG's orientation (its
 * attached point's matrix when attached), from creation data filled out of the BFG's settings (damage, stun, colour,
 * width), and keeps it in the BFG's data (+0x204) (verified: disassembly; roles inferred, bfg.h). */
#include "bfg.h"
#include "actor_kind.h"
#include "actor_create.h"
#include "gameplay.h"
#include "attach.h"
#include "system.h"

void bfg_make_beam(Actor *actor)
{
    BfgData *d = BFG(actor);
    BfgBeamCreate data;
    RwV3d pos;
    BfgAlignedMatrix matrix;
    BfgAlignedMatrix *src;

    memset(&data, 0, sizeof data);
    data.word_00 = 0;
    data.word_04 = -1;
    data.word_1c = 0;
    data.is_beam = 1;
    data.colour = d->beam_colour;
    data.hits_world = 1;
    data.damage = d->beam_damage;
    data.width = d->beam_width + d->beam_width;
    data.stuns = 1;
    data.stun = d->beam_stun;
    data.word_9c = -1;
    data.sound_on = 441;
    data.sound_off = 440;
    data.sound_29 = 435;
    data.sound_world_loop = 436;
    data.sound_victim = 437;
    data.word_98 = 0;
    bfg_bone_position(&pos, actor, 2);
    if (actor->attach)
        src = (BfgAlignedMatrix *)path_point_position(actor->attach);
    else
        src = (BfgAlignedMatrix *)&actor->right;
    matrix = *src;
    d->beam = actor_create(KIND_PROP, 0, &pos, &matrix.matrix, &data, 0, 0);
}
