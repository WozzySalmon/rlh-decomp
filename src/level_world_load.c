/* level_world_load 0x1eaa10: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the two batch
 * loops are written plainly, each with its own record index, and a record's name and a bitmap's second address have
 * their own types).
 * Builds the level's world from the records level_data_load relocated, stepping the
 * loading bar throughout (verified from the code; the roles of the tables are in level_data.h): loads the sound bank, makes or
 * loads the texture dictionary, loads the bitmap slots, builds the world sections (then camera_light_setup), loads the
 * model groups and animation clips in batches that fit the stream buffer ("model blocks" and "anim blocks" in the debug
 * output), starts the effects and the MPPS, and ends with 60 more bar steps and 30 at full. */
#include "level_data.h"

OWN(0x410a10, int level_file);
OWN(0x41098c, LevelHeader *level_header);
OWN(0x410994, LevelRecord *level_bitmap_records);
OWN(0x4109cc, int level_bitmap_count);
OWN(0x41099c, LevelRecord *level_section_records);
OWN(0x4109d0, int level_section_count);
OWN(0x410998, LevelRecord *level_model_records);
OWN(0x4109c8, int level_model_count);
OWN(0x4109a0, LevelRecord *level_anim_records);
OWN(0x4109d4, int level_anim_count);
OWN(0x4109b4, EffectRecord *effect_records);
OWN(0x4109e8, int effect_record_count);

/* A record's first word is its name, a pointer of its own type (verified: the loads of the names pass the stores of
 * the chunk's pointer and size). */
typedef struct NamedRecord {
    const char *name;
    int word[14];
} NamedRecord;
#define RECORD_NAME(records, i) ((char *)((NamedRecord *)(records))[i].name)

/* A bitmap slot's second chunk, its address kept as a number (verified by the same order of loads and stores). */
typedef struct SecondChunk {
    int data;
    int size;
} SecondChunk;

void level_world_load(const char *name)
{
    LevelChunk chunk;               /* sp+0 */
    SecondChunk extra;              /* sp+16: a second pointer and word for a bitmap slot */
    int anim_sizes[32];             /* sp+32: bytes of each batch of animation clip records; first the sound bank path buffer */
    int model_sizes[1000];          /* sp+160: bytes of each batch of model records */
    char *read_ptr;                 /* sp+4160 */
    char *read_ptr2;                /* sp+4164 */
    int first_read;                 /* sp+4172: nonzero until the first read sets the file offset */
    unsigned int buffer_limit;      /* sp+4176 */
    int step;
    int total;
    int bar_base;
    int ok;
    int i;
    int any;

    first_read = 1;
    buffer_limit = 0;
    bar_base = level_bitmap_count + 1;
    bar_base = bar_base + (level_anim_count + level_model_count);
    total = bar_base + (level_section_count + effect_record_count);
    step = 1;
    read_ptr = 0;
    chunk.data = 0;
    chunk.size = 0;
    extra.data = 0;
    extra.size = 0;
    loading_screen_draw();
    loading_progress_draw(0, total);
    loading_progress_draw(1, total);
    if (level_header->sound_bank_name) {
        cdrom_path_build((char *)level_header->sound_bank_name, (char *)anim_sizes);
        if (sound_load_level_bank((char *)anim_sizes) != 0)
            debug_printf("[WorldDataFileLoad::SoundSystemLoadSfx]\tERROR : Unable to load %s.\n", level_header->sound_bank_name);
    }
    ok = 1;
    if (movie_playing || !level_header->texture_file) {
        bitmap_slots_free_all();
        RwTexDictionarySetCurrent(RwTexDictionaryCreate());
    } else {
        loading_progress_draw(2, total);
        step = 2;
        level_set_load_flag(0);
        chunk.size = stream_buffer_size_for_level(stream_file_size_lookup((char *)level_header->texture_file));
        if (chunk.size)
            chunk.data = level_data_read_in_place((char *)level_header->texture_file, chunk.size);
        if (texture_dictionary_load((char *)level_header->texture_file, &chunk))
            ok = 0;
        stream_buffer_alloc_default(chunk.size);
    }
    if (level_bitmap_records) {
        buffer_limit = level_data_check_buffer_size(&read_ptr, level_header->largest_chunk);
        for (i = 0; i < level_bitmap_count; i++) {
            step++;
            loading_progress_draw(step, total);
            if (ok && level_bitmap_records[i].word[3]) {
                if (first_read) {
                    first_read = 0;
                    level_set_load_flag_second_arg(level_file, level_bitmap_records[i].word[3]);
                }
                level_data_read_in_place_to_ptr(level_file, &read_ptr, level_bitmap_records[i].word[4], name);
                chunk.data = read_ptr;
                chunk.size = level_bitmap_records[i].word[4];
                if (level_bitmap_records[i].word[5]) {
                    read_ptr2 = read_ptr + chunk.size;
                    level_data_read_in_place_to_ptr(level_file, &read_ptr2, level_bitmap_records[i].word[4], name);
                    extra.size = level_bitmap_records[i].word[6];
                    {
                        int first = level_bitmap_records[i].word[1];
                        int slot = level_bitmap_records[i].word[2];

                        extra.data = (int)read_ptr2;
                        bitmap_slot_load(RECORD_NAME(level_bitmap_records, i), &chunk, first, (LevelChunk *)&extra, slot, 7);
                    }
                } else {
                    bitmap_slot_load(RECORD_NAME(level_bitmap_records, i), &chunk, level_bitmap_records[i].word[1], 0,
                                     level_bitmap_records[i].word[2], 7);
                }
            } else {
                bitmap_slot_load(RECORD_NAME(level_bitmap_records, i), 0, level_bitmap_records[i].word[1], 0,
                                 level_bitmap_records[i].word[2], 7);
            }
        }
    } else {
        first_read = 1;
    }

    any = 0;
    if (level_section_records) {
        if (!read_ptr)
            buffer_limit = level_data_check_buffer_size(&read_ptr, level_header->largest_chunk);
        for (i = 0; i < level_section_count; i++) {
            step++;
            loading_progress_draw(step, total);
            if (level_section_records[i].word[3]) {
                if (section_slot_init_checked(RECORD_NAME(level_section_records, i), level_section_records[i].word[2])) {
                    if (first_read) {
                        first_read = 0;
                        level_set_load_flag_second_arg(level_file, level_section_records[i].word[3]);
                    }
                    level_data_read_in_place_to_ptr(level_file, &read_ptr, level_section_records[i].word[4], name);
                    chunk.size = level_section_records[i].word[4];
                    chunk.data = read_ptr;
                    sections_build_initial(RECORD_NAME(level_section_records, i), level_section_records[i].word[2], &chunk,
                                           level_section_records[i].word[8]);
                } else {
                    first_read = 1;
                }
            }
            any = 1;
        }
    }
    if (!any)
        sections_build_initial(0, 0, 0, 0);
    camera_light_setup();

    if (level_model_records) {
        int current;
        int j;

        if (!read_ptr)
            buffer_limit = level_data_check_buffer_size(&read_ptr, level_header->largest_chunk);
        current = 0;
        for (i = 0; i < level_model_count; i++) {
            if (i == 0)
                model_sizes[current] = 0;
            if (level_model_records[i].word[3]) {
                if (first_read) {
                    first_read = 0;
                    level_set_load_flag_second_arg(level_file, level_model_records[i].word[3]);
                }
                model_sizes[current] += level_model_records[i].word[4];
                if (model_sizes[current] > buffer_limit) {
                    model_sizes[current] -= level_model_records[i].word[4];
                    current++;
                    model_sizes[current] = level_model_records[i].word[4];
                }
            }
        }
        debug_printf("model blocks, count=%d, %d\n", current + 1, level_model_count);
        j = 0;
        for (i = 0; i <= current; i++) {
            level_data_read_in_place_to_ptr(level_file, &read_ptr, model_sizes[i], name);
            chunk.data = read_ptr;
            while (model_sizes[i]) {
                step++;
                loading_progress_draw(step, total);
                chunk.size = level_model_records[j].word[4];
                model_group_load(&level_model_records[j], 0, &chunk);
                j++;
                chunk.data += chunk.size;
                model_sizes[i] -= chunk.size;
            }
        }
    }

    if (level_anim_records) {
        int current;
        int j;

        if (!read_ptr)
            buffer_limit = level_data_check_buffer_size(&read_ptr, level_header->largest_chunk);
        current = 0;
        for (i = 0; i < level_anim_count; i++) {
            if (i == 0)
                anim_sizes[current] = 0;
            if (level_anim_records[i].word[3]) {
                if (first_read) {
                    first_read = 0;
                    level_set_load_flag_second_arg(level_file, level_anim_records[i].word[3]);
                }
                anim_sizes[current] += level_anim_records[i].word[4];
                if (anim_sizes[current] > buffer_limit) {
                    anim_sizes[current] -= level_anim_records[i].word[4];
                    current++;
                    anim_sizes[current] = level_anim_records[i].word[4];
                }
            }
        }
        debug_printf("anim blocks, count=%d, %d\n", current + 1, level_anim_count);
        j = 0;
        for (i = 0; i <= current; i++) {
            level_data_read_in_place_to_ptr(level_file, &read_ptr, anim_sizes[i], name);
            chunk.data = read_ptr;
            while (anim_sizes[i]) {
                step++;
                loading_progress_draw(step, total);
                chunk.size = level_anim_records[j].word[4];
                anim_clip_register(&level_anim_records[j], &chunk);
                j++;
                chunk.data += chunk.size;
                anim_sizes[i] -= chunk.size;
            }
        }
    }

    if (effect_records) {
        if (!read_ptr)
            buffer_limit = level_data_check_buffer_size(&read_ptr, level_header->largest_chunk);
        step++;
        loading_progress_draw(step, total);
        if (((LevelRecord *)effect_records)[0].word[3]) {
            if (first_read)
                level_set_load_flag_second_arg(level_file, ((LevelRecord *)effect_records)[0].word[3]);
            level_data_read_in_place_to_ptr(level_file, &read_ptr, ((LevelRecord *)effect_records)[0].word[4], name);
            effects_init_pools(((LevelRecord *)effect_records)[0].word[13], ((LevelRecord *)effect_records)[0].word[7],
                               ((LevelRecord *)effect_records)[0].word[8]);
            mpps_load(read_ptr);
        }
    }

    {
        int remaining;
        int bar_step = 1;
        int count;

        count = 60;
        remaining = total - step;
        if (remaining > count)          /* the original compares against, and divides by, the count register */
            bar_step = remaining / count;
        do {                            /* the original's countdown is a decrement, slt and movz clamp */
            step += bar_step;
            loading_progress_draw(step, total);
            count--;
            if (count < 0)
                count = 0;
        } while (count != 0);
        count = 30;
        do {
            loading_progress_draw(total, total);
            count--;
            if (count < 0)
                count = 0;
        } while (count != 0);
    }
    debug_printf("WayPoint struct size %d\n", 32);
}
