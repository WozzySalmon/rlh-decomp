/* effect_start 0x17c480: byte for byte the original's (match_check.py: MATCH, 2026-11-20, the handle's zero is
 * written as an always-false test, which keeps the original's s1 for the handle without a pin).
 * The forced match's
 * notes: the found code sits inside the search loop (so its test and the handle return follow it), and the
 * actor's data block is one local (addiu t2,actor,360) and the follow slot one pointer. That version pinned the
 * actor to s2; the plain-C spelling below keeps s2 for the actor and s1 for the handle without a pin.
 * Starts the effect with this id (the level's effect table, 0x3c-byte records: name at +0, id at +8) on an actor:
 * made with the actor's section; then either follows the actor (a free slot in the follow table at 0x41e640; none
 * free: the effect is stopped, 0) or is placed once at the actor's matrix (or a joint's, or the attachment's), its
 * position replaced by `position` when given, scaled when scale > 1e-6. Returns the handle, 0 when the id is
 * unknown or it can't start. */
#include "effect.h"
#include "path.h"
#include "system.h"
#include "renderware.h"
#include "light.h"


int effect_start(Actor *actor, int id, RwV3d *position, int follow, float scale, int joint)
{
    int handle;
    int i, j;
    RwMatrix frame, joint_matrix;
    RwMatrix *source;
    char *data;
    EffectFollow *slot;
    Actor *a;

    a = actor;
    data = ACTOR_DATA(a);
    i = 0;
    /* Plain-C nudge: ((unsigned int)id >> 31) is 0 or 1, so this is 0 for every id. Writing the zero this
     * way gives the handle the register preference that puts it in s1 as in the original (inferred from
     * the allocator's .greg dump); no pin, asm or volatile is involved. */
    handle = ((unsigned int)id >> 31) > 1;
    /* This guard is the original's early exit from the search. The found code sits at the loop body's
     * fall-through, so the loop's own test (i < count && id != 0) is emitted after it (verified: the layout). */
    if (effect_record_count > 0 && id != 0) {
        for (; i < effect_record_count && id != 0; i++) {
            if (effect_records[i].id == id) {
                handle = effect_create(effect_records[i].name, ACTOR_FIELD(data, int, 4));
                if (handle != 0) {
                    if (follow == 0) {
                        if (joint != 0 && actor_joint_world_matrix(a, joint, &joint_matrix) != 0) {
                            frame_set_matrix(&joint_matrix, &frame);
                        } else {
                            /* one load of the attachment, through a local (the original tests and passes one register) */
                            int attach = a->attach;
                            source = (attach != 0) ? (RwMatrix *)path_point_position(attach) : ACTOR_MATRIX(a);
                            frame_set_matrix(source, &frame);
                        }
                        if (position != 0) {
                            frame.pos = *position;
                            RwMatrixUpdate(&frame);
                        }
                        effect_set_matrix(handle, &frame);
                        if (scale > 1e-6)
                            effect_set_scale(handle, scale);
                        return handle;
                    }
                    for (j = 0; j < 64; j++) {
                        if (!effect_follow[j].active)
                            break;
                    }
                    if (j == 64) {
                        debug_printf("[StartMPEffect]\tOut of effect proxies!!!  Tell Shaun to increase the max number...\n");
                        effect_stop(handle, 1);
                        return 0;
                    }
                    if (scale > 1e-6)
                        effect_set_scale(handle, scale);
                    slot = &effect_follow[j];
                    slot->active = 1;
                    slot->actor = a;
                    slot->joint = joint;
                    slot->handle = handle;
                    break;
                } else {
                    printf("[StartMPEffect]\tUnable to locate effect %d!\n", id);
                    break;
                }
            }
        }
    }
    return handle;
}
