/* cct_setup 0x169098: copies the CCT's menu words into the menu screen's state, starts on Exit, and sets the menu
 * and cursor matrices and the rows' heights. */
#include "cct.h"

void cct_setup(Actor *cct)
{
    CctData *d = CCT_DATA(cct);

    cct_screen.flag_b = d->flag_b;
    cct_screen.flag_a = d->flag_a;
    cct_screen.row_4 = d->row_4;
    cct_screen.actor_decl = d->actor_decl;
    cct_screen.slot = 3;
    cct_screen.cct = cct;
    cct_screen.flag_use = d->flag_use;
    cct_screen.robot = &d->robot;
    matrix_identity(&cct_menu_matrix);
    cct_menu_matrix.pos.z = -0.44f;
    cct_cursor_matrix = cct_menu_matrix;
    cct_cursor_matrix.pos.z = cct_cursor_matrix.pos.z + 0.01f;
    cct_row_y[0] = 0.066f;
    cct_row_y[3] = -0.0645f;
    cct_row_y[1] = 0.0225f;
    cct_row_y[2] = -0.021f;
    cct_menu_flags();
}
