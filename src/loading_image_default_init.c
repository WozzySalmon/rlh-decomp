/* loading_image_default_init 0x1b7078: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * A static constructor that sets the loading screen's picture name to the
 * first of the four default pictures (loading_default_images[0]), so a loading screen drawn before any game state
 * picks one has a picture; the role of a constructor is inferred (nothing in the replays calls it). The original
 * reads the array absolute and stores it in this file's own gp-relative global (verified: the words). */
#include "level_data.h"

OWN(0x4112b4, const char *loading_image_name);   /* level_data.h names it; the original reaches it gp-relative */

void loading_image_default_init(void)
{
    loading_image_name = loading_default_images[0];
}
