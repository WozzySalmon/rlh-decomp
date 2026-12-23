/* screen22_draw 0x1667c0: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since the player's place
 * on the map is one inline helper around automap_to_map, the matrices are reset by RenderWare's identity macro, and
 * the vectors go through inline helpers).
 * Draws the automap page's map: the floor's model at the automap's scale, its pan and depth 0.1; then the player's
 * arrow (model group 402) at 0.1, turned to his facing, at his position on the map; the locks and the labels; and,
 * through the full-screen overlay camera, the legend. With the automap closed, or with no model for the floor in
 * view, the states that have it show "Location unknown." at (75, 200) instead (the port's automap-rules.md item 1;
 * the string offsets verified in the disassembly, the text from the port's findings). */
#include "automap.h"
#include "ui_draw.h"
#include "model.h"
#include "joint_pose.h"
#include "gameplay.h"

/* RenderWare's RwMatrixSetIdentity macro, as its headers write it (inferred: automap_to_map has the same words). */
#define MATRIX_SET_IDENTITY(m) \
    do { \
        (m)->right.x = (m)->up.y = (m)->at.z = 1.0f; \
        (m)->right.y = (m)->right.z = (m)->up.x = 0.0f; \
        (m)->up.z = (m)->at.x = (m)->at.y = 0.0f; \
        (m)->pos.x = (m)->pos.y = (m)->pos.z = 0.0f; \
        (m)->flags |= 0x20003; \
    } while (0)

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ ModelRecord *model_record(int group)
{
    return &model_records[group];
}

/* Where the actor is on the map. */
static __inline__ void actor_on_map(RwV3d *position, Actor *actor)
{
    copy_vec3(position, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
    automap_to_map(position);
}

void screen22_draw(void)
{
    if (automap_floor_table.opened && model_record(automap_floor_table.floor_index + 522)->clump != 0) {
        RwMatrix view;
        RwV3d scale;
        RwV3d shift;
        int rect[4];
        RwMatrix arrow;
        RwV3d position;
        float angle;

        scale.z = scale.y = scale.x = automap_floor_table.scale;
        MATRIX_SET_IDENTITY(&view);
        RwMatrixScale(&view, &scale, 2);
        shift.x = automap_floor_table.pan_x * automap_floor_table.scale;
        shift.y = automap_floor_table.pan_y * automap_floor_table.scale;
        shift.z = -0.1f;
        RwMatrixTranslate(&view, &shift, 2);
        rect[0] = 16;
        rect[1] = 53;
        rect[3] = 278;
        rect[2] = 295;
        RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
        ui_camera_begin((int)rect, 0, 0, 0, 1);
        model_render(&view, model_record(automap_floor_table.floor_index + 522)->clump, 1);

        actor_on_map(&position, controlled_actor);

        scale.z = scale.y = scale.x = 0.1f;
        MATRIX_SET_IDENTITY(&arrow);
        RwMatrixScale(&arrow, &scale, 2);
        {
            RwV3d v;
            RwV3d axis;
            RwV3d flat;
            RwV3d north;
            RwV3d from;
            RwV3d to;

            v.x = 1.0f;
            v.y = 0.0f;
            v.z = 0.0f;
            RwMatrixRotate(&arrow, &v, 90.0f, 2);
            if (controlled_actor->attach)
                copy_vec3(&axis, &((RwMatrix *)path_point_position(controlled_actor->attach))->at);
            else
                copy_vec3(&axis, &controlled_actor->forward);
            flat.x = axis.x;
            flat.y = axis.z;
            flat.z = 0.0f;
            north.x = 0.0f;
            north.y = -1.0f;
            north.z = 0.0f;
            copy_vec3(&from, &flat);
            copy_vec3(&to, &north);
            angle = vec3_angle_between(&from, &to) * 180.0 / 3.1415927410125732;
            if (flat.x < 0.0f)
                angle = -angle;
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = -1.0f;
            RwMatrixRotate(&arrow, &v, angle, 2);
        }
        shift.x = automap_floor_table.pan_x * automap_floor_table.scale - position.x * automap_floor_table.scale;
        shift.y = automap_floor_table.pan_y * automap_floor_table.scale - position.z * automap_floor_table.scale;
        shift.z = -0.1f;
        RwMatrixTranslate(&arrow, &shift, 2);
        model_render(&arrow, model_records[402].clump, 1);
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
