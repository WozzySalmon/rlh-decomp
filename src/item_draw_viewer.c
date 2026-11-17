/* item_draw_viewer 0x126c48: UNCHECKED (match_check.py: NO MATCH, 15 words differ, ours 263 words, original
 * 263; the scaled pos.y add.s takes the first free fmac slot at +0x100 where the original keeps it back at
 * +0x144, so our nine axis mul.s and the stores after them land one slot late through +0x160; the rest matches).
 * Draws an item in the viewer over scale / its pickup size (+0x180), about the group's box centre, turned a
 * quarter turn about y (-0x600 steps) and moved to `position`, through the group's axis matrix (model record
 * +0x80): the axis matrix times that turned, scaled and moved matrix, then model_render with a zero world switch
 * (so the current world lights it; the port's hud-icon-light.md). The fourth argument is not read (verified from
 * the words; what the callers pass it for is open). The original also stores the negated centre to a second
 * local it never reads: the frame below keeps it (verified from the stores). The arithmetic and the calls are
 * the original's (verified from the words); the role of the axis matrix is the port's reading. */
#include "item.h"
#include "model.h"

typedef struct Row4 { float x, y, z, w; } Row4;   /* a 16-byte row of the original's frame */

/* The model record seen from its box centre, the base the original builds
 * its addresses on: the centre at +0x00, the clump at +0x10 and the group's
 * axis matrix at +0x50 (verified from the loads' offsets: 0(v0), 16(v0) and
 * base+0x50). */
typedef struct ModelCentre {
    RwV3d centre;                /* +0x00 */
    char unknown_0c[0x04];
    void *clump;                 /* +0x10 */
    char unknown_14[0x3c];
    RwMatrix axis;               /* +0x50 */
} ModelCentre;

void item_draw_viewer(float scale, Actor *item, RwV3d *position, int a3)
{
    Weapon *w = (Weapon *)item;
    RwMatrix m, rot, scaled;
    RwV3d offset;
    RwMatrix out;
    Row4 sum, part, scaled_x, scaled_y, scaled_z;
    Row4 pos, pos_sum, pos_part, pos_x, pos_y, pos_z;
    RwMatrix *axis;
    register RwV3d *up asm("$3");  /* nudge: row base in v1 */
    register RwV3d *at asm("$5");  /* nudge: row base in a1 */
    register RwV3d *pp asm("$6");  /* nudge: row base in a2 */
    register RwMatrix *outp asm("$4");  /* nudge: the original builds &out directly in a0 */
    register ModelCentre *view asm("$2");  /* nudge: the original builds the record address in v0 */
    register ModelCentre *base asm("$18");  /* nudge: the original keeps the model base in s2 */
    register RwMatrix *rotp asm("$16");  /* nudge: the original keeps &rot in s0 */
    float a0;
    float a1;
    float a2;
    float a3;
    float a4;
    float a5;
    float a6;
    float a7;
    float a8;
    float a9;
    float a10;
    float a11;
    register float s_pos_x asm("$f16");  /* nudge: keep the scaled pos.x here */
    register float s_pos_y asm("$f15");  /* nudge: keep the scaled pos.y here */
    register float s_pos_z asm("$f14");  /* nudge: keep the scaled pos.z here */
    register float s_right_x asm("$f7");  /* nudge: keep the scaled right.x here */
    register float s_right_y asm("$f12");  /* nudge: keep the scaled right.y here */
    register float s_right_z asm("$f6");  /* nudge: keep the scaled right.z here */
    register float s_up_x asm("$f8");  /* nudge: keep the scaled up.x here */
    register float s_up_y asm("$f9");  /* nudge: keep the scaled up.y here */
    register float s_up_z asm("$f13");  /* nudge: keep the scaled up.z here */
    register float s_at_x asm("$f11");  /* nudge: keep the scaled at.x here */
    register float s_at_y asm("$f17");  /* nudge: keep the scaled at.y here */
    register float s_at_z asm("$f10");  /* nudge: keep the scaled at.z here */
    float s = scale / w->pickup_size;

    matrix_identity(&m);
    base = (ModelCentre *)&model_records[0].centre;
    view = (ModelCentre *)((char *)base + item->model * 0xc0);
    { float nx = -view->centre.x, ny = -view->centre.y, nz = -view->centre.z;
      offset.x = nx; offset.y = ny; offset.z = nz;
      m.pos.x = nx; m.pos.y = ny; m.pos.z = nz; }
    /* The original also evaluates a dead integer division by 360 here: the
     * words keep its division's trap check (li v1,360 / beql / break 7) and
     * no division, so the result was unused (verified from the words). */
    {
        int unused = item->model / 360;
    }
    rotp = &rot;
    matrix_rotation_y(rotp, -0x600);
    rot.pos.x = 0.0f;
    rot.pos.y = 0.0f;
    rot.pos.z = 0.0f;
    matrix_multiply(&scaled, rotp, &m);
    asm("" : "=f"(s_right_x) : "0"(scaled.right.x * s));
    asm("" : "=f"(s_right_y) : "0"(scaled.right.y * s));
    asm("" : "=f"(s_right_z) : "0"(scaled.right.z * s));
    asm("" : "=f"(s_up_x) : "0"(scaled.up.x * s));
    asm("" : "=f"(s_up_y) : "0"(scaled.up.y * s));
    asm("" : "=f"(s_up_z) : "0"(scaled.up.z * s));
    asm("" : "=f"(s_at_x) : "0"(scaled.at.x * s));
    asm("" : "=f"(s_at_y) : "0"(scaled.at.y * s));
    asm("" : "=f"(s_at_z) : "0"(scaled.at.z * s));
    asm("" : "=f"(s_pos_x) : "0"(scaled.pos.x * s + position->x));
    asm("" : "=&f"(s_pos_x) : "0"(s_pos_x));  /* nudge */
    asm("" : "=f"(s_pos_y) : "0"(scaled.pos.y * s + position->y));
    asm("" : "=f"(s_pos_z) : "0"(scaled.pos.z * s + position->z));
    { int model2 = item->model;
      asm("" : "=r"(model2) : "0"(model2), "f"(s_pos_z));  /* nudge: delay the model index until s_pos_z is ready */
      view = (ModelCentre *)((char *)base + model2 * 0xc0);
      { register RwMatrix *ax asm("$3"); ax = (RwMatrix *)((char *)base + 0x50); axis = (RwMatrix *)((char *)ax + model2 * 0xc0); } }
    scaled.right.z = s_right_z;
    scaled.right.x = s_right_x;
    scaled.up.y = s_up_y;
    scaled.at.x = s_at_x;
    scaled.up.x = s_up_x;
    scaled.right.y = s_right_y;
    scaled.up.z = s_up_z;
    scaled.at.y = s_at_y;
    scaled.at.z = s_at_z;
    scaled.pos.x = s_pos_x;
    scaled.pos.y = s_pos_y;
    scaled.pos.z = s_pos_z;
    asm("" : "=r"(up) : "0"(&axis->up));
    asm("" : "=r"(at) : "0"(&axis->at));
    asm("" : "=r"(pp) : "0"(&axis->pos));
    outp = &out;
    a0 = axis->right.x;
    scaled_x.x = a0 * s_right_x;
    scaled_x.y = a0 * s_right_y;
    scaled_x.z = a0 * s_right_z;
    a1 = axis->right.y;
    scaled_y.x = a1 * s_up_x;
    scaled_y.y = a1 * s_up_y;
    scaled_y.z = a1 * s_up_z;
    part.x = scaled_x.x + scaled_y.x;
    part.y = scaled_x.y + scaled_y.y;
    part.z = scaled_x.z + scaled_y.z;
    a2 = axis->right.z;
    scaled_z.x = a2 * s_at_x;
    scaled_z.y = a2 * s_at_y;
    scaled_z.z = a2 * s_at_z;
    sum.x = part.x + scaled_z.x;
    sum.y = part.y + scaled_z.y;
    sum.z = part.z + scaled_z.z;
    out.right.x = sum.x;
    out.right.y = sum.y;
    out.right.z = sum.z;
    a3 = axis->up.x;
    scaled_x.x = a3 * s_right_x;
    scaled_x.y = a3 * s_right_y;
    scaled_x.z = a3 * s_right_z;
    a4 = up->y;
    scaled_y.x = a4 * s_up_x;
    scaled_y.y = a4 * s_up_y;
    scaled_y.z = a4 * s_up_z;
    part.x = scaled_x.x + scaled_y.x;
    part.y = scaled_x.y + scaled_y.y;
    part.z = scaled_x.z + scaled_y.z;
    a5 = up->z;
    scaled_z.x = a5 * s_at_x;
    scaled_z.y = a5 * s_at_y;
    scaled_z.z = a5 * s_at_z;
    sum.x = part.x + scaled_z.x;
    sum.y = part.y + scaled_z.y;
    sum.z = part.z + scaled_z.z;
    out.up.x = sum.x;
    out.up.y = sum.y;
    out.up.z = sum.z;
    a6 = axis->at.x;
    scaled_x.x = a6 * s_right_x;
    scaled_x.y = a6 * s_right_y;
    scaled_x.z = a6 * s_right_z;
    a7 = at->y;
    scaled_y.x = a7 * s_up_x;
    scaled_y.y = a7 * s_up_y;
    scaled_y.z = a7 * s_up_z;
    part.x = scaled_x.x + scaled_y.x;
    part.y = scaled_x.y + scaled_y.y;
    part.z = scaled_x.z + scaled_y.z;
    a8 = at->z;
    scaled_z.x = a8 * s_at_x;
    scaled_z.y = a8 * s_at_y;
    scaled_z.z = a8 * s_at_z;
    sum.x = part.x + scaled_z.x;
    sum.y = part.y + scaled_z.y;
    sum.z = part.z + scaled_z.z;
    out.at.x = sum.x;
    out.at.y = sum.y;
    out.at.z = sum.z;
    a9 = axis->pos.x;
    pos_x.x = a9 * s_right_x;
    pos_x.y = a9 * s_right_y;
    pos_x.z = a9 * s_right_z;
    a10 = pp->y;
    pos_y.x = a10 * s_up_x;
    pos_y.y = a10 * s_up_y;
    pos_y.z = a10 * s_up_z;
    pos_part.x = pos_x.x + pos_y.x;
    pos_part.y = pos_x.y + pos_y.y;
    pos_part.z = pos_x.z + pos_y.z;
    a11 = pp->z;
    pos_z.x = a11 * s_at_x;
    pos_z.y = a11 * s_at_y;
    pos_z.z = a11 * s_at_z;
    pos_sum.x = pos_part.x + pos_z.x;
    pos_sum.y = pos_part.y + pos_z.y;
    pos_sum.z = pos_part.z + pos_z.z;
    pos.x = pos_sum.x + s_pos_x;
    pos.y = pos_sum.y + s_pos_y;
    pos.z = pos_sum.z + s_pos_z;
    out.pos.x = pos.x;
    out.pos.y = pos.y;
    out.pos.z = pos.z;
    RwMatrixUpdate(outp);
    /* nudge: the frame base is rebuilt for the second `&out` (the original builds it
     * again after the update call), which claiming the assembler temporary lost does. */
    asm volatile("" ::: "$1");
    { register int mi asm("$3");  /* nudge */
      register ModelCentre *v2 asm("$3");  /* nudge: the original keeps the tail chain in v1 */
      mi = item->model;
      v2 = (ModelCentre *)((char *)base + mi * 0xc0);
      model_render(&out, v2->clump, 0); }
}
