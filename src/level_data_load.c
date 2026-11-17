/* level_data_load 0x1ea250: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the ten header loads are pinned to the original's registers and order with empty asm barriers and the movie loop keeps the name table base in a1).
 * Loads a level's data file: reads the 16-byte start, allocates the whole header
 * block in memory layer 2, reads the rest into it, then turns every offset in the header into a pointer (adds the block's
 * address), points the level's tables (fonts, paths, splines, models, bitmaps, sections, animation clips, effects, sounds,
 * movies, lip sync, text ...) at the relocated records, and calls level_world_load to build the world (verified from the
 * code; the role of each table is in level_data.h). */
#include "level_data.h"

OWN(0x410a10, int level_file);
OWN(0x41098c, LevelHeader *level_header);
OWN(0x4109c4, LevelMatanim *level_matanim);
OWN(0x410990, Region *region_table);
OWN(0x4109f8, char *path_points);
OWN(0x4109fc, void *level_table_50);
OWN(0x410a00, char *item_templates);
OWN(0x410998, LevelRecord *level_model_records);
OWN(0x41099c, LevelRecord *level_section_records);
OWN(0x410994, LevelRecord *level_bitmap_records);
OWN(0x4109a0, LevelRecord *level_anim_records);
OWN(0x4109b4, EffectRecord *effect_records);
OWN(0x4109b8, SoundRecord *sound_records);
OWN(0x4109bc, SoundBank *sound_bank);
OWN(0x4109c0, LevelRecord *level_table_d0);
OWN(0x4109ac, TextLine *text_lines);
OWN(0x4109a4, LevelRecord *movie_records);
OWN(0x4109a8, LipRecord *lip_records);
OWN(0x4109b0, LevelRecord *level_table_b8);

/* The first 16 bytes of the file: the header block's size is in the last word (verified). */
typedef struct LevelFileStart {
    int word[3];
    int size;
} LevelFileStart;

void level_data_load(const char *name)
{
    LevelFileStart start;
    int i;

    level_file = 1;
    level_set_load_flag(0);
    level_data_read_to_buffer(name, &start, 16);
    mem_layer_push(2, 0);
    level_header = mem_alloc_tracked(start.size);
    *(LevelFileStart *)level_header = start;
    level_data_read_to_buffer(name, (char *)level_header + 16, start.size - 16);
    mem_layer_pop(2);

    level_header->decl_table = (void *)((char *)level_header->decl_table + (int)level_header);
    level_header->table_20 = (void *)((char *)level_header->table_20 + (int)level_header);
    level_header->region_table = (void *)((char *)level_header->region_table + (int)level_header);
    level_header->path_points = (void *)((char *)level_header->path_points + (int)level_header);
    level_header->table_50 = (void *)((char *)level_header->table_50 + (int)level_header);
    level_header->font_table = (void *)((char *)level_header->font_table + (int)level_header);
    level_header->item_templates = (void *)((char *)level_header->item_templates + (int)level_header);
    level_header->word_e8 += (int)level_header;
    level_header->word_f0 += (int)level_header;
    level_header->word_100 += (int)level_header;
    if (level_header->word_58)
        level_header->word_58 += (int)level_header;
    if (level_header->texture_file)
        level_header->texture_file += (int)level_header;
    if (level_header->sound_bank_name)
        level_header->sound_bank_name += (int)level_header;
    mem_layers_reset_for_level((const int *)level_header->word_58);
    level_header_100 = (void *)level_header->word_100;
    if (level_header->matanim_offset) {
        level_header->matanim_offset += (int)level_header;
        level_matanim = (LevelMatanim *)level_header->matanim_offset;
        for (i = 0; i < 32; i++) {
            if (level_matanim->data[i])
                level_matanim->data[i] += (int)level_header;
        }
    } else {
        level_matanim = 0;
    }
    region_table = level_header->region_table;
    for (i = 0; i < 512; i++) {
        if (region_table[i].points)
            region_table[i].points = (float *)((int)region_table[i].points + (int)level_header);
    }
    triggers_load(level_header->triggers_offset, level_header->triggers_count, level_header);
    if (level_header->paths_offset) {
        level_header->paths_offset += (int)level_header;
        paths_load(level_header->paths_offset, level_header->paths_count, level_header);
    }
    creature_level_data_hook(level_header->word_f0, level_header->word_f4);

    /* The ten copies go through locals: the original loads all ten block fields before it stores any of
     * them to its globals. Each load is pinned to the original's register and kept in its order by empty
     * asm statements (verified from the words). */
    {
/* nudge: pin the ten loads to the original's registers. */
        register unsigned short item_count asm("$9");
        register int font_word asm("$10");
        register unsigned int decl_count asm("$11");
        register int table_20_count asm("$7");
        register Font *fonts asm("$2");
        register char *paths asm("$3");
        register void *table_50 asm("$4");
        register char *decls asm("$5");
        register void *table_20 asm("$6");
        register char *items asm("$8");
        item_count = level_header->item_template_count;
        font_word = level_header->font_word;
        asm volatile("" : : "r"(font_word)); /* nudge: keep this load in target order. */
        decl_count = level_header->actor_decl_count;
        asm volatile("" : : "r"(decl_count)); /* nudge: keep this load in target order. */
        table_20_count = level_header->table_20_count;
        asm volatile("" : : "r"(table_20_count)); /* nudge: keep this load in target order. */
        fonts = level_header->font_table;
        asm volatile("" : : "r"(fonts)); /* nudge: keep this load in target order. */
        paths = level_header->path_points;
        asm volatile("" : : "r"(paths)); /* nudge: keep this load in target order. */
        table_50 = level_header->table_50;
        asm volatile("" : : "r"(table_50)); /* nudge: keep this load in target order. */
        decls = level_header->decl_table;
        asm volatile("" : : "r"(decls)); /* nudge: keep this load in target order. */
        table_20 = level_header->table_20;
        asm volatile("" : : "r"(table_20)); /* nudge: keep this load in target order. */
        items = level_header->item_templates;
        asm volatile("" : : "r"(items)); /* nudge: keep this load in target order. */

        font_table = fonts;
        level_font_word = font_word;
        path_points = paths;
        level_table_50 = table_50;
        decl_table = decls;
        actor_decl_count = decl_count;
        level_table_20 = table_20;
        level_table_20_count = table_20_count;
        item_templates = items;
        item_template_count = item_count;
    }
    if (level_header->spline_table) {
        camera_spline_table = (Spline *)(level_header->spline_table + (int)level_header);
        for (i = 0; i < 512; i++) {
            if (camera_spline_table[i].points)
                camera_spline_table[i].points = (char *)camera_spline_table[i].points + (int)level_header;
        }
    }

    if (level_header->model_offset) {
        int n;

        level_header->model_offset += (int)level_header;
        level_model_records = level_header->model_offset;
        n = level_header->model_count;
        level_model_count = n;
        for (i = 0; i < n; i++) {
            level_model_records[i].word[0] += (int)level_header;
            if (level_model_records[i].word[1])
                level_model_records[i].word[1] += (int)level_header;
            if (level_model_records[i].word[14])
                level_model_records[i].word[14] += (int)level_header;
        }
    } else {
        level_model_records = 0;
    }
    if (level_header->section_offset) {
        int n;

        level_header->section_offset += (int)level_header;
        level_section_records = level_header->section_offset;
        n = level_header->section_count;
        level_section_count = n;
        for (i = 0; i < n; i++) {
            level_section_records[i].word[0] += (int)level_header;
            if (level_section_records[i].word[1])
                level_section_records[i].word[1] += (int)level_header;
        }
    } else {
        level_section_records = 0;
    }
    if (level_header->bitmap_offset) {
        int n;

        level_header->bitmap_offset += (int)level_header;
        level_bitmap_records = level_header->bitmap_offset;
        n = level_header->bitmap_count;
        level_bitmap_count = n;
        for (i = 0; i < n; i++) {
            level_bitmap_records[i].word[0] += (int)level_header;
            if (level_bitmap_records[i].word[1])
                level_bitmap_records[i].word[1] += (int)level_header;
        }
    } else {
        level_bitmap_records = 0;
    }
    if (level_header->anim_offset) {
        int n;

        level_header->anim_offset += (int)level_header;
        level_anim_records = level_header->anim_offset;
        n = level_header->anim_count;
        level_anim_count = n;
        for (i = 0; i < n; i++) {
            if (level_anim_records[i].word[14])
                level_anim_records[i].word[14] += (int)level_header;
        }
    } else {
        level_anim_records = 0;
    }
    if (level_header->effect_offset) {
        int n;

        level_header->effect_offset += (int)level_header;
        effect_records = (EffectRecord *)level_header->effect_offset;
        n = level_header->effect_count;
        effect_record_count = n;
        for (i = 0; i < n; i++)
            ((LevelRecord *)effect_records)[i].word[0] += (int)level_header;
    } else {
        effect_records = 0;
    }
    if (level_header->sound_offset) {
        int n;

        level_header->sound_offset += (int)level_header;
        sound_records = (SoundRecord *)level_header->sound_offset;
        n = level_header->sound_count;
        sound_record_count = n;
        for (i = 0; i < n; i++) {
            if (((LevelRecord *)sound_records)[i].word[0])
                ((LevelRecord *)sound_records)[i].word[0] += (int)level_header;
            if (((LevelRecord *)sound_records)[i].word[14])
                ((LevelRecord *)sound_records)[i].word[14] += (int)level_header;
        }
    } else {
        sound_records = 0;
    }
    if (level_header->sound_bank_offset) {
        int n;

        level_header->sound_bank_offset += (int)level_header;
        sound_bank = (SoundBank *)level_header->sound_bank_offset;
        n = level_header->sound_bank_count;
        sound_bank_count = n;
        for (i = 0; i < n; i++) {
            if (((LevelRecord *)sound_bank)[i].word[14])
                ((LevelRecord *)sound_bank)[i].word[14] += (int)level_header;
        }
    } else {
        sound_bank = 0;
    }
    if (level_header->table_d0_offset) {
        int n;

        level_header->table_d0_offset += (int)level_header;
        level_table_d0 = level_header->table_d0_offset;
        n = level_header->table_d0_count;
        level_table_d0_count = n;
        for (i = 0; i < n; i++)
            level_table_d0[i].word[0] += (int)level_header;
    } else {
        level_table_d0 = 0;
    }
    if (level_header->text_offset) {
        int n;

        level_header->text_offset += (int)level_header;
        text_lines = (TextLine *)level_header->text_offset;
        n = level_header->text_count;
        text_line_count = n;
        for (i = 0; i < n; i++)
            ((LevelRecord *)text_lines)[i].word[0] += (int)level_header;
    } else {
        text_lines = 0;
    }
    if (level_header->movie_offset) {
        int n;

        level_header->movie_offset += (int)level_header;
        movie_records = level_header->movie_offset;
        n = level_header->movie_count;
        movie_record_count = n;
        for (i = 0; i < n; i++) {
            register const char **names asm("$5") = movie_names; /* nudge: name table base. */
            char *name_pointer = (char *)(*(volatile int *)&movie_records[i].word[0] + (int)level_header);

            names[*(volatile int *)&movie_records[i].word[2]] = name_pointer;
            movie_records[i].word[0] = (int)name_pointer;
        }
    } else {
        movie_records = 0;
    }
    if (level_header->lip_offset) {
        int n;

        level_header->lip_offset += (int)level_header;
        lip_records = (LipRecord *)level_header->lip_offset;
        n = level_header->lip_count;
        lip_record_count = n;
        for (i = 0; i < n; i++)
            ((LevelRecord *)lip_records)[i].word[0] += (int)level_header;
    } else {
        lip_records = 0;
    }
    if (level_header->table_b8_offset) {
        int n;

        level_header->table_b8_offset += (int)level_header;
        level_table_b8 = level_header->table_b8_offset;
        n = level_header->table_b8_count;
        level_table_b8_count = n;
        for (i = 0; i < n; i++) {
            level_table_b8[i].word[0] += (int)level_header;
            level_table_b8[i].word[1] += (int)level_header;
        }
    } else {
        level_table_b8 = 0;
    }
    level_world_load(name);
    strings_load_stub();
}
