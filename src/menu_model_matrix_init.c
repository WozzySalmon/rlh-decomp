/* menu_model_matrix_init 0x169d70: byte for byte the original's except an assembler nop (match_check.py: MATCH except nops, 2026-11-08). Builds the shared menu-model matrix (hud_reticle_matrix, 0x2e7520): a uniform scale of
 * 0.0710 times a rotation about x of 512 steps (a quarter turn; 2048 to a turn), then sets its position to
 * (0.0179, 0.0015, -0.1) (verified from the words and constants; the roles are inferred). */
#include "screen.h"
#include "ui_draw.h"

void menu_model_matrix_init(void)
{
    RwMatrix scale;
    RwMatrix turn;

    matrix_identity(&scale);
    scale.right.x = 0.0710f;
    scale.up.y = 0.0710f;
    scale.at.z = 0.0710f;
    matrix_identity(&turn);
    matrix_rotation_x(&turn, 512);
    matrix_multiply(&menu_model_block.matrix, &scale, &turn);
    menu_model_block.matrix.pos.x = 0.0179f;
    menu_model_block.matrix.pos.y = 0.0015f;
    menu_model_block.matrix.pos.z = -0.1f;
}
