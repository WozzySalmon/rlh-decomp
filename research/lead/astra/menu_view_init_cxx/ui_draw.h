/* ui_draw.h: what the front end's and the HUD's draw routines call: the text
 * pen and layout, the interface-model renderer, the screen rectangle, the
 * in-game menu's page tables, and the overlay pass's saved state (the camera
 * and rasters ui_camera_begin changes and hud_end puts back). Addresses from
 * the disassembly (verified); roles inferred unless noted. */
#ifndef UI_DRAW_H
#define UI_DRAW_H
#include "rlh.h"
#include "hud.h"
#include "text.h"
#include "screen.h"
#include "screenfx.h"
#include "camera.h"
#include "renderware.h"

/* Text: the pen is set in frame-buffer units, the colour from a 4-byte record. */
void text_set_colour(const unsigned char *colour);   /* 0x1b1058: null selects the default colour at 0x410420 (the port's notes) */
void text_colour(unsigned char *out, int a1);         /* 0x169d30: fills a colour record (a1 is 0 at the call here; role open) */
/* text_set_clip, text_from_fb_x and text_layout are in text.h. text_layout's float
 * (the scale, f12) is passed apart from the ints, so its position in the list does not change the
 * registers, but the order of the argument moves does: it is last (2026-11-09);
 * the ints are a0 text, a1 to a3, then a 6th (t0) the menus pass as 0 (verified). */

/* The default text colours the menus use (verified: the 4 bytes at each address). */
extern unsigned char text_colour_bright[4] AT(0x40fcc8);   /* white (the port's combine-rules.md) */
extern unsigned char text_colour_dim[4] AT(0x40fcc0);      /* (128, 128, 128, 128) */

/* Draws an interface model (a clump) with a matrix standing in for its root frame. */
void ui_model_render(void *matrix, void *clump, int a2);   /* 0x1cfea8 */
void frame_assign_matrix(RwMatrix *out, RwMatrix *source);   /* 0x1cfda0: copies a matrix's rotation rows and position into another and calls RwMatrixUpdate on it (verified) */

/* The colour the screen line uses when its caller passes none (white, from the bytes at 0x410668;
 * screen_quad_draw_textured 0x1d1208 copies it too; verified: the bytes, and those two are its only readers). */
extern RwRGBA screen_line_colour AT_ABS(0x410668);
void screen_line_draw(int x0, int y0, int x1, int y1, const unsigned char *colour);   /* 0x1d0b88: one screen-space line from (x0, y0) to (x1, y1) in the 4-byte colour, or the default when colour is null */
/* A screen rectangle in screen pixels with texture coordinates and a colour
 * record (the port's notes: texture slot above 0 is textured). */
void screen_rect_draw(int texture, int x0, int y0, int x1, int y1,
                      float u0, float v0, float u1, float v1, const void *colour);   /* 0x1d1600 */
/* One textured (or untextured) quad from four corner points, each a position whose x, y and z are read; texture,
 * colour and uvs go to screen_quad_draw_textured unchanged. The texture is a pointer to a RenderWare texture whose first
 * word is its raster, or null (verified: screen_quad_draw_points 0x1d1568 loads that word when the pointer is not null). */
void screen_quad_draw_points(int *texture, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, const unsigned char *colour,
                             float u0, float v0, float u1, float v1);   /* 0x1d1568 */
void screen_quad_draw_textured(int texture, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, const unsigned char *colour,
                               float u0, float v0, float u1, float v1);   /* 0x1d1208: draws one textured quad, the immediate-mode primitive 5 (verified: screen_quad_draw_textured.c) */
/* A rectangle's outline and a filled rectangle drawn as lines, in screen pixels, with a 4-byte colour (argument roles inferred from loading_progress_draw 0x1b67a0 and hud_minigame_draw). */
void screen_rect_outline(int x0, int y0, int x1, int y1, const unsigned char *colour);   /* 0x1d0e78 */
void screen_rect_fill_lines(int x0, int y0, int x1, int y1, const unsigned char *colour);   /* 0x1d0d98 */
/* The one line those rectangles are filled with: its two immediate-mode vertices (0x40 bytes each, the layout in
 * renderware.h) and the colour it uses when its caller passes none (white, from the bytes at 0x410668). */
extern RwIm2DVertex screen_line_vertices[2] AT_ABS(0x49e2e0);

/* The in-game menu's pages: each has a list of models (0xe0-byte records,
 * ended by a zero model) and a list of text lines (12 bytes, ended by a null
 * text), both filled at level load (verified: the port's frontend-rules.md). */
#ifdef MENU_CONSTRUCTORS
/* Inferred from the two nested loops in menu_view_init. A page entry has a member
 * with an empty constructor. Its contents and the original member boundaries are open. */
struct MenuPlacement {
    char unknown_04[0xdc];
    MenuPlacement() {}
};
#endif
typedef struct MenuPageModel {
    int model;                   /* +0x00 the model's index into model_groups (0 ends the list; verified) */
#ifdef MENU_CONSTRUCTORS
    MenuPlacement placement;
#else
    char unknown_04[0xdc];       /* the model's placement (open) */
#endif
} MenuPageModel;
typedef struct MenuPageText {
    char *text;                  /* +0x00 the line's string (0 ends the list; verified) */
    int x;                       /* +0x04 the pen's x in frame-buffer units (verified) */
    int y;                       /* +0x08 the pen's y (verified) */
#ifdef MENU_CONSTRUCTORS
    MenuPageText() { text = 0; x = 0; y = 0; }
#endif
} MenuPageText;

/* The compiler generates the nested loops for arrays of rows (verified).
 * Other files index the same tables as flat arrays. */
#ifdef MENU_CONSTRUCTORS
typedef MenuPageModel MenuModelRow[20];
typedef MenuPageText MenuTextRow[18];
struct MenuCamera : Camera { MenuCamera() { camera_reset_menu(this); } };
#else
typedef MenuPageModel MenuModelRow;
typedef MenuPageText MenuTextRow;
typedef Camera MenuCamera;
#endif

extern MenuModelRow menu_tab_models[] AT(0x2edec0);         /* the tab bar's models */
extern MenuTextRow menu_tab_texts[] AT(0x2ef118);           /* its labels */
extern MenuModelRow menu_automap_models[] AT(0x2e75c0);
/* The same table seen as pages of 20 records (page 0 = automap ... 5 = journal; inferred from the original's one base
 * plus a page offset). Not a second global: asm("menu_automap_models") makes it that symbol, so 0x2e75c0 keeps its one
 * name; the section attribute is what AT gives in the match build, written out because AT here would be read as a
 * second name for the address. */
extern MenuPageModel menu_page_models[][20] asm("menu_automap_models") __attribute__((section(".data")));
extern MenuTextRow menu_automap_texts[] AT(0x2ef1f0);
extern MenuPageModel menu_combine_models[] AT(0x2e8740);
extern MenuPageText menu_combine_texts[] AT(0x2ef2c8);
extern MenuPageModel menu_items_models[] AT(0x2e98c0);
extern MenuPageText menu_items_texts[] AT(0x2ef3a0);
extern MenuPageModel menu_weapons_models[] AT(0x2eaa40);
extern MenuPageText menu_weapons_texts[] AT(0x2ef478);
extern MenuPageModel menu_journal_models[] AT(0x2ecd40);
extern MenuPageText menu_journal_texts[] AT(0x2ef628);
extern MenuTextRow menu_quick_slot_texts[] AT(0x2ef040);

/* Models of the front end the draws pick out (clump pointers, verified). */
#define MODEL_CLUMP(index) (model_records[index].clump)

/* The weapons page's quick slots: each slot's weapon, negative when empty, and the label shown for an empty one (inferred). */
extern int quick_slot_weapons[3] AT(0x2b8b40);
extern char *quick_slot_empty_labels[3] AT(0x2ef700);

void screen22_draw(void);                              /* 0x1667c0: the automap's map */
void inventory_combine_page_draw(void);                /* 0x176840 */
void inv_items_draw(void);                             /* 0x176210 */
void inv_weapons_draw(void);                           /* 0x176aa8 */
extern char inv_rounds_format[] AT_ABS(0x40ff38);      /* "%d/%d", the centre weapon's rounds loaded and in reserve (verified bytes; the address is built in a register, so AT_ABS) */

/* The save list's row names (a string_lookup table, open). */
extern char *menu_row_names[] AT(0x3bd9a8);

void menu_draw(void);                                  /* 0x16c0e8 */
void screen65_draw(void);                              /* 0x16d7d0 */
extern unsigned char slider_tick_colour[4] AT_ABS(0x40fcf8);                  /* the brightness slider's tick colour (named by the export; 4 bytes at 0x40fcf8) */
void checkpoint_notice_draw(void);                     /* 0x16ec40 */
void screen_tint_draw(int a0);                         /* 0x16ed00: a0 is not read (the caller passes 1) */
void screen_tint_hold_draw(void);                      /* 0x16edd0 */
int fade_level(void);                                  /* 0x16ec30 */
void hud_boss_bar_draw(void);                          /* 0x16fc88 */
void frontend_draw(void);                              /* 0x16fef0 */

/* The front end's two debug strings, kept at the original's addresses (frontend_draw holds the second in a saved register while it draws, and the callees save that register on the stack, so the address matters to the checker; verified). */
extern char insert_movie_text[] AT(0x3f87d8);        /* "-- INSERT MOVIE HERE --" */
extern char angle_debug_format[] AT(0x3f87f0);       /* "gAngle: %f" */
void text_draw_menu_string(const char *text, int x, int y, int a3);   /* 0x1b2328 (the last argument is 0 at the call here) */

/* The front end's debug list (frontend_debug_text_draw, screen08_input; addresses verified from the words, roles inferred).
 * Its pages are 8 bytes each from 0x40fc70: a pointer to the page's ids and (at +4) their count; page 69 (0x45) has no
 * pointer: its entries are the numbers 0 to count - 1. Only the counts are read through this header; the file's gp-relative
 * pointer view (debug_menu_lists) is declared in the functions' own files. */
typedef struct DebugMenuCount { int count; int unused; } DebugMenuCount;
extern DebugMenuCount debug_menu_counts[] AT(0x40fc74);
typedef struct DebugMenuList { int *ids; int count; } DebugMenuList;   /* a debug menu page: its ids and count (inferred) */
extern DebugMenuList debug_menu_lists[1] AT(0x40fc70);   /* the page's ids; its count is debug_menu_counts[0] (the same word; verified offsets) */
extern char *debug_menu_names[] AT(0x2e1a50);        /* the entries' names, by id (the first is "Main Menu"; verified) */
extern char version_text[] AT(0x2e1b08);             /* "Version No. RLH 016" (verified) */
extern char debug_blank_text[] AT(0x40fc48);         /* " " (verified bytes), drawn for an empty row */
extern unsigned char debug_menu_colour[4] AT_ABS(0x40fc90);   /* 192, 192, 192, 192 (verified bytes): the unselected rows' colour */
extern char debug_row_format[] AT(0x40fc98);         /* "%s" (verified bytes) */
void frontend_debug_text_draw(void);                 /* 0x16a098 */

/* The lock-on reticle's drawing state (the reticle's base matrix, its screen position
 * set by hud_reticle_project, the closed fraction set by hud_reticle_set, and whether its
 * clip was started); roles inferred from hud_reticle_draw. */
extern RwMatrix hud_reticle_matrix AT(0x2e7520);
/* The block of the front end's data that holds hud_reticle_matrix 22896 bytes in: menu_model_matrix_init reaches the matrix
 * and its position off this base (verified: its addresses are base + 22896 and base + 22944, as GCC builds a member of one
 * object); the block's real extent and other members are open. */
typedef struct MenuModelBlock { char unknown_0000[22896]; RwMatrix matrix; } MenuModelBlock;
extern MenuModelBlock menu_model_block AT(0x2e1bb0);
extern float hud_reticle_x AT_ABS(0x41dfc0);   /* x, y, z (with hud_reticle_z) are one 12-byte record: hud_reticle_project builds its address */
extern float hud_reticle_y AT(0x41dfc4);
extern float hud_reticle_z AT(0x41dfc8);   /* the projected depth (stored by hud_reticle_project; nothing in src/ reads it; role inferred) */
extern float hud_reticle_closed AT(0x40fe7c);
extern int hud_reticle_clip_started AT(0x40fe84);
void anim_reticle_pose(float closed, MenuModel *model, int a1);   /* 0x1c1278 */

/* The overlay pass's saved state: ui_camera_begin stores, hud_end puts back (verified from both). */
extern void *ui_saved_raster_a AT(0x40ff08);       /* the sub-raster pair ui_camera_begin makes once (colour) */
extern void *ui_saved_raster_b AT(0x40ff0c);       /* (depth) */
extern void *ui_saved_colour_raster AT(0x40ff10);  /* the camera's raster +0x60 before the pass */
extern void *ui_saved_depth_raster AT(0x40ff14);   /* stored from the same word as the one above (the original does; the depth one, +0x64, is not saved) */
extern int ui_raster_swapped AT(0x40ff18);         /* the sub-rasters are in the camera */
extern int ui_raster_replaced AT(0x40ff1c);        /* the camera's rasters were replaced by the caller's */
extern RwV2d ui_saved_view_window AT(0x40fee8);    /* the camera's view window (game_view +0x68) */
extern RwV2d ui_saved_view_offset AT(0x40fef0);    /* its view offset (+0x78) */
extern void *ui_saved_frame AT(0x40fef8);          /* its frame (+4) */
extern void *ui_world AT(0x40fefc);                /* the temporary world */
extern void *ui_saved_world AT(0x40ff00);          /* the current world (0x3dd004) before the pass */
extern void *ui_light AT(0x40ff04);                /* the temporary light; 0 none */
extern void *current_world AT_ABS(0x3dd004);        /* the world the game draws (open: role inferred) */
extern MenuCamera ui_saved_camera AT(0x2ef870);        /* the game camera as it was before the pass (view_copy target; verified) */
extern RwRGBAReal ui_light_colour AT(0x3f87c8);    /* the light's colour (0.11, 0.11, 0.11, 1.0; verified) */

#endif
