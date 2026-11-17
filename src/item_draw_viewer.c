/* item_draw_viewer 0x126c48: draws an item in the viewer over scale /
 * its pickup size (+0x180), about the group's box centre, turned a quarter
 * turn about y (-0x600 steps) and moved to `position`, through the group's
 * axis matrix (model record +0x80): the axis matrix times that turned,
 * scaled and moved matrix, then model_render with a zero world switch (so
 * the current world lights it; the port's hud-icon-light.md). The fourth
 * argument is not read (verified from the words; what the callers pass it
 * for is open). The original also stores the negated centre to a second
 * local it never reads: the frame below keeps it (verified from the
 * stores). The arithmetic and the calls are the original's (verified from
 * the words); the role of the axis matrix is the port's reading. */
#include "item.h"
#include "model.h"

typedef struct Row4 { float x, y, z, w; } Row4;   /* a 16-byte row of the original's frame */

void item_draw_viewer(float scale, Actor *item, RwV3d *position, int a3)
{
    Weapon *w = (Weapon *)item;
    ModelRecord *record = &model_records[item->model];
    RwMatrix *axis = (RwMatrix *)record->frame;
    RwMatrix m, rot, scaled, out;
    RwV3d offset;
    Row4 scaled_x, scaled_y, scaled_z, part, sum;
    Row4 pos_x, pos_y, pos_z, pos_part, pos_sum, pos;
    float s = scale / w->pickup_size;

    matrix_identity(&m);
    m.pos.x = -record->centre.x;
    m.pos.y = -record->centre.y;
    m.pos.z = -record->centre.z;
    offset.x = m.pos.x;
    offset.y = m.pos.y;
    offset.z = m.pos.z;
    matrix_rotation_y(&rot, -0x600);
    rot.pos.x = 0.0f;
    rot.pos.y = 0.0f;
    rot.pos.z = 0.0f;
    matrix_multiply(&scaled, &rot, &m);
    scaled.pos.z = scaled.pos.z * s + position->z;
    scaled.pos.x = scaled.pos.x * s + position->x;
    scaled.pos.y = scaled.pos.y * s + position->y;
    scaled.right.x = scaled.right.x * s;
    scaled.right.y = scaled.right.y * s;
    scaled.right.z = scaled.right.z * s;
    scaled.up.x = scaled.up.x * s;
    scaled.up.y = scaled.up.y * s;
    scaled.up.z = scaled.up.z * s;
    scaled.at.x = scaled.at.x * s;
    scaled.at.y = scaled.at.y * s;
    scaled.at.z = scaled.at.z * s;
    scaled_x.x = axis->right.x * scaled.right.x;
    scaled_x.y = axis->right.x * scaled.right.y;
    scaled_x.z = axis->right.x * scaled.right.z;
    scaled_y.x = axis->right.y * scaled.up.x;
    scaled_y.y = axis->right.y * scaled.up.y;
    scaled_y.z = axis->right.y * scaled.up.z;
    part.x = scaled_x.x + scaled_y.x;
    part.y = scaled_x.y + scaled_y.y;
    part.z = scaled_x.z + scaled_y.z;
    scaled_z.x = axis->right.z * scaled.at.x;
    scaled_z.y = axis->right.z * scaled.at.y;
    scaled_z.z = axis->right.z * scaled.at.z;
    sum.x = part.x + scaled_z.x;
    sum.y = part.y + scaled_z.y;
    sum.z = part.z + scaled_z.z;
    out.right.x = sum.x;
    out.right.y = sum.y;
    out.right.z = sum.z;
    scaled_x.x = axis->up.x * scaled.right.x;
    scaled_x.y = axis->up.x * scaled.right.y;
    scaled_x.z = axis->up.x * scaled.right.z;
    scaled_y.x = axis->up.y * scaled.up.x;
    scaled_y.y = axis->up.y * scaled.up.y;
    scaled_y.z = axis->up.y * scaled.up.z;
    part.x = scaled_x.x + scaled_y.x;
    part.y = scaled_x.y + scaled_y.y;
    part.z = scaled_x.z + scaled_y.z;
    scaled_z.x = axis->up.z * scaled.at.x;
    scaled_z.y = axis->up.z * scaled.at.y;
    scaled_z.z = axis->up.z * scaled.at.z;
    sum.x = part.x + scaled_z.x;
    sum.y = part.y + scaled_z.y;
    sum.z = part.z + scaled_z.z;
    out.up.x = sum.x;
    out.up.y = sum.y;
    out.up.z = sum.z;
    scaled_x.x = axis->at.x * scaled.right.x;
    scaled_x.y = axis->at.x * scaled.right.y;
    scaled_x.z = axis->at.x * scaled.right.z;
    scaled_y.x = axis->at.y * scaled.up.x;
    scaled_y.y = axis->at.y * scaled.up.y;
    scaled_y.z = axis->at.y * scaled.up.z;
    part.x = scaled_x.x + scaled_y.x;
    part.y = scaled_x.y + scaled_y.y;
    part.z = scaled_x.z + scaled_y.z;
    scaled_z.x = axis->at.z * scaled.at.x;
    scaled_z.y = axis->at.z * scaled.at.y;
    scaled_z.z = axis->at.z * scaled.at.z;
    sum.x = part.x + scaled_z.x;
    sum.y = part.y + scaled_z.y;
    sum.z = part.z + scaled_z.z;
    out.at.x = sum.x;
    out.at.y = sum.y;
    out.at.z = sum.z;
    pos_x.x = axis->pos.x * scaled.right.x;
    pos_x.y = axis->pos.x * scaled.right.y;
    pos_x.z = axis->pos.x * scaled.right.z;
    pos_y.x = axis->pos.y * scaled.up.x;
    pos_y.y = axis->pos.y * scaled.up.y;
    pos_y.z = axis->pos.y * scaled.up.z;
    pos_part.x = pos_x.x + pos_y.x;
    pos_part.y = pos_x.y + pos_y.y;
    pos_part.z = pos_x.z + pos_y.z;
    pos_z.x = axis->pos.z * scaled.at.x;
    pos_z.y = axis->pos.z * scaled.at.y;
    pos_z.z = axis->pos.z * scaled.at.z;
    pos_sum.x = pos_part.x + pos_z.x;
    pos_sum.y = pos_part.y + pos_z.y;
    pos_sum.z = pos_part.z + pos_z.z;
    pos.x = pos_sum.x + scaled.pos.x;
    pos.y = pos_sum.y + scaled.pos.y;
    pos.z = pos_sum.z + scaled.pos.z;
    out.pos.x = pos.x;
    out.pos.y = pos.y;
    out.pos.z = pos.z;
    RwMatrixUpdate(&out);
    model_render(&out, record->clump, 0);
}
