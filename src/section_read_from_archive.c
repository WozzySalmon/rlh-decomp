/* section_read_from_archive 0x1eb3f0: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Reads world section `section`'s data from the level archive (the file of the
 * current game state's table row) in place, through the stream buffer, and returns the address of the file's own
 * data/size pair that holds the result. Finds the section's record in the level's section table (verified: the
 * record's word 2 is the section number, word 3 the file offset to read at, word 4 the size); a section with no
 * record or no offset leaves the size 0 (inferred). */
#include "level_data.h"
#include "screen.h"
#include "state.h"

OWN(0x410a08, LevelChunk section_chunk);
OWN(0x410a10, int level_file);
OWN(0x41098c, LevelHeader *level_header);
OWN(0x41099c, LevelRecord *level_section_records);
OWN(0x4109d0, int level_section_count);

void *section_read_from_archive(int section)
{
    int i;
    LevelRecord *record;

    if (game_state_table[game_state].file_name)
        level_file = 1;
    debug_printf("stream in section %i\n", section);
    section_chunk.size = 0;
    if (level_file >= 0) {
        level_data_check_buffer_size(&section_chunk.data, level_header->largest_chunk);
        for (i = 0; i < level_section_count; i++) {
            record = &level_section_records[i];
            if (record->word[2] == section && record->word[3]) {
                section_chunk.size = record->word[4];
                level_set_load_flag_second_arg(level_file, record->word[3]);
                level_data_read_in_place_to_ptr(level_file, &section_chunk.data, section_chunk.size,
                                                game_state_table[game_state].file_name);
                break;
            }
        }
    }
    return &section_chunk;
}
