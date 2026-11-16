/* prop_message 0x12d508: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the cases all
 * break to one return 1 after the switch, the 0x2e position and 0x2f vectors are copied member by member through
 * pointers, and the data pointer is used directly (no float* local)).
 * A prop's message handler: toggle its sound (1),
 * delete (0x12), a clip (0x1d, 0x8b), set position (0x2e) or matrix
 * (0x2f), change state (0x47), start a turn (0x6c), answer a value
 * (0x74). Returns 1 when handled, 0 for any other message. */
#include "gameplay.h"


int prop_message(Actor *actor, int unused, int message, void *data, void *data2)
{
    PropData *p = (PropData *)(ACTOR_DATA(actor));
    void *arg2 = data2;

    switch (message) {
    case MSG_START:
        if (p->has_sound) {
            p->sound_on = (p->sound_on == 0);
            if (p->sound_on) {
                p->handle_b = actor_play_sound(p->toggle_sound, actor, 0, 0.0f, 0.0f, 0);
            } else {
                actor_sound_stop(p->handle_b, 100.0f);
                actor_sound_stop(p->handle_a, 50.0f);
                p->handle_a = 0;
                p->handle_b = 0;
            }
        }
        break;
    case 0x74:
        *(float *)data = p->message_74_value;
        break;
    case MSG_DELETE:
        actor_delete(actor);
        break;
    case 0x2e: {
        RwV3d *pp = &actor->pos;
        actor->pos.x = ((float *)data)[0];
        pp->y = ((float *)data)[1];
        actor->flags |= ACTOR_MOVED;
        pp->z = ((float *)data)[2];
        if (ACTOR_BODY(actor)) {
            void (*fn)(void *) = *(void (**)(void *))((char *)ACTOR_BODY(actor) + 8);
            if (fn)
                fn(ACTOR_BODY(actor));
        }
        break;
    }
    case 0x2f: {
        RwV3d *d0 = (RwV3d *)((char *)actor + 0x60);
        RwV3d *d1 = (RwV3d *)((char *)actor + 0x70);
        RwV3d *d2 = (RwV3d *)((char *)actor + 0x80);
        RwV3d *s0 = (RwV3d *)data;
        RwV3d *s1 = (RwV3d *)((char *)data + 0x10);
        RwV3d *s2 = (RwV3d *)((char *)data + 0x20);
        d0->x = s0->x;
        d0->y = s0->y;
        d0->z = s0->z;
        d1->x = s1->x;
        d1->y = s1->y;
        d1->z = s1->z;
        d2->x = s2->x;
        d2->y = s2->y;
        d2->z = s2->z;
        break;
    }
    case MSG_CHANGE_STATE:
        prop_change_state(actor, data);
        break;
    case 0x6c:
        prop_start_turn(actor, ((float *)data)[0], *(float *)arg2);
        break;
    case 0x1d:
        actor_start_clip(actor, *(int *)data, 0x12);
        ACTOR_STATE(actor) = 4;
        break;
    case 0x8b:
        if ((int)data == 0x68) {
            p->clip_a = (int)arg2;
            actor_start_clip(actor, (int)arg2, 0x12);
            ACTOR_STATE(actor) = 1;
        } else if ((int)data == 1) {
            p->clip_b = (int)arg2;
            actor_start_clip(actor, (int)arg2, 0x11);
            ACTOR_STATE(actor) = 2;
        }
        break;
    default:
        return 0;
    }
    return 1;
}
