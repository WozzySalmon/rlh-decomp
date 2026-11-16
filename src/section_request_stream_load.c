/* section_request_stream_load 0x1e84e0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Starts an asynchronous stream read of a world section's data. It looks the section up in level_section_records
 * (id in word 2, then the file offset in word 3 and the size in word 4); when it has a range and the current game
 * state has a level file (game_state_table), it copies the file's name to a local, makes it upper case and asks
 * stream_read_range_request to read the range with section_stream_load_done as the callback. If the read starts it
 * sets section_stream_pending, prints "Stream in section %d" and stores the section in section_stream_section
 * (verified from the words; the record's word roles are inferred). */
#include "world.h"
#include "level_data.h"
#include "state.h"
#include "stream.h"
#include "system.h"

void section_request_stream_load(int section)
{
    int i;
    int offset = 0;
    int size = 0;
    char path[256];
    LevelRecord *record;

    for (i = 0; i < level_section_count; i++) {
        record = &level_section_records[i];
        if (record->word[2] == section && record->word[3] != 0) {
            offset = record->word[3];
            size = record->word[4];
            break;
        }
    }
    if (offset == 0 || size == 0)
        return;
    if (game_state_table[game_state].file_name == 0)
        return;
    strcpy(path, game_state_table[game_state].file_name);
    strupr(path);
    if (stream_read_range_request(path, offset, size, section_stream_load_done) == 0)
        return;
    section_stream_pending = 1;
    section_stream_section = section;
    debug_printf("Stream in section %d\n", section);
}
