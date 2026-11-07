/* anim_find_frame_cb 0x19c8e8: the recursive frame callback of the frame search. Remembers the frame it is on (anim_find_current) and, by the search's id (info->id): 0x11 stops at once; 0x12 runs the tagged-atomic search over the frame's atomics; below 16 matches the frame's user-data strings against that name of anim_frame_names (stopping on a match); 1000 and up compares the frame's HAnim node id; other ids 16-999 end this branch. Then it walks the children with itself. Returns 0 once the search is done. */
#include "anim_frames.h"

typedef struct FrameSearch { int id; } FrameSearch;   /* the callback's data: the id wanted (verified) */

int rw_userdata_count_arrays_with_data(void *frame);                    /* 0x1f6ad8 */
void *RpGeometryGetUserDataArray(void *frame, int index);               /* 0x1f6aa8: really the frame's user data (verified by use) */
int RpUserDataArrayGetNumElements(void *array);                         /* 0x1f6b20 */
const char *rw_userdata_array_get_word(void *array, int index);         /* 0x1f6b38: the string element (inferred) */
int rw_frameanim_frame_get_id(void *frame);                             /* 0x219f78 */
void RwFrameForAllObjects(void *frame, void *callback, void *data);     /* 0x2430e8 */
void *RwFrameForAllChildren(void *frame, void *callback, void *data);  /* 0x2433f8 */
void anim_find_atomic_by_tag_cb(void);                                  /* 0x19c868 */

typedef struct Tag4 { char c[4]; } Tag4;

void *anim_find_frame_cb(void *frame, FrameSearch *info)
{
    int id, i, n, count;

    if (anim_find_done)
        return 0;
    id = info->id;
    anim_find_current = frame;
    if (id == 0x11) {
        anim_find_done = 1;
        return 0;
    }
    if (id == 0x12) {
        Tag4 tag = *(const Tag4 *)anim_atomic_tag;

        RwFrameForAllObjects(frame, (void *)anim_find_atomic_by_tag_cb, &tag);
    } else if (id < 16) {
        count = rw_userdata_count_arrays_with_data(frame);
        if (count && !anim_find_done) {
            int a = count - 1;

            do {
                void *array = RpGeometryGetUserDataArray(frame, a);

                n = RpUserDataArrayGetNumElements(array);
                a--;
                if (n && !anim_find_done) {
                    i = n - 1;
                    do {
                        const char *s = rw_userdata_array_get_word(array, i);

                        if (s && rw_string_compare(s, anim_frame_names[id]) == 0)
                            anim_find_done = 1;
                        i--;
                    } while (i != -1 && !anim_find_done);
                }
            } while (a != -1 && !anim_find_done);
        }
    } else if (id < 1000) {
        return 0;
    } else {
        anim_find_done = rw_frameanim_frame_get_id(frame) == id;
    }
    return RwFrameForAllChildren(frame, (void *)anim_find_frame_cb, info);
}
