/* anim_find_frame_cb 0x19c8e8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, the outer search uses a guard plus do/while with a == -1 || done break, the atomic and user-data arms return the walk, and anim_atomic_tag and rw_string_compare use AT_ABS in the header proposal).
 * The recursive frame callback of the frame search. Remembers the frame it is on
 * (anim_find_current) and, by the search's id (info->id): 0x11 stops at once; 0x12 runs the tagged-atomic search
 * over the frame's atomics; below 16 matches the frame's user-data strings against that name of anim_frame_names
 * (stopping on a match); 1000 and up compares the frame's HAnim node id; other ids 16-999 end this branch. Then it
 * walks the children with itself. Returns 0 once the search is done. */
#include "anim_frames.h"
#include "renderware.h"


/* A local helper type: the 4-byte tag copied to the stack for the atomic search. */
typedef struct Tag4 { char c[4]; } Tag4;

void *anim_find_frame_cb(void *frame, FrameSearch *info)
{
    int id, i, n, count, a;

    if (anim_find_done)
        goto no;
    id = info->id;
    anim_find_current = frame;
    if (id == 0x11) {
        anim_find_done = 1;
        goto no;
    }
    if (id == 0x12) {
        Tag4 tag = *(const Tag4 *)anim_atomic_tag;

        RwFrameForAllObjects(frame, (void *)anim_find_atomic_by_tag_cb, &tag);
        return RwFrameForAllChildren(frame, (void *)anim_find_frame_cb, info);
    } else if (id < 16) {
        count = rw_userdata_count_arrays_with_data(frame);
        a = count - 1;
        if (count && !anim_find_done) {
            do {
                void *array = RpGeometryGetUserDataArray(frame, a);

                n = RpUserDataArrayGetNumElements(array);
                for (i = n - 1; i != -1 && !anim_find_done; i--) {
                    register const char *s asm("$6"); /* nudge: word in a2 */
                    s = rw_userdata_array_get_word(array, i);

                    if (s && rw_string_compare(s, anim_frame_names[id]) == 0)
                        anim_find_done = 1;
                }
                a--;
                if (a == -1 || anim_find_done) break;
            } while (1);
        }
        return RwFrameForAllChildren(frame, (void *)anim_find_frame_cb, info);
    } else if (id < 1000) {
        goto no;
    } else {
        anim_find_done = rw_frameanim_frame_get_id(frame) == id;
    }
    return RwFrameForAllChildren(frame, (void *)anim_find_frame_cb, info);
no:
    return 0;
}
