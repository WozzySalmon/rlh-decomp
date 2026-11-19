/* item_draw_viewer 0x126c48: byte for byte the original's (match_check.py: MATCH, 2026-11-19). Draws an item in
 * the viewer over scale / its pickup size (+0x180), about the group's box centre, turned a quarter turn about y
 * (-270 degrees, -0x600 steps) and moved to `position`, through the group's axis matrix (model record +0x80): the
 * axis matrix times that turned, scaled and moved matrix, then model_render with a zero world switch (so the
 * current world lights it; the port's hud-icon-light.md). The fourth argument is not read (verified from the
 * words; what the callers pass it for is open). The original also stores the negated centre to a second local it
 * never reads (offset; verified from the stores). The arithmetic and the calls are the original's (verified from
 * the words); the role of the axis matrix is the port's reading.
 *
 * What the original's shape needed (each verified by match_check):
 * - the model record re-indexed at each use, the centre through a pointer (the original's one base, 0x3650f0);
 * - the negated centre stored to offset first, then copied to the matrix position;
 * - the angle as -270 * 2048 / a variable 360 in its own block: the original keeps the divide-by-zero trap of a
 *   division the compiler then folds (li 360 and beqzl / break 7);
 * - the rows scaled before the position row;
 * - the product by small vector helpers (each step a stack temporary, as in actor_joint_world_matrix), with
 *   RwMatrixUpdate inside the helper: called with the helper's pointer, the matrix address is not kept across the
 *   call for model_render. */
#include "item.h"
#include "model.h"

static __inline__ void v3_copy(RwV3d *o, RwV3d *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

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

/* o = v turned by m: x times the right row of m plus y times its up row plus z times its at row. */
static __inline__ void v3_rotate(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum2, sum1, a, b, c;

    v3_scale(&a, &m->right, v->x);
    v3_scale(&b, &m->up, v->y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &m->at, v->z);
    v3_add(&sum2, &sum1, &c);
    v3_copy(o, &sum2);
}

/* o = v turned by m, plus the position of m. */
static __inline__ void v3_transform(RwV3d *o, RwV3d *v, RwMatrix *m)
{
    RwV3d sum3, sum2, sum1, a, b, c;

    v3_scale(&a, &m->right, v->x);
    v3_scale(&b, &m->up, v->y);
    v3_add(&sum1, &a, &b);
    v3_scale(&c, &m->at, v->z);
    v3_add(&sum2, &sum1, &c);
    v3_add(&sum3, &sum2, &m->pos);
    v3_copy(o, &sum3);
}

/* r = the rows of a through b: three turned rows and the moved position row, then RwMatrixUpdate on r. */
static __inline__ void pose_compose_update(RwMatrix *r, RwMatrix *a, RwMatrix *b)
{
    v3_rotate(&r->right, &a->right, b);
    v3_rotate(&r->up, &a->up, b);
    v3_rotate(&r->at, &a->at, b);
    v3_transform(&r->pos, &a->pos, b);
    RwMatrixUpdate(r);
}

void item_draw_viewer(float scale, Actor *item, RwV3d *position, int a3)
{
    float s = scale / ((Weapon *)item)->pickup_size;
    RwMatrix m, rot, scaled;
    RwV3d offset;              /* the negated centre, stored and never read (verified) */
    RwMatrix out;
    RwV3d *centre;

    matrix_identity(&m);
    centre = &model_records[item->model].centre;
    offset.x = -centre->x;
    offset.y = -centre->y;
    offset.z = -centre->z;
    m.pos.x = offset.x;
    m.pos.y = offset.y;
    m.pos.z = offset.z;
    {
        int degrees = 360;   /* a variable in the original (verified: its divide-by-zero trap) */

        matrix_rotation_y(&rot, -270 * 2048 / degrees);
    }
    rot.pos.x = 0.0f;
    rot.pos.y = 0.0f;
    rot.pos.z = 0.0f;
    matrix_multiply(&scaled, &rot, &m);
    scaled.right.x = scaled.right.x * s;
    scaled.right.y = scaled.right.y * s;
    scaled.right.z = scaled.right.z * s;
    scaled.up.x = scaled.up.x * s;
    scaled.up.y = scaled.up.y * s;
    scaled.up.z = scaled.up.z * s;
    scaled.at.x = scaled.at.x * s;
    scaled.at.y = scaled.at.y * s;
    scaled.at.z = scaled.at.z * s;
    scaled.pos.x = scaled.pos.x * s + position->x;
    scaled.pos.y = scaled.pos.y * s + position->y;
    scaled.pos.z = scaled.pos.z * s + position->z;
    pose_compose_update(&out, (RwMatrix *)model_records[item->model].frame, &scaled);
    model_render(&out, model_records[item->model].clump, 0);
}
