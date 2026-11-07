/* effect_set_matrix 0x17d910: sets a live effect's matrix (w column 0, 0, 0, 1), keeping the position of the update before; when the position moved, asks for the world section it is in. 0, or 2 for a dead handle. */
#include "effect.h"
#include "path.h"

int effect_set_matrix(int handle, RwMatrix *matrix)
{
    EffectInstance *e = effect_ptr_from_handle(handle);
    RwV3d point;
    int i, section;

    if (e == 0)
        return 2;
    if (e->flags & EFFECT_PREV_VALID) {
        for (i = 0; i < 4; i++)
            e->prev_pos[i] = e->matrix[12 + i];
    }
    e->matrix[0] = matrix->right.x;
    e->matrix[1] = matrix->right.y;
    e->matrix[2] = matrix->right.z;
    e->matrix[3] = 0.0f;
    e->matrix[4] = matrix->up.x;
    e->matrix[5] = matrix->up.y;
    e->matrix[6] = matrix->up.z;
    e->matrix[7] = 0.0f;
    e->matrix[8] = matrix->at.x;
    e->matrix[9] = matrix->at.y;
    e->matrix[10] = matrix->at.z;
    e->matrix[11] = 0.0f;
    e->matrix[12] = matrix->pos.x;
    e->matrix[13] = matrix->pos.y;
    e->matrix[14] = matrix->pos.z;
    e->matrix[15] = 1.0f;
    if (e->prev_pos[0] != e->matrix[12] || e->prev_pos[1] != e->matrix[13] || e->prev_pos[2] != e->matrix[14]) {
        point.x = e->matrix[12];
        point.y = e->matrix[13];
        point.z = e->matrix[14];
        section = world_section_at_fn(&point, e->section);
        if (section != -1)
            e->section = section;
    }
    if (!(e->flags & EFFECT_PREV_VALID)) {
        for (i = 0; i < 4; i++)
            e->prev_pos[i] = e->matrix[12 + i];
        e->flags |= EFFECT_PREV_VALID;
    }
    return 0;
}
