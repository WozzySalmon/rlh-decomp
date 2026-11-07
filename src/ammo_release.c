/* ammo_release 0x14f448: a projectile is released. If it has flag 0x8000
 * it stops its two effects and, by type (0x6e, 0x71, 0x75, 0x76, 0x7b,
 * 0x7d, 0x7e, 0x83), starts an effect from the effect container's table
 * at its position; with flag 0x20000 it spawns a special fx; it clears the
 * controlled-projectile global if it is that one, releases its beam and
 * deletes its children. */
#include "ammo.h"
#include "attach.h"
#include "item.h"
#include "player.h"
#include "system.h"
#include "effect.h"

/* A word of the effect container's record (the effect ids ammo_release
 * starts; the container actor at +0x168 + offset; verified offsets). */
#define CONTAINER_WORD(off) (*(int *)((char *)effect_container + 0x168 + (off)))

void ammo_release(Actor *actor)
{
    AmmoRecord *r = &((Ammo *)actor)->r;
    unsigned int flags = r->flags;
    int effect = 0;
    float scale = 0.0f;
    RwV3d *pos;
    RwV3d *at;
    void *attach;

    if (flags & 0x8000) {
        effect_stop(r->trail, 0);
        effect_stop(r->trail2, 0);
        if (effect_container == 0) {
            debug_printf("NO PARTICLE CONTAINER ON LEVEL!!!\n");
        } else {
            int go = 1;

            switch (actor->type) {
            case 0x6e:
                effect = CONTAINER_WORD(0x58);
                break;
            case 0x71:
                effect = CONTAINER_WORD(0x6c);
                scale = 0.5f;
                break;
            case 0x75:
                effect = CONTAINER_WORD(0x64);
                break;
            case 0x76:
                effect = CONTAINER_WORD(0x58);
                scale = 0.5f;
                break;
            case 0x7b:
                effect = CONTAINER_WORD(0x18);
                break;
            case 0x7d:
                scale = r->f2c > 0.0f ? 2.0f : 1.0f;
                effect = CONTAINER_WORD(0x3c);
                break;
            case 0x7e:
                effect = CONTAINER_WORD(0x44);
                scale = 5.0f;
                break;
            case 0x83:
                effect = CONTAINER_WORD(0x28);
                scale = 4.0f;
                break;
            default:
                go = 0;
            }
            if (go) {
                attach = actor->attach;
                if (actor->type == 0x71) {
                    /* the original also reads the attach matrix and writes
                     * an identity into the actor's rotation rows */
                    if (attach)
                        path_point_position(attach);
                    actor->right.x = 1.0f; actor->right.y = 0.0f; actor->right.z = 0.0f;
                    actor->body_pos.x = 0.0f; actor->body_pos.y = 1.0f; actor->body_pos.z = 0.0f;
                    actor->forward.x = 0.0f; actor->forward.y = 0.0f; actor->forward.z = 1.0f;
                    attach = actor->attach;
                }
                pos = attach ? actor_target_position(attach) : &actor->pos;
                effect_start(actor, effect, scale, (RwV3d *)pos, 0, 0);
            }
        }
        flags = r->flags;
    }
    if (flags & 0x20000) {
        attach = actor->attach;
        pos = attach ? actor_target_position(attach) : &actor->pos;
        attach = actor->attach;
        at = attach ? path_point_position(attach) : &actor->right;
        special_fx_spawn(r->fx_scale, r->fx_b, r->fx_a, pos, at, actor);
    }
    if ((int)actor == player_scope_zoom)
        player_scope_zoom = 0;
    if (r->beam)
        beam_release(r->beam - 1);
    {
        Actor *child = actor->first_child;

        while (child) {
            actor_delete(child);
            child = child->next_child;
        }
    }
}
