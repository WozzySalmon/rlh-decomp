/* voice_lip_data 0x1eb518: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the
 * levels-then-length and step-then-handle store order with the for loop's own first-iteration test as the count
 * guard gives the original's two entry moves (line out of $4, handle into it), and the two lip globals are OWN so
 * their loads are gp-relative).
 * Looks a voice line up in the level's lip table; when found fills *out (levels, step 0,
 * length or 99999, the handle), pauses the voice (sound_lip_data) and returns 1; else clears out->levels and
 * returns 0. */
#include "anim_frames.h"
#include "sound.h"

OWN(0x4109a8, LipRecord *lip_records);
OWN(0x4109e0, int lip_record_count);

int voice_lip_data(int line, int handle, LipSync *out)
{
    int i;

    if (lip_records == 0)
        goto fail;
    for (i = 0; i < lip_record_count; i++) {
        LipRecord *r = &lip_records[i];

        if (r->line == line) {
            out->levels = r->levels;
            out->length = r->length;
            if (out->length == 0)
                out->length = 99999;
            out->step = 0;
            out->handle = handle;
            sound_lip_data(handle);
            return 1;
        }
    }
fail:
    out->levels = 0;
    return 0;
}
