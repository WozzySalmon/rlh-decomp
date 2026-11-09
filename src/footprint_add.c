/* footprint_add 0x1b26e0: UNCHECKED (match_check.py: NO MATCH, 279 words differ, ours 249 words, original 285; first translation, 3 runs: the
 * original copies the colour local to an argument temporary before each of the six calls (lwl/lwr/swl/swr to sp+96) and
 * schedules the float arithmetic in another order, with a running vertex index). Adds one footprint to a trail: at the creature's foot joint (0x400, or 0x436 when `data`
 * is nonzero) it fills the next print's six vertices (two triangles) with the foot's position and orientation,
 * the colour scaled by the trail's wetness and the texture half for the foot, records the print's strength and
 * advances the trail's cursor (inferred: function-notes; the vertex expressions are verified from the words, the
 * roles inferred). */
#include "footprint.h"
#include "attach.h"

void footprint_add(Actor *creature, FootprintTrail *trail, int data)
{
    RwMatrix matrix;
    RwV3d pos;
    unsigned char colour[4];     /* b, g, r, a (passed to footprint_set_quad as a FootprintColour) */
    int cursor;
    int base;
    float forward;          /* the print's extent along the foot's right axis */
    float back;             /* ... and the other way */
    float u0;
    float u1;
    float x0, z0, x1, z1;
    float wetness;
    FootprintVertex *vertices;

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
    base = cursor * 6;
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
    colour[2] = trail->colour_r * wetness;
    colour[1] = trail->colour_g * wetness;
    colour[0] = trail->colour_b * wetness;
    colour[3] = trail->colour_a * wetness;
    x0 = pos.x + matrix.at.x * forward;
    z0 = pos.z - matrix.right.x * forward;
    u1 = u0 + 0.5f;
    x1 = pos.x + matrix.right.x * back;
    z1 = pos.z + matrix.at.x * back;
    vertices = (FootprintVertex *)((char *)trail + 0x9c);
    footprint_set_quad(&vertices[base], *(FootprintColour *)colour, u0 + 0.0f, 0.0f, pos.x, pos.y, pos.z);
    footprint_set_quad(&vertices[base + 1], *(FootprintColour *)colour, u1, 0.0f, x0, pos.y, z0);
    footprint_set_quad(&vertices[base + 2], *(FootprintColour *)colour, u0 + 0.0f, 1.0f, x1, pos.y, z1);
    footprint_set_quad(&vertices[base + 3], *(FootprintColour *)colour, u1, 0.0f, x0, pos.y, z0);
    footprint_set_quad(&vertices[base + 4], *(FootprintColour *)colour, u1, 1.0f, x0 + matrix.right.x * back, pos.y, z0 + matrix.at.x * back);
    footprint_set_quad(&vertices[base + 5], *(FootprintColour *)colour, u0 + 0.0f, 1.0f, x1, pos.y, z1);
    trail->field_1b9c = cursor > 30 ? 0 : cursor + 1;
    if (trail->field_1ba0 < 31)
        trail->field_1ba0 = trail->field_1ba0 + 1;
}
