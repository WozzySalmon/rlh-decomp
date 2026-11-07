/* automap_show 0x16a498: the automap page's camera, made on first use
 * (memory layer 3); returns the address of the pointer (verified). */
#include "screen.h"

void *automap_show(void)
{
    if (automap_camera == 0) {
        mem_layer_push(3, 0);
        automap_camera = automap_camera_init(game_alloc(0x50));
        mem_layer_pop(3);
    }
    return &automap_camera;
}
