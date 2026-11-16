/* effect_follow_update 0x17c310: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the loop
 * is indexed (for i, all fields through effect_follow[i]), which gives the original's two stride-16 induction
 * variables and its signed test, the dead-effect arm is an if/else instead of a continue, and both matrix sources
 * are an if/else with the actor's matrix second).
 * For each effect in the follow table, drops the entry when the effect is dead, else moves the effect to its
 * actor's matrix (a weapon's: the position its message 126 gives; or the joint's, or the attachment's) (verified).
 */
#include "effect.h"
#include "actor_kind.h"
#include "attach.h"
#include "renderware.h"
#include "light.h"

int effect_follow_update(void)
{
    RwMatrix frame;
    RwV3d pos;
    RwMatrix joint_matrix;
    Actor *actor;
    RwMatrix *source;
    int i;

    for (i = 0; i < 64; i++) {
        if (effect_follow[i].active == 0)
            continue;
        if (effect_alive(effect_follow[i].handle) == 0) {
            actor = effect_follow[i].actor;
            if (actor->kind == KIND_WEAPON) {
                actor_send_message(actor, actor, MSG_AIM_POINT, (int)&pos, 0);
                if (actor->attach != 0)
                    source = path_point_position(actor->attach);
                else
                    source = ACTOR_MATRIX(actor);
                frame_set_matrix(source, &frame);
                frame.pos = pos;
                RwMatrixUpdate(&frame);
            } else {
                if (effect_follow[i].joint != 0 && actor_joint_world_matrix(actor, effect_follow[i].joint, &joint_matrix) != 0) {
                    frame_set_matrix(&joint_matrix, &frame);
                } else {
                    if (actor->attach != 0)
                        source = path_point_position(actor->attach);
                    else
                        source = ACTOR_MATRIX(actor);
                    frame_set_matrix(source, &frame);
                }
            }
            effect_set_matrix(effect_follow[i].handle, &frame);
        } else
            effect_follow[i].active = 0;
    }
    return 0;
}
