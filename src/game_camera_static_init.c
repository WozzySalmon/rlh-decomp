/* game_camera_static_init 0x1a0a20: The static constructor of the game camera (0x342060): resets it with
 * camera_reset_menu (verified: disassembly; a tail call). */
#include "camera.h"

void game_camera_static_init(void)
{
    camera_reset_menu(&game_camera);
}
