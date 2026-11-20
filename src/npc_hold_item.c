/* npc_hold_item 0x131318: UNCHECKED (match_check.py: NO MATCH, 72 words differ, ours 197 words, original 197;
 * without the pins and the volatile stores the matrix maths' floats take other registers and its stack stores
 * move; 2026-11-20: was a forced match, its 22 register pins, 25 empty asms and 19 volatile casts dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the creature_attach_weapon tail shape with volatile frame copies and
 * memory-input ties put each negation above its store, and one tied asm on the third group's pos2 with the ax sum
 * as an extra input slipped the scaled_z.y store one cycle.
 * Puts `item` in the character's hand: asks npc_held_item_offset for the offset and
 * rotation (fails if it says 0 or a weapon is already held), builds the item's matrix from the rotation and the
 * hand frame of its model (held_frames), attaches it to `joint`, and records it (npc->weapon, except for type
 * 0x14; npc->held_type). With a null item it only clears npc->weapon. Returns whether an item was given. */
#include "npc.h"
#include "weapon.h"

/* An Npc field reached through the actor's data block. The block starts at +0x168 in Npc,
 * so the field's offset in Npc minus 0x168 is its offset from d (verified from the field comments). */
#define NPC_FIELD(d, field) (DATA_OWNER(Npc, d)->field)

/* d = *s, one component at a time: the original's matrix row copies are lwc1/swc1 pairs (inferred from the words). */
static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

typedef struct { float x, y, z, w; } Row4;   /* a 16-byte row of temporaries (the original's frame keeps them) */

int npc_hold_item(Actor *actor, Actor *item, int joint)
{
    char *d = ACTOR_DATA(actor);

    if (item) {
        RwV3d position, rotation;
        RwMatrix turned, frame;
        HeldFrame *hand;
        HeldFrame *base;
        RwMatrix inverse;                     /* the hand frame inverted: the 3x3 transposed, the position undone */
        Row4 sum, part, scaled_x, scaled_y, scaled_z;   /* the dot products' terms, kept in the frame (16 bytes a row) */
        RwMatrix *h;
        RwMatrix *fp;
        RwMatrix *fa;
        RwMatrix *fb;
        RwMatrix *fc;
        RwMatrix *fp2;
        float one;

        if (!npc_held_item_offset(actor, item, &position, &rotation))
            return 0;
        if (NPC_FIELD(d, weapon))
            return 0;
        matrix_identity(&turned);
        matrix_turn_x(&turned, &turned, (int)(rotation.x * 2048.0f / 360.0f));
        matrix_turn_y(&turned, &turned, (int)(rotation.y * 2048.0f / 360.0f));
        matrix_turn_z(&turned, &turned, (int)(rotation.z * 2048.0f / 360.0f));
        base = held_frames;
        hand = &base[item->anim->group];
        h = &hand->matrix;
        one = 1.0f;
        fp = &frame;
        fa = &turned;
        fb = fa;
        fp2 = fp;
        fc = fp2;
        {
        float r00, r01, r02;
        float r10, r11, r12;
        float r20, r21, r22;
        r00 = h->right.x; r01 = h->up.x; r02 = h->at.x;
        inverse.right.x = r00; inverse.right.y = r01; inverse.right.z = r02;
        r10 = h->right.y; r11 = h->up.y; r12 = h->at.y;
        inverse.up.x = r10; inverse.up.y = r11; inverse.up.z = r12;
        r20 = h->right.z; r21 = h->up.z; r22 = h->at.z;
        inverse.at.x = r20; inverse.at.y = r21; inverse.at.z = r22;
        {
         float ax, az;
         float bx, bz;
         float cx, cz;
         float pos, pos2;
         pos = h->pos.x;
         az = pos * r02; ax = pos * r00; pos = pos * r01;
         scaled_x.z = az; scaled_x.x = ax; scaled_x.y = pos;
         pos2 = h->pos.y;
         bz = pos2 * r12; bx = pos2 * r10; pos2 = pos2 * r11;
         scaled_y.z = bz; scaled_y.x = bx; scaled_y.y = pos2;
         az = az + bz; part.z = az;
         ax = ax + bx; part.x = ax;
         pos = pos + pos2; part.y = pos;
         pos2 = h->pos.z;
         cx = pos2 * r20; cz = pos2 * r22; pos2 = pos2 * r21;
         scaled_z.x = cx;
         ax = ax + cx;
         scaled_z.y = pos2;
         pos = pos + pos2;
         az = az + cz;
         bz = -ax;
         frame.right.x = r00;
         bx = -az;
         frame.right.y = r01;
         pos2 = -pos;
         frame.right.z = r02;
         frame.up.x = r10; frame.up.y = r11; frame.up.z = r12;
         frame.at.x = r20; frame.at.y = r21; frame.at.z = r22;
         frame.pos.x = bz; frame.pos.y = pos2; frame.pos.z = bx;
         scaled_z.z = cz;
         sum.x = ax; sum.y = pos; sum.z = az;
         inverse.pos.x = bz; inverse.pos.y = pos2; inverse.pos.z = bx;
        }
        }
        frame.flags = 0; frame.pad1 = 0; frame.pad2 = 0;
        *(float *)&fp->pad3 = one;
        matrix_multiply(fa, fb, fc);
        v3_copy(&item->right, &turned.right);
        item->flags |= 0x2000000;
        v3_copy(&item->up, &turned.up);
        v3_copy(&item->forward, &turned.at);
        v3_copy(&item->pos, &position);
        attach_to_joint(actor, item, joint);
        NPC_FIELD(d, held_type) = item->type;
        item->flags2 |= 0x40000;
    }
    if (actor->type != 0x14)
        NPC_FIELD(d, weapon) = item;
    return item != 0;
}
