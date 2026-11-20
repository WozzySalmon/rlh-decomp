/* loading_image_default_init 0x1b7078: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 16 words,
 * original 16; in world_segment_hit_cb the four stores come in another order (ours flag, triangle index, distance,
 * sector; the original flag, sector, triangle index, distance); written in the original's statement order the
 * distance's float store is scheduled first, and this order (flag, distance, sector, index) is the closest;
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
        hit->distance = distance;
        hit->sector = sector;
        hit->triangle_index = index;
    }
    return triangle;
}
