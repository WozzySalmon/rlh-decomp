/* menu_model_matrix 0x169e18: Returns the address of the shared menu-model matrix (hud_reticle_matrix, 0x2e7520;
 * verified). */
#include "screen.h"
#include "ui_draw.h"

RwMatrix *menu_model_matrix(void)
{
    return &hud_reticle_matrix;
}
