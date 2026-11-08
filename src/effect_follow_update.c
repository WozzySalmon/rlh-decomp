/* effect_follow_update 0x17c310: for each effect in the follow table, drops the entry when the effect is dead, else moves the effect to its actor's matrix (a weapon's: the position its message 126 gives; or the joint's, or the attachment's) (verified). */
#include "effect.h"
#include "attach.h"
#include "renderware.h"
#include "light.h"

int effect_follow_update(void)
{
    RwMatrix frame;
    RwV3d pos;
    RwMatrix joint_matrix;
    EffectFollow *f;
    Actor *actor;
    RwMatrix *source;

    for (f = effect_follow; f < effect_follow + 64; f++) {
        if (f->active == 0)
            continue;
        if (effect_alive(f->handle) != 0) {
            f->active = 0;
            continue;
        }
        actor = f->actor;
        if (actor->kind == 12) {
            actor_send_message(actor, actor, 126, (int)&pos, 0);
            source = ACTOR_MATRIX(actor);
            if (actor->attach != 0)
                source = path_point_position(actor->attach);
            frame_set_matrix(source, &frame);
            frame.pos = pos;
            RwMatrixUpdate(&frame);
        } else {
            if (f->joint != 0 && actor_joint_world_matrix(actor, f->joint, &joint_matrix) != 0) {
                frame_set_matrix(&joint_matrix, &frame);
            } else {
                source = ACTOR_MATRIX(actor);
                if (actor->attach != 0)
                    source = path_point_position(actor->attach);
                frame_set_matrix(source, &frame);
            }
        }
        effect_set_matrix(f->handle, &frame);
    }
    return 0;
}
