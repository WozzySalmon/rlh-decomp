/* effect_start 0x17c480: starts the effect with this id (the level's effect table, 0x3c-byte records: name at +0, id at +8) on an actor: made with the actor's section; then either follows the actor (a free slot in the follow table at 0x41e640; none free: the effect is stopped, 0) or is placed once at the actor's matrix (or a joint's, or the attachment's), its position replaced by `position` when given, scaled when scale > 1e-6. Returns the handle, 0 when the id is unknown or it can't start. */
#include "effect.h"
#include "path.h"
#include "system.h"

int printf(const char *format, ...);
int actor_joint_world_matrix(Actor *actor, int joint, RwMatrix *out);   /* 0x190468 */
void frame_set_matrix(RwMatrix *source, void *frame_matrix);   /* 0x1cfc18 */
void *RwMatrixUpdate(RwMatrix *matrix);                                  /* 0x23d1a8 */

int effect_start(Actor *actor, int id, float scale, RwV3d *position, int follow, int joint)
{
    int handle = 0;
    int i;
    RwMatrix frame, joint_matrix;
    RwMatrix *source;

    if (effect_record_count <= 0 || id == 0)
        return 0;
    for (i = 0; i < effect_record_count; i++) {
        if (effect_records[i].id == id)
            break;
    }
    if (i >= effect_record_count)
        return 0;
    handle = effect_create(effect_records[i].name, ACTOR_SECTION(actor));
    if (handle == 0) {
        printf("[StartMPEffect]\tUnable to locate effect %d!\n", id);
        return handle;
    }
    if (follow == 0) {
        if (joint == 0 || actor_joint_world_matrix(actor, joint, &joint_matrix) == 0) {
            source = ACTOR_MATRIX(actor);
            if (actor->attach != 0)
                source = (RwMatrix *)path_point_position(actor->attach);
            frame_set_matrix(source, &frame);
        } else {
            frame_set_matrix(&joint_matrix, &frame);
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
    for (i = 0; i < 64; i++) {
        if (!effect_follow[i].active)
            break;
    }
    if (i == 64) {
        debug_printf("[StartMPEffect]\tOut of effect proxies!!!  Tell Shaun to increase the max number...\n");
        effect_stop(handle, 1);
        return 0;
    }
    if (scale > 1e-6)
        effect_set_scale(handle, scale);
    effect_follow[i].active = 1;
    effect_follow[i].actor = actor;
    effect_follow[i].joint = joint;
    effect_follow[i].handle = handle;
    return handle;
}
