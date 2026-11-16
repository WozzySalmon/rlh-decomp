/* ui_sound_play 0x1759f0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Plays the sound record with this id, returning its handle (0 if no record has the id or it has no track)
 * (verified). */
#include "screen.h"
#include "sound.h"

int ui_sound_play(int sound)
{
    SoundRecord *record = sound_records;
    int handle = 0;
    int i;

    for (i = 0; i < sound_record_count; i++, record = (SoundRecord *)((char *)record + 0x3c)) {
        if (record->id != sound)
            continue;
        if (record->track != 0) {
            handle = sound_play((char *)record->track + 4, 0);
            break;
        }
    }
    return handle;
}
