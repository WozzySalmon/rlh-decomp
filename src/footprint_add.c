/* footprint_add 0x1b26e0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the permuter's
 * pos.x/pos.z copies and pins on the two products).
 * Adds one footprint to a trail: at the creature's foot joint (0x400, or 0x436 when `data` is nonzero) it fills
 * the next print's six vertices (two triangles) with the foot's position and orientation, the colour scaled by
 * the trail's wetness and the texture half for the foot, records the print's strength and advances the trail's
 * cursor (inferred: function-notes; the vertex expressions are verified from the words, the roles inferred).
 *
 * The prints are six 36-byte vertex records through one running vertex index (verified: `mult index,36` and the
 * `+1` after each call). The original passes the colour as a 4-byte struct copied to a temporary before every
 * call (verified: lwl/lwr/swl/swr of sp+80 to sp+96; a plain `colour` argument emits only the lw).
 * The quad's axes are the foot matrix's right row: its x (+0) and z (+8) words, the x read once and the z read
 * once (verified: lwc1 0(sp) and lwc1 8(sp); the print runs along (right.z, -right.x) and (right.x, right.z)).
 * $f5, $f6, $f23 and $f26 are the original's registers for rz, rx, z0 and back (verified from the words); this
 * compiler puts them elsewhere in every source order tried, so those four live in pins. The two products
 * rx*back and rz*back sit in $f0/$f1 (the originals' temporaries, verified from the words), also pinned. The
 * first print's x and z are read through copies of pos.x and pos.z that x1 shares (the permuter's finding). */
#include "footprint.h"
#include "attach.h"

void footprint_add(Actor *creature, FootprintTrail *trail, int data)
{
    RwMatrix matrix;
    float pos_z_copy;           /* copies of pos.z and pos.x: the first print and x1 read these */
    RwV3d pos;
    FootprintColour colour;     /* b, g, r, a, scaled by the trail's wetness */
    FootprintColour quad;       /* the copy the six calls pass (the original copies it to a temporary each time) */
    int cursor;
    float pos_x_copy;
    int n;                      /* the next print's first vertex, in vertices */
    float forward;              /* the print's extent along the foot's right axis */
    register float back asm("$f26");   /* ... and the other way */
    float u0;
    register float rz asm("$f5");   /* the foot matrix's right axis (x = $f6, z = $f5; read once) */
    register float rx asm("$f6");
    register float z0 asm("$f23");
    float x0, x1, z1;
    float x2, z2;               /* the far corner: the x0/z0 corner plus the back step */
    float wetness;
    register float rzb asm("$f1");   /* nudge: the original's products sit in $f1/$f0, not on the dead rz/rx; no call between set and use */
    register float rxb asm("$f0");

    if (trail == 0)
        return;
    if (trail->field_1bb0 == 0)
        return;
    if (trail->in_use == 0)
        return;
    cursor = trail->field_1b9c;
    if (data == 0) {
        actor_joint_world_matrix(creature, 1024, &matrix);
        actor_joint_world_position(creature, 1024, &pos);
    } else {
        actor_joint_world_matrix(creature, 1078, &matrix);
        actor_joint_world_position(creature, 1078, &pos);
    }
    pos.y = pos.y + 0.01f;
    trail->age[cursor] = trail->wetness;
    n = cursor * 6;
    rz = matrix.right.z;
    rx = matrix.right.x;
    if (creature->kind == 5) {
        forward = 0.157f;
        back = -0.335f;
    } else if (creature->type == 3) {
        forward = 0.224f;
        back = -0.713f;
    } else if (creature->type == 0x1a) {
        forward = 0.242f;
        back = -0.77f;
    } else if (creature->type == 0x19) {
        forward = 0.468f;
        back = -0.767f;
    }
    u0 = 0.5f;
    if (data != 0)
        u0 = 0.0f;
    wetness = trail->wetness;
    colour.r = trail->colour_r * wetness;
    colour.g = trail->colour_g * wetness;
    colour.b = trail->colour_b * wetness;
    colour.a = trail->colour_a * wetness;
    x0 = pos.x + rz * forward;
    z0 = pos.z - rx * forward;
    pos_x_copy = pos.x;
    pos_z_copy = pos.z;
    rxb = rx * back;
    rzb = rz * back;
    x1 = pos_x_copy + rxb;
    z1 = pos.z + rzb;
    z2 = z0 + rzb;
    x2 = x0 + rxb;
    quad = colour;
    footprint_set_quad(&((FootprintVertex *)trail->prints)[n++], quad, u0 + 0.0f, 0.0f, pos_x_copy, pos.y, pos_z_copy);
    quad = colour;
    footprint_set_quad(&((FootprintVertex *)trail->prints)[n++], quad, u0 + 0.5f, 0.0f, x0, pos.y, z0);
    quad = colour;
    footprint_set_quad(&((FootprintVertex *)trail->prints)[n++], quad, u0 + 0.0f, 1.0f, x1, pos.y, z1);
    quad = colour;
    footprint_set_quad(&((FootprintVertex *)trail->prints)[n++], quad, u0 + 0.5f, 0.0f, x0, pos.y, z0);
    quad = colour;
    footprint_set_quad(&((FootprintVertex *)trail->prints)[n++], quad, u0 + 0.5f, 1.0f, x2, pos.y, z2);
    quad = colour;
    footprint_set_quad(&((FootprintVertex *)trail->prints)[n], quad, u0 + 0.0f, 1.0f, x1, pos.y, z1);
    trail->field_1b9c = cursor > 30 ? 0 : cursor + 1;
    if (trail->field_1ba0 < 31)
        trail->field_1ba0 = trail->field_1ba0 + 1;
}
