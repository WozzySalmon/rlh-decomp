/* creature_attach_weapon 0x11d310: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since empty tied asm raised the hand, 1.0 and a0 producers, the non-volatile tied fp2 copy put a2 after a3, and volatile frame copies with memory-input ties set the negations among the copies).
 * holds `weapon` in the creature's hand (attach mode `mode` is the joint) (inferred: roles; verified: the
 * arithmetic). With a weapon: asks creature_weapon_offset for its offset and rotation, builds its matrix from the
 * rotation turned by the inverse of the hand frame of its model (held_frames: the 3x3 transposed, with the
 * translation that undoes the frame's position), writes the rows and the offset into the weapon, sets its flag
 * 0x2000000, attaches it (attach_to_joint) and clears its flag 8. With or without one, the creature then records
 * it (weapon at +0x1dc) and its type (+0x1d4, read even for no weapon, as the original does). */
#include "creature_update.h"
#include "npc.h"
#include "weapon.h"

/* d = *s, one component at a time: the original's matrix row copies are lwc1/swc1 pairs (inferred from the words). */
static __inline__ void v3_copy(RwV3d *d, RwV3d *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

typedef struct { float x, y, z, w; } Row4;   /* a 16-byte row of temporaries (the original's frame keeps them) */

#define D(type, off) (*(type *)(data + (off)))

void creature_attach_weapon(Creature *creature, Actor *weapon, int mode)
{
    char *data = ACTOR_DATA(creature);   /* the original works from the data block's address */

    if (weapon) {
        RwV3d position, rotation;
        RwMatrix turned, frame;
        HeldFrame *hand;
        register HeldFrame *base asm("$3");   /* nudge: the original keeps the table's address in v1 */
        RwMatrix inverse;                     /* the hand frame inverted: the 3x3 transposed, the position undone */
        Row4 sum, part, scaled_x, scaled_y, scaled_z;   /* the dot products' terms, kept in the frame (16 bytes a row) */
        RwMatrix *h;
        register RwMatrix *fp asm("$7");
        register RwMatrix *fa asm("$4");
        register RwMatrix *fb asm("$5");
        register RwMatrix *fc asm("$6");
        RwMatrix *fp2;
        float one;

        creature_weapon_offset((Actor *)creature, (int)weapon, &position, &rotation);
        matrix_identity(&turned);
        matrix_turn_x(&turned, &turned, (int)(rotation.x * 2048.0f / 360.0f));
        matrix_turn_y(&turned, &turned, (int)(rotation.y * 2048.0f / 360.0f));
        matrix_turn_z(&turned, &turned, (int)(rotation.z * 2048.0f / 360.0f));
        base = held_frames;
        hand = &base[weapon->anim->group];
        asm("" : "=&r"(hand) : "0"(hand));   /* nudge: raise hand */
        asm("" : "=&r"(hand) : "0"(hand));   /* nudge: raise hand */
        h = &hand->matrix;
        one = 1.0f;
        asm("" : "=&f"(one) : "0"(one));   /* nudge: raise 1.0 */
        asm("" : "=&f"(one) : "0"(one));   /* nudge: raise 1.0 */
        asm("" : "=&f"(one) : "0"(one));   /* nudge: raise 1.0 */
        fp = &frame;
        fa = &turned;
        asm("" : "=&r"(fa) : "0"(fa), "r"(fp));   /* nudge: raise fa */
        fb = fa;
        asm("" : "=r"(fp2) : "0"(fp));   /* nudge: a2 is a copy of a3 */
        fc = fp2;
        asm volatile("");   /* nudge: argument setup above the hand index */
        asm volatile("" : : "r"(fa), "r"(fb), "r"(fc));   /* nudge: argument registers */
        {
        register float r00 asm("$f12"), r01 asm("$f13"), r02 asm("$f14");
        register float r10 asm("$f9"), r11 asm("$f10"), r12 asm("$f11");
        register float r20 asm("$f6"), r21 asm("$f7"), r22 asm("$f8");
        r00 = h->right.x; r01 = h->up.x; r02 = h->at.x;
        inverse.right.x = r00; inverse.right.y = r01; inverse.right.z = r02;
        asm volatile("");   /* nudge: keeps the next row's loads below these stores */
        r10 = h->right.y; r11 = h->up.y; r12 = h->at.y;
        inverse.up.x = r10; inverse.up.y = r11; inverse.up.z = r12;
        asm volatile("");   /* nudge: keeps the next row's loads below these stores */
        r20 = h->right.z; r21 = h->up.z; r22 = h->at.z;
        inverse.at.x = r20; inverse.at.y = r21; inverse.at.z = r22;
        asm volatile("");   /* nudge: keeps the next position load below these stores */
        {
         register float ax asm("$f3"), az asm("$f5");
         register float bx asm("$f4"), bz asm("$f2");
         register float cx asm("$f2"), cz asm("$f15");
         register float pos asm("$f1"), pos2 asm("$f0");   /* nudge: the original reuses the position register for each group's y product */
         pos = h->pos.x;
         az = pos * r02; ax = pos * r00; pos = pos * r01;
         scaled_x.z = az; scaled_x.x = ax; scaled_x.y = pos;
        asm volatile("");   /* nudge: keeps the next position load below these stores */
         pos2 = h->pos.y;
         bz = pos2 * r12; bx = pos2 * r10; pos2 = pos2 * r11;
         scaled_y.z = bz; scaled_y.x = bx; scaled_y.y = pos2;
         az = az + bz; part.z = az;
         ax = ax + bx; part.x = ax;
         pos = pos + pos2; part.y = pos;
        asm volatile("");   /* nudge: keeps the next position load below these stores */
         pos2 = h->pos.z;
         cx = pos2 * r20; cz = pos2 * r22; pos2 = pos2 * r21;
         scaled_z.x = cx; scaled_z.y = pos2;
         ax = ax + cx;
         pos = pos + pos2;
         az = az + cz;
         bz = -ax;
         asm volatile("");   /* nudge: the copy below follows this negation */
         *(volatile float *)&frame.right.x = r00;
         bx = -az;
         asm volatile("");   /* nudge: the copy below follows this negation */
         asm("" : "=&f"(bx) : "0"(bx), "m"(frame.right.x));   /* nudge: this negation follows the copy above */
         *(volatile float *)&frame.right.y = r01;
         pos2 = -pos;
         asm volatile("");   /* nudge: the copy below follows this negation */
         asm("" : "=&f"(pos2) : "0"(pos2), "m"(frame.right.y));   /* nudge: this negation follows the copy above */
         *(volatile float *)&frame.right.z = r02;
         *(volatile float *)&frame.up.x = r10; *(volatile float *)&frame.up.y = r11; *(volatile float *)&frame.up.z = r12;
         *(volatile float *)&frame.at.x = r20; *(volatile float *)&frame.at.y = r21; *(volatile float *)&frame.at.z = r22;
         *(volatile float *)&frame.pos.x = bz; *(volatile float *)&frame.pos.y = pos2; *(volatile float *)&frame.pos.z = bx;
         *(volatile float *)&scaled_z.z = cz;
         *(volatile float *)&sum.x = ax; *(volatile float *)&sum.y = pos; *(volatile float *)&sum.z = az;
         *(volatile float *)&inverse.pos.x = bz; *(volatile float *)&inverse.pos.y = pos2; *(volatile float *)&inverse.pos.z = bx;
        }
        }
        frame.flags = 0; frame.pad1 = 0; frame.pad2 = 0;
        asm volatile("");   /* nudge: the 1.0 store belongs in the call's delay slot */
        *(float *)&fp->pad3 = one;
        matrix_multiply(fa, fb, fc);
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
