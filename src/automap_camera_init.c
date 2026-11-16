/* automap_camera_init 0x16a3d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Starts the automap's camera record (the menu view, 0x50 bytes): its page (+0x40) to 3, its
 * first 0x40 bytes (a matrix) to the identity with the position's z (+0x38) at -0.44; returns the record (verified from the words). */
#include "screen.h"
#include "inventory_menu.h"

void *automap_camera_init(void *camera)
{
    ((MenuView *)camera)->page = 3;
    matrix_identity((RwMatrix *)camera);
    ((RwMatrix *)camera)->pos.z = -0.44f;
    return camera;
}
