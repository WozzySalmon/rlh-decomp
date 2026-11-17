/* boss_bfg_attach_part 0x10cac0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the matched npc_hold_item hand-frame shape with pinned pointers, nine pinned hand floats and tied asms, plus the volatile frame copies and the pointer store outside the if).
 * Attaches the BFG boss's part (the actor the declaration index at data block +0x28, creature +0x190, names) to joint 4:
 * its matrix is the rotation (49.9, -23.0, 75.6 degrees) turned onto the identity and multiplied by the inverse of
 * the hand frame of its model (held_frames: the 3x3 transposed, the position undone), its position (0.75, 1.15, -0.73);
 * it records the part's type at data +0x6c and the part at +0x74 (verified: disassembly; roles inferred). */
#include "creature_update.h"
#include "npc.h"
#include "weapon.h"

typedef struct { float x, y, z, w; } Row4;   /* a 16-byte row of temporaries (the original's frame keeps them) */

void boss_bfg_attach_part(Creature *creature)
{
    char *data = ACTOR_DATA(creature);   /* the original works from the data block's address */
    Actor *weapon = actor_by_decl_index(*(int *)(data + 40));

    if (weapon) {
        RwV3d position, rotation;
        RwMatrix turned, frame;
        HeldFrame *hand;
        RwMatrix inverse;                     /* the hand frame inverted: the 3x3 transposed, the position undone */
        Row4 sum, part, scaled_x, scaled_y, scaled_z;   /* the dot products' terms, kept in the frame (16 bytes a row) */
        RwMatrix *h;
        RwV3d *v, *r, *u, *f, *p;
        register HeldFrame *base asm("$3");   /* nudge: the original keeps the table's address in v1 */
        register RwMatrix *fp asm("$7");
        register RwMatrix *fa asm("$4");
        register RwMatrix *fb asm("$5");
        register RwMatrix *fc asm("$6");
        RwMatrix *fp2;
        float one;   /* nudge: 1.0f loaded early */

        position.x = 0.75f; position.y = 1.15f; position.z = -0.73f;
        v = &rotation; v->x = 49.9f; v->y = -23.0f; v->z = 75.6f;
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
        r = &weapon->right; u = &weapon->up; f = &weapon->forward; p = &weapon->pos;
        r->x = turned.right.x; r->y = turned.right.y; r->z = turned.right.z;
        weapon->flags |= 0x2000000;
        u->x = turned.up.x; u->y = turned.up.y; u->z = turned.up.z;
        f->x = turned.at.x; f->y = turned.at.y; f->z = turned.at.z;
        p->x = position.x; p->y = position.y; p->z = position.z;
        attach_to_joint((Actor *)creature, weapon, 4);
        *(int *)(data + 0x6c) = weapon->type;
        asm volatile("" ::: "memory");   /* nudge: no reordering of these two stores */
    }
    *(Actor **)(data + 0x74) = weapon;
}
