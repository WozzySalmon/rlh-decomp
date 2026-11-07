/* prop_message 0x12d508: a prop's message handler: toggle its sound (1),
 * delete (0x12), a clip (0x1d, 0x8b), set position (0x2e) or matrix
 * (0x2f), change state (0x47), start a turn (0x6c), answer a value
 * (0x74). Returns 1 when handled, 0 for any other message. */
#include "gameplay.h"

void prop_change_state(Actor *actor, void *data);   /* 0x12c4c8 */
void prop_start_turn(Actor *actor, float a, float b);   /* 0x12d2b8 */

int prop_message(Actor *actor, int unused, int message, void *data, void *data2)
{
    PropData *p = (PropData *)((char *)actor + 0x168);
    float *v = (float *)data;

    switch (message) {
    case 1:
        if (p->has_sound) {
            p->sound_on = (p->sound_on == 0);
            if (p->sound_on) {
                p->handle_b = actor_play_sound(p->toggle_sound, actor, 0, 0, 0.0f, 0.0f);
            } else {
                actor_sound_stop(p->handle_b, 100.0f);
                actor_sound_stop(p->handle_a, 50.0f);
                p->handle_b = 0;
                p->handle_a = 0;
            }
        }
        return 1;
    case 0x12:
        actor_delete(actor);
        return 1;
    case 0x1d:
        actor_start_clip(actor, *(int *)data, 0x12);
        ACTOR_STATE(actor) = 4;
        return 1;
    case 0x2e:
        actor->pos.x = v[0];
        actor->pos.y = v[1];
        actor->flags |= ACTOR_MOVED;
        actor->pos.z = v[2];
        if (ACTOR_BODY(actor)) {
            void (*fn)(void *) = *(void (**)(void *))((char *)ACTOR_BODY(actor) + 8);
            if (fn)
                fn(ACTOR_BODY(actor));
        }
        return 1;
    case 0x2f:
        *(RwV3d *)((char *)actor + 0x60) = *(RwV3d *)&v[0];
        *(RwV3d *)((char *)actor + 0x70) = *(RwV3d *)&v[4];
        *(RwV3d *)((char *)actor + 0x80) = *(RwV3d *)&v[8];
        return 1;
    case 0x47:
        prop_change_state(actor, data);
        return 1;
    case 0x6c:
        prop_start_turn(actor, v[0], *(float *)data2);
        return 1;
    case 0x74:
        *v = p->message_74_value;
        return 1;
    case 0x8b:
        if ((int)data == 0x68) {
            p->clip_a = (int)data2;
            actor_start_clip(actor, (int)data2, 0x12);
            ACTOR_STATE(actor) = 1;
        } else if ((int)data == 1) {
            p->clip_b = (int)data2;
            actor_start_clip(actor, (int)data2, 0x11);
            ACTOR_STATE(actor) = 2;
        }
        return 1;
    }
    return 0;
}
