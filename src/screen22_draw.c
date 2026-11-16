/* screen22_draw 0x1667c0: draws the automap page's map: the floor's model at the automap's scale, its pan and
 * depth 0.1;
 * then the player's arrow (model group 402) at 0.1, turned to his facing, at his position on the map; the locks and the
 * labels; and, through the full-screen overlay camera, the legend. With the automap closed, or with no model for the
 * floor in view, the states that have it show "Location unknown." at (75, 200) instead (the port's automap-rules.md
 * item 1; the string offsets verified in the disassembly, the text from the port's findings). */
#include "automap.h"
#include "ui_draw.h"
#include "model.h"
#include "joint_pose.h"
#include "gameplay.h"

void screen22_draw(void)
{
    if (automap_floor_table.opened && MODEL_CLUMP(automap_floor_table.floor_index + 522) != 0) {
        RwMatrix view;
        RwV3d scale;
        RwV3d shift;
        int rect[4];
        Actor *actor;
        RwV3d *at;
        RwMatrix *frame;
        RwMatrix arrow;
        RwV3d position;
        RwV3d v;
        RwV3d axis;
        RwV3d flat;
        RwV3d north;
        RwV3d from;
        RwV3d to;
        float angle;

        scale.x = scale.y = scale.z = automap_floor_table.scale;
        view.right.x = 1.0f;
        view.at.z = 1.0f;
        view.up.y = 1.0f;
        view.right.y = view.right.z = view.up.x = 0.0f;
        view.up.z = view.at.x = view.at.y = 0.0f;
        view.pos.x = view.pos.y = view.pos.z = 0.0f;
        view.flags |= 0x20003;
        RwMatrixScale(&view, &scale, 2);
        shift.x = automap_floor_table.pan_x * automap_floor_table.scale;
        shift.y = automap_floor_table.pan_y * automap_floor_table.scale;
        shift.z = -0.1f;
        RwMatrixTranslate(&view, &shift, 2);
        rect[0] = 16;
        rect[1] = 53;
        rect[2] = 295;
        rect[3] = 278;
        RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
        ui_camera_begin((int)rect, 0, 0, 0, 1);
        model_render(&view, MODEL_CLUMP(automap_floor_table.floor_index + 522), 1);

        actor = controlled_actor;
        if (actor->attach != 0)
            at = actor_target_position(actor->attach);
        else
            at = &actor->pos;
        position.x = at->x;
        position.y = at->y;
        position.z = at->z;
        frame = &((RwFrame *)automap_floor_table.floor->object->frame)->modelling;
        if (frame != 0) {
            RwMatrix *turn;

            position.z -= 256.0f;
            position.x -= 256.0f;
            position.z = 0.0f - position.z;
            position.x -= frame->pos.x;
            position.z -= frame->pos.y;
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
            v.x = position.x;
            v.y = position.y;
            v.z = position.z;
            axis.x = 1.0f;
            axis.y = 0.0f;
            axis.z = 0.0f;
            RwMatrixRotate(turn, &axis, 180.0f, 2);
            axis.x = 0.0f;
            axis.y = 1.0f;
            RwMatrixRotate(turn, &axis, 180.0f, 0);
            RwV3dTransformVectors(&v, &v, 1, turn);
            RwMatrixDestroy(turn);
            position.x = v.x;
            position.y = v.y;
            position.z = v.z;
        }
        scale.x = scale.y = scale.z = 0.1f;
        arrow.right.x = 1.0f;
        arrow.at.z = 1.0f;
        arrow.up.y = 1.0f;
        arrow.right.y = arrow.right.z = arrow.up.x = 0.0f;
        arrow.up.z = arrow.at.x = arrow.at.y = 0.0f;
        arrow.pos.x = arrow.pos.y = arrow.pos.z = 0.0f;
        arrow.flags |= 0x20003;
        RwMatrixScale(&arrow, &scale, 2);
        v.x = 1.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        RwMatrixRotate(&arrow, &v, 90.0f, 2);
        if (controlled_actor->attach != 0)
            at = (RwV3d *)((char *)path_point_position(controlled_actor->attach) + 0x20);
        else
            at = &controlled_actor->forward;
        axis.x = at->x;
        axis.y = at->y;
        axis.z = at->z;
        flat.x = axis.x;
        flat.y = axis.z;
        flat.z = 0;
        north.x = 0;
        north.y = -1.0f;
        north.z = 0;
        from.x = flat.x;
        from.y = flat.y;
        from.z = flat.z;
        to.x = north.x;
        to.y = north.y;
        to.z = north.z;
        angle = vec3_angle_between(&from, &to) * 180.0 / 3.1415927f;
        if (flat.x < 0.0f)
            angle = -angle;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = -1.0f;
        RwMatrixRotate(&arrow, &v, angle, 2);
        shift.x = automap_floor_table.pan_x * automap_floor_table.scale
                  - position.x * automap_floor_table.scale;
        shift.y = automap_floor_table.pan_y * automap_floor_table.scale
                  - position.z * automap_floor_table.scale;
        shift.z = -0.1f;
        RwMatrixTranslate(&arrow, &shift, 2);
        model_render(&arrow, MODEL_CLUMP(402), 1);
        automap_locks_draw(automap_floor_table.floor->section->locks);
        automap_labels_draw(automap_floor_table.floor->section->labels);
        hud_end();
        ui_camera_begin(0, 0, 0, 1, 1);
        automap_legend_draw(automap_floor_table.floor->section->legend);
        hud_end();
        return;
    }
    switch (game_state) {
    case 0x43:
    case 0x44:
        ui_camera_begin(0, 0, 0, 1, 1);
        font_current = 0;
        text_from_fb_x(75, 200);
        text_layout(strings_res + 0x6e6c, 0, 0, 0, 0, 1.0f);
        hud_end();
        break;
    case 0x22:
    case 0x45:
    case 0x46:
        ui_camera_begin(0, 0, 0, 1, 1);
        font_current = 0;
        text_from_fb_x(75, 200);
        text_layout(strings_res + 0x6e7e, 0, 0, 0, 0, 1.0f);
        hud_end();
        break;
    }
}
