/* menu_view_init 0x175a60, compiler-generated start-up function (inferred).
 * Verified by match_check.py, 132 words and 7 addresses. Construct the zero vector
 * before setting clump and playing, then copy it to root_pos. This gives the shared
 * 1 register a2 and the root position's address a3. The precise original types are open. */
#define BUILT_AS_CXX
#define STATIC_INIT menu_view_init
#define MENU_CONSTRUCTORS
#include "ui_draw.h"
#include "ingame_menu.h"

static inline void copy_origin(RwV3d *out, const RwV3d *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

inline MenuViewState::MenuViewState()
{
    RwV3d zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;

    clump = 0;
    playing = 1;
    copy_origin(&root_pos, &zero);
    group = (ModelGroupId)256;
    clip = 167;
    frame = 0;
    root_frame = 0;
    rate = 1.0f;
    upper_playing = 0;
    blend_weight = 0.0f;
    upper_clip = 0;
    instance = 0;
    root_scale = 1.0f;
    mode = ANIM_LOOP_FLAG;
    interp = 0;
    record = 0;
    upper_record = 0;
}

MenuViewState menu_view_state;
HudModel hud_models[110];
MenuModelRow menu_automap_models[6];
MenuModelRow menu_tab_models[1];
MenuTextRow menu_quick_slot_texts[1];
MenuTextRow menu_tab_texts[1];
MenuTextRow menu_automap_texts[6];
MenuCamera ui_saved_camera;
