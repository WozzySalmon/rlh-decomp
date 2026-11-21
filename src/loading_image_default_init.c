/* loading_image_default_init 0x1b7078: UNCHECKED (match_check.py: NO MATCH, 2 words differ, ours 16 words,
 * original 16; in world_segment_hit_cb ours emits the flag, triangle index, sector, distance stores and the
 * original the flag, sector, triangle index, distance; writing flag, sector, distance, index brings cc1 closest;
 * 2026-11-20: was a forced match, its empty asm dropped by the owner's rule of 2026-11-19). The
 * forced match's notes: written.
 * A static constructor that sets the loading screen's picture name to the
 * first of the four default pictures (loading_default_images[0]), so a loading screen drawn before any game state
 * picks one has a picture; the role of a constructor is inferred (nothing in the replays calls it). The original
 * reads the array absolute and stores it in this file's own gp-relative global (verified: the words). */
#include "level_data.h"
#include "collision.h"

OWN(0x4112b4, const char *loading_image_name);   /* level_data.h names it; the original reaches it gp-relative */

void loading_image_default_init(void)
{
    loading_image_name = loading_default_images[0];
}

/* world_segment_hit_cb 0x1b7088 (no export entry: in loading_image_default_init's range): a line-test callback
 * that keeps the nearest hit in a WorldSegmentHit; returns the triangle, so the walk goes on (verified from the
 * words). */
void *world_segment_hit_cb(void *intersection, void *sector, void *triangle, float distance, void *data)
{
    WorldSegmentHit *hit = data;

    if (distance < hit->distance) {
        int index = ((WorldTriangle *)triangle)->surface_index;

        hit->hit = 1;
        hit->sector = sector;
        hit->distance = distance;
        hit->triangle_index = index;
    }
    return triangle;
}
