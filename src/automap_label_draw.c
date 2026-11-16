/* automap_label_draw 0x167168: draws one automap label at a map position (rewritten in place into the screen
 * position): the position is shifted by 256 on x and z, z negated, moved by the floor object's frame and turned
 * half a turn about x and then y, then put through the map's scale and pan and the game view's matrix to a
 * frame-buffer x and y for the text. */
#include "automap.h"
#include "text.h"
#include "camera.h"

void automap_label_draw(char *text, RwV3d *position)
{
    RwCamera *camera = game_view;
    RwFrame *frame = automap_floor->object->frame;
    float x, z;
    int raster_width = ((RwRaster *)camera->raster)->width;
    int raster_height = ((RwRaster *)camera->raster)->height;
    RwMatrix *frame_matrix = &frame->modelling;
    RwMatrix view;
    RwV3d in;
    RwV3d out;
    float scale;

    x = position->x;
    z = position->z;
    if (frame_matrix != 0) {
        RwMatrix *turn;
        RwV3d axis;
        RwV3d v;

        position->z = z - 256.0f;
        position->x = x - 256.0f;
        position->z = 0.0f - position->z;
        position->x = position->x - frame_matrix->pos.x;
        position->z = position->z - frame_matrix->pos.y;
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
        v = *position;
        axis.x = 1.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        RwMatrixRotate(turn, &axis, 180.0f, 2);
        axis.x = 0.0f;
        axis.y = 1.0f;
        RwMatrixRotate(turn, &axis, 180.0f, 0);
        RwV3dTransformVectors(&v, &v, 1, turn);
        RwMatrixDestroy(turn);
        *position = v;
        x = v.x;
        z = v.z;
    }
    camera = game_view;
    scale = automap_scale * 10.0f;
    view = camera->view_matrix;
    in.z = 0.0f;
    in.y = scale * (automap_pan_y - z);
    in.x = scale * (automap_pan_x - x);
    RwV3dTransformPoints(&out, &in, 1, &view);
    out.x = (out.x + 0.5f) * (float)raster_width / 0.8f;
    out.y = (out.y + 0.5f) * (float)raster_height;
    text_from_fb_x((short)(int)out.x, (short)(int)out.y);
    text_layout(text, 0, 0, 0, 0, 1.0f);
}
