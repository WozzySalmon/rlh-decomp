/* automap_show 0x16a498: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since automap_camera is
 * declared OWN: the original reaches it gp-relative (lw and sw -29368(gp)) and returns its address as addiu
 * v0,gp,-29368).
 * The automap page's camera, made on first use
 * (memory layer 3); returns the address of the pointer (verified). */
#include "screen.h"

OWN(0x40fcb8, void *automap_camera);   /* the header's name; gp-relative here, so this file's own (verified) */

void *automap_show(void)
{
    if (automap_camera == 0) {
        mem_layer_push(3, 0);
        automap_camera = automap_camera_init(game_alloc(0x50));
        mem_layer_pop(3);
    }
    return &automap_camera;
}
