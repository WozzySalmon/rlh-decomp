/* level_world_release 0x1eb308: byte for byte the original's (match_check.py: MATCH, 2026-11-08). At level end frees the level's header block (and the texture dictionary when
 * the header names one), clears every table pointer and count the level loader set, and closes the level file
 * (verified from the code; the roles of the tables are in level_data.h). */
#include "level_data.h"

OWN(0x41098c, LevelHeader *level_header);
OWN(0x410a10, int level_file);
OWN(0x410994, LevelRecord *level_bitmap_records);
OWN(0x410998, LevelRecord *level_model_records);
OWN(0x41099c, LevelRecord *level_section_records);
OWN(0x4109a0, LevelRecord *level_anim_records);
OWN(0x4109b8, SoundRecord *sound_records);
OWN(0x4109bc, SoundBank *sound_bank);
OWN(0x4109c0, LevelRecord *level_table_d0);
OWN(0x4109b4, EffectRecord *effect_records);
OWN(0x4109a4, LevelRecord *movie_records);
OWN(0x4109a8, LipRecord *lip_records);
OWN(0x4109ac, TextLine *text_lines);
OWN(0x4109b0, LevelRecord *level_table_b8);
OWN(0x4109c8, int level_model_count);
OWN(0x4109cc, int level_bitmap_count);
OWN(0x4109d0, int level_section_count);
OWN(0x4109d4, int level_anim_count);
OWN(0x4109ec, int sound_record_count);
OWN(0x4109f0, int sound_bank_count);
OWN(0x4109f4, int level_table_d0_count);
OWN(0x4109dc, int text_line_count);
OWN(0x4109e8, int effect_record_count);
OWN(0x4109d8, int movie_record_count);
OWN(0x4109e0, int lip_record_count);
OWN(0x41094c, int level_table_20_count);

void level_world_release(void)
{
    if (level_header) {
        if (level_header->texture_file)
            texture_dictionary_unload();
        mem_free_tracked(level_header);
    }
    level_header = 0;
    level_bitmap_records = 0;
    level_model_records = 0;
    level_section_records = 0;
    level_anim_records = 0;
    sound_records = 0;
    sound_bank = 0;
    level_table_d0 = 0;
    effect_records = 0;
    movie_records = 0;
    lip_records = 0;
    text_lines = 0;
    level_table_b8 = 0;
    level_model_count = 0;
    level_bitmap_count = 0;
    level_section_count = 0;
    level_anim_count = 0;
    sound_record_count = 0;
    sound_bank_count = 0;
    level_table_d0_count = 0;
    text_line_count = 0;
    effect_record_count = 0;
    movie_record_count = 0;
    lip_record_count = 0;
    trigger_list = 0;
    decl_table = 0;
    level_table_20_count = 0;
    if (level_file >= 0) {
        file_close(level_file);
        level_file = -1;
    }
}
