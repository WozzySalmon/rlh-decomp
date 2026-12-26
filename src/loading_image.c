/* loading_image 0x1b6580: byte for byte the original's (match_check.py: MATCH, 2026-11-08; four of its state
 * numbers were wrong until 2026-12-26, when build_game.py found them).
 * Picks the loading screen's picture for the current game state (verified from the jump table): states
 * 13, 16, 19, 25, 35, 43, 49 and 59 (chapter openings) have a picture of their own, H_PR_01.BMP and H_01_01.BMP to
 * H_07_01.BMP; any other state takes one of four default pictures by the update counter's low two bits. Stores the name and returns it. */
#include "screen.h"
#include "level_data.h"

OWN(0x410488, int game_state);   /* the current game state number (screen.h's) */

const char *loading_image(void)
{
    switch (game_state) {
    case 13: loading_image_name = "H_PR_01.BMP"; break;
    case 16: loading_image_name = "H_01_01.BMP"; break;
    case 19: loading_image_name = "H_02_01.BMP"; break;
    case 25: loading_image_name = "H_03_01.BMP"; break;
    case 35: loading_image_name = "H_04_01.BMP"; break;
    case 43: loading_image_name = "H_05_01.BMP"; break;
    case 49: loading_image_name = "H_06_01.BMP"; break;
    case 59: loading_image_name = "H_07_01.BMP"; break;
    default: loading_image_name = loading_default_images[update_counter & 3]; break;
    }
    return loading_image_name;
}
