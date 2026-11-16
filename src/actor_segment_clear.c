/* actor_segment_clear 0x1948e8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, the file declares
 * controlled_actor OWN(0x410124) so the original's gp-relative load is one word, not the two of a plain extern).
 * Walks the actors along the segment from -> to (categories 0xa7) and returns 1 as soon as one blocks it, else 0.
 * `ignore` (0 none) is skipped. An actor is passed over when it is the controlled actor (unless
 * include_controlled), has any of flags 0x100000d, or is an open door (kinds 9 and 0x36, state +0x190 == 2) or a
 * lowered water (kind 0x18, state +0x1cc == 2); any other actor blocks. What the three flag parameters mean is
 * inferred from the setters they drive: skip_props excludes category 0x40, no include_controlled sets query word
 * +0x34 to 5, skip_characters excludes 0x87. */
#include "path.h"
#include "actor_kind.h"
#include "gameplay.h"

#define SEGMENT_SKIP_FLAGS 0x0100000d   /* verified: the test; roles of the bits open */

/* gameplay.h names it; the original reaches it gp-relative, so it is this file's own for the match build */
OWN(0x410124, Actor *controlled_actor);

int actor_segment_clear(Actor *ignore, RwV3d *from, RwV3d *to, int skip_props, int include_controlled, int skip_characters)
{
    SegmentQuery query;
    Actor *actor;

    segment_query_init(&query, from, to);
    segment_query_set_categories(&query, 0xa7);
    if (ignore)
        segment_query_set_ignore(&query, ignore);
    if (skip_characters)
        segment_query_set_field_44(&query, 0x87);
    if (!include_controlled)
        segment_query_set_field_34(&query, KIND_PLAYER);
    if (skip_props)
        segment_query_set_field_44(&query, 0x40);
    while ((actor = actor_segment_iterate(&query)) != 0) {
        if (!include_controlled && actor == controlled_actor)
            continue;
        if (actor->flags & SEGMENT_SKIP_FLAGS)
            continue;
        if (actor->kind == KIND_DOOR || actor->kind == KIND_IRIS_DOOR) {
            if (ACTOR_FIELD(actor, int, 0x190) != 2)   /* the door's state: 2 is open */
                return 1;
        } else if (actor->kind == KIND_WATER) {
            if (ACTOR_FIELD(actor, int, 0x1cc) != 2)   /* the water's state: 2 is down */
                return 1;
        } else {
            return 1;
        }
    }
    return 0;
}
