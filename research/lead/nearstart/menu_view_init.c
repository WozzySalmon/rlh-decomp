/* menu_view_init 0x175a60: a near match, not in src/ (2026-12-24): 6 words, two registers swapped (a2 and a3) in the first
 * constructor; every other word is the original's.
 *
 * Nobody wrote this function (verified: only the C++ start-up table at 0x3f4ae4 points at it). It is what the compiler makes
 * to construct the menu file's global objects before main, as for strings_table_init.c, and its odd loops are GCC's own for
 * arrays of objects: 110 of a type whose constructor is empty, 6 x 20 and 1 x 20 of one with a vector member (that is what
 * gives those two loops their shape), then the text lists, 1 x 18, 1 x 18 and 6 x 18, and last a camera, whose constructor is
 * camera_reset_menu. The arrays lie one after another in memory in this order (verified: their addresses).
 * It needs real constructors, so it can't be C: whether src/ may hold that is the owner's to say.
 *
 * Left: in MenuViewState's constructor the 1 gets a3 and the origin's address a2, the other way round in the original: the
 * original's compiler saw the 1 live a little shorter, or the address a little longer. The order of the assignments below
 * gives the original's order of stores exactly; `clip` is a pointer or an enum there (either gives it, an int doesn't). */
#include "rlh.h"

#define BUILT_AS_CXX
#define STATIC_INIT menu_view_init

struct Vec {
    float x, y, z;

    Vec() {}
    Vec(float a, float b, float c) { x = a; y = b; z = c; }
    Vec &operator=(const Vec &v) { x = v.x; y = v.y; z = v.z; return *this; }
};

/* One of 110 (role open): 208 bytes, if the array ends where menu_screen_up starts (inferred). */
struct MenuSlot { int unknown_00[52]; MenuSlot() {} };
/* A page's model, 224 bytes (ui_draw.h: MenuPageModel); where the vector stands is open. */
struct PageModel { int unknown_00[4]; Vec position; int unknown_1c[49]; };
struct PageText { char *text; int x, y; PageText() { text = 0; x = 0; y = 0; } };
struct Camera { int unknown_00[4]; Camera(); };

extern "C" void camera_reset_menu(Camera *camera);
inline Camera::Camera() { camera_reset_menu(this); }

/* The menu's state (ingame_menu.h: MenuViewState). */
struct MenuState {
    char *clip; int zero_04, zero_08, zero_0c; int mode; int one_14, one_18; int zero_1c, zero_20, zero_24;
    int unknown_28[2]; Vec origin; int unknown_3c; float zero_40; int unknown_44; float scale_48, scale_4c;
    int zero_50, zero_54; int unknown_58[2]; int zero_60;

    MenuState()
    {
        origin = Vec(0.0f, 0.0f, 0.0f);
        zero_04 = 0;
        one_14 = 1;
        clip = (char *)256;
        mode = 167;
        zero_1c = 0;
        zero_24 = 0;
        scale_48 = 1.0f;
        zero_54 = 0;
        zero_40 = 0.0f;
        zero_50 = 0;
        zero_08 = 0;
        scale_4c = 1.0f;
        one_18 = 1;
        zero_0c = 0;
        zero_20 = 0;
        zero_60 = 0;
    }
};

extern MenuState menu_view_state AT(0x2e1b30);
extern MenuSlot menu_slots[110] AT(0x2e1c00);
extern PageModel menu_automap_models[6][20] AT(0x2e75c0);
extern PageModel menu_tab_models[1][20] AT(0x2edec0);
extern PageText menu_quick_slot_texts[1][18] AT(0x2ef040);
extern PageText menu_tab_texts[1][18] AT(0x2ef118);
extern PageText menu_automap_texts[6][18] AT(0x2ef1f0);
extern Camera ui_saved_camera AT(0x2ef870);

MenuState menu_view_state;
MenuSlot menu_slots[110];
PageModel menu_automap_models[6][20];
PageModel menu_tab_models[1][20];
PageText menu_quick_slot_texts[1][18];
PageText menu_tab_texts[1][18];
PageText menu_automap_texts[6][18];
Camera ui_saved_camera;
