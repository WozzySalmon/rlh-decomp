/* cct_setup 0x169098: UNCHECKED (match_check.py: NO MATCH, 5 words differ, ours 78 words, original 78; two values
 * swap t1 and t2 (the screen table's address and a loaded word); 2026-11-20: was a forced match, its register pin
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: the CCT screen's two pointer fields are
 * stored as words in the original's int alias set, which puts the byte store and the robot store where the
 * original has them, and row_4 stays in t2 (one register pin).
 * Copies the CCT's menu words into the menu screen's state, starts on Exit, and sets the menu
 * and cursor matrices and the rows' heights. */
#include "cct.h"

/* The same 64 bytes, 8-aligned: the original copies the matrix with ld/sd pairs. */
typedef struct { long align8[0]; RwMatrix m; } AlignedMatrix;

void cct_setup(Actor *cct)
{
    CctData *d = CCT_DATA(cct);

    int fb;
    int fa;
    int r4;
    int ad;
    int fu;

    fb = d->flag_b;
    fa = d->flag_a;
    cct_screen.flag_b = fb;
    r4 = d->row_4;
    ad = d->actor_decl;
    cct_screen.slot = 3;
    /* The two fields no other file reads as a pointer are stored as words here: the original's stores to
     * them share the int fields' alias set, which is what orders them after the byte store and the folds
     * the robot's store into the call's delay slot. Same four bytes either way. */
    *(int *)&cct_screen.cct = (int)cct;
    fu = d->flag_use;
    cct_screen.actor_decl = ad;
    cct_screen.flag_a = fa;
    cct_screen.row_4 = r4;
    *(int *)&cct_screen.robot = (int)&d->robot;
    cct_screen.flag_use = fu;

    matrix_identity(&cct_menu_matrix);
    cct_menu_matrix.pos.z = -0.44f;
    *(AlignedMatrix *)&cct_cursor_matrix = *(AlignedMatrix *)&cct_menu_matrix;
    cct_cursor_matrix.pos.z = cct_cursor_matrix.pos.z + 0.01f;
    cct_row_y[0] = 0.066f;
    cct_row_y[1] = 0.0225f;
    cct_row_y[2] = -0.021f;
    cct_row_y[3] = -0.0645f;
    cct_menu_flags();
}
