/* creature_attach_weapon 0x11d310: byte for byte the original's (match_check.py: MATCH, 2026-11-22 ).
 * The old forced match's notes (2026-11-20, all gone now): empty tied asm raised the hand, 1.0 and a0 producers,
 * the non-volatile tied fp2 copy put a2 after a3, and volatile frame copies with memory-input ties set the
 * negations among the copies.
 * Holds `weapon` in the creature's hand (attach mode `mode` is the joint) (inferred: roles; verified: the
 * arithmetic). With a weapon: asks creature_weapon_offset for its offset and rotation, builds its matrix from the
 * rotation turned by the inverse of the hand frame of its model (held_frames: the 3x3 transposed, with the
 * translation that undoes the frame's position), writes the rows and the offset into the weapon, sets its flag
 * 0x2000000, attaches it (attach_to_joint) and clears its flag 8. With or without one, the creature then records
 * it (weapon at +0x1dc) and its type (+0x1d4, read even for no weapon, as the original does). */
#include "creature_update.h"
#include "npc.h"
#include "weapon.h"

static __inline__ void v3_scale(RwV3d *o, RwV3d *v, float k)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ void v3_add(RwV3d *o, RwV3d *a, RwV3d *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void v3_set(RwV3d *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

/* d = *s, one component at a time: the original's matrix row copies are lwc1/swc1 pairs (inferred from the words). */
static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void v3_neg(RwV3d *o, RwV3d *v)
{
    o->x = -v->x;
    o->y = -v->y;
    o->z = -v->z;
}

/* inverse of a hand frame: its 3x3 transposed, with the translation that undoes its position */
static __inline__ void hand_frame_inverse(RwMatrix *frame, HeldFrame *hand)
{
    RwMatrix t;
    RwV3d sum2, sum1, a, b, c;

    v3_set(&t.right, hand->matrix.right.x, hand->matrix.up.x, hand->matrix.at.x);
    v3_set(&t.up, hand->matrix.right.y, hand->matrix.up.y, hand->matrix.at.y);
    v3_set(&t.at, hand->matrix.right.z, hand->matrix.up.z, hand->matrix.at.z);
    v3_scale(&a, &t.right, hand->matrix.pos.x);
    v3_scale(&b, &t.up, hand->matrix.pos.y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &t.at, hand->matrix.pos.z);
    v3_add(&sum2, &sum1, &c);
    v3_neg(&t.pos, &sum2);
    v3_copy(&frame->right, &t.right);
    v3_copy(&frame->up, &t.up);
    v3_copy(&frame->at, &t.at);
    v3_copy(&frame->pos, &t.pos);
    *(float *)&frame->flags = 0.0f;
    *(float *)&frame->pad1 = 0.0f;
    *(float *)&frame->pad2 = 0.0f;
    *(float *)&frame->pad3 = 1.0f;
}

#define D(type, off) (*(type *)(data + (off)))

void creature_attach_weapon(Creature *creature, Actor *weapon, int mode)
{
    char *data = ACTOR_DATA(creature);   /* the original works from the data block's address */

    if (weapon) {
        RwV3d position, rotation;
        RwMatrix turned, frame;

        creature_weapon_offset((Actor *)creature, (int)weapon, &position, &rotation);
        matrix_identity(&turned);
        matrix_turn_x(&turned, &turned, (int)(rotation.x * 2048.0f / 360.0f));
        matrix_turn_y(&turned, &turned, (int)(rotation.y * 2048.0f / 360.0f));
        matrix_turn_z(&turned, &turned, (int)(rotation.z * 2048.0f / 360.0f));
        hand_frame_inverse(&frame, &held_frames[weapon->anim->group]);
        matrix_multiply(&turned, &turned, &frame);
        v3_copy(&weapon->right, &turned.right);
        weapon->flags |= 0x2000000;
        v3_copy(&weapon->up, &turned.up);
        v3_copy(&weapon->forward, &turned.at);
        v3_copy(&weapon->pos, &position);
        attach_to_joint((Actor *)creature, weapon, mode);
        weapon->flags &= ~8u;
    }
    D(Actor *, 0x74) = weapon;
    D(int, 0x6c) = weapon->type;
}
