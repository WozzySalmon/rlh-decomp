/* automap_locks_draw 0x166e58: draws the lock marker model (model group 364) at each position in the list: the
 * position is shifted by 256 on x and z, z negated, moved by the floor object's frame, turned half a turn about x
 * and then about y, and put on the screen by the automap's scale and pan. */
#include "automap.h"
#include "ui_draw.h"

void automap_locks_draw(AutomapList *list)
{
    RwMatrix place;
    AutomapNode *node;

    if (list == 0)
        return;
    matrix_identity(&place);
    place.right.x = 0.11f;
    place.up.y = 0.11f;
    place.at.z = 0.11f;
    for (node = list->head; node != 0; node = node->next) {
        RwV3d *saved = node->data;
        RwV3d position;
        RwMatrix *frame_matrix = &((RwFrame *)automap_floor->object->frame)->modelling;

        position = *saved;
        if (frame_matrix != 0) {
            RwMatrix *turn;
            RwV3d v;
            RwV3d axis;

            position.z -= 256.0f;
            position.x -= 256.0f;
            position.z = 0.0f - position.z;
            position.x -= frame_matrix->pos.x;
            position.z -= frame_matrix->pos.y;
            turn = RwMatrixCreate();
            turn->right.x = 1.0f;
            turn->at.z = 1.0f;
            turn->up.y = 1.0f;
            turn->right.y = 0.0f;
            turn->right.z = 0.0f;
            turn->up.x = 0.0f;
            turn->up.z = 0.0f;
            turn->at.x = 0.0f;
            turn->at.y = 0.0f;
            turn->pos.x = 0.0f;
            turn->pos.y = 0.0f;
            turn->pos.z = 0.0f;
            turn->flags |= 0x20003;
            v = position;
            axis.x = 1.0f;
            axis.y = 0.0f;
            axis.z = 0.0f;
            RwMatrixRotate(turn, &axis, 180.0f, 2);
            axis.x = 0.0f;
            axis.y = 1.0f;
            RwMatrixRotate(turn, &axis, 180.0f, 0);
            RwV3dTransformVectors(&v, &v, 1, turn);
            RwMatrixDestroy(turn);
            position = v;
        }
        place.pos.x = automap_pan_x * automap_scale - position.x * automap_scale;
        place.pos.y = automap_pan_y * automap_scale - position.z * automap_scale;
        place.pos.z = -0.1f;
        ui_model_render(&place, MODEL_CLUMP(364), 1);
    }
}
