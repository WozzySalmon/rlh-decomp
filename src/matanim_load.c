/* matanim_load 0x150ea0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, a separate count local
 * for the frame loop, copied from the frames just read, makes the copy after the blez and picks the original's
 * s7/s8 for the two builder addresses).
 * Parses a section's material-animation data: per texture name it finds the material and reads the flip, frame,
 * text, option, colour and link commands into the animation tables, until the "##: END" marker. */
#include "matanim.h"
#include "mem.h"
#include "system.h"

void matanim_load(char *stream, int section)
{
    char *name;
    void *material;
    int frames;

    matanim_stream_offset = 0;
    if (stream == 0)
        return;
    goto next;
    for (;;) {
        material = matanim_find_material_by_texture(name, section);
        if (material == 0)
            debug_printf("Warning: material %s not found!\n", name);
        mem_layer_push(0, 0);
        mem_free_any(name);
        mem_layer_pop(0);
        matanim_cmd_add_flip_entry(material, section, matanim_stream_read_u32(stream));
        matanim_cmd_set_flip_texture(material, 0, section, matanim_stream_read_u32(stream));
        matanim_cmd_set_flip_texture(material, 1, section, matanim_stream_read_u32(stream));
        matanim_cmd_set_flip_time(material, 0, section, matanim_stream_read_u32(stream));
        matanim_cmd_set_flip_time(material, 1, section, matanim_stream_read_u32(stream));
        frames = matanim_stream_read_f32(stream);
        if (frames > 0) {
            int count = frames;

            do {
                name = matanim_stream_read_string(stream);
                matanim_cmd_add_frame_texture(material, name);
                mem_layer_push(0, 0);
                mem_free_any(name);
                mem_layer_pop(0);
            } while (--count != 0);
        }
        matanim_cmd_set_text_word(material, matanim_stream_read_u32(stream));
        name = matanim_stream_read_string(stream);
        matanim_cmd_set_text_string(material, name);
        mem_layer_push(0, 0);
        mem_free_any(name);
        mem_layer_pop(0);
        matanim_cmd_set_text_x(material, matanim_stream_read_u32(stream));
        matanim_cmd_set_text_y(material, matanim_stream_read_u32(stream));
        matanim_cmd_set_text_align(material, matanim_stream_read_u32(stream));
        matanim_cmd_set_text_colour(material, matanim_stream_read_u32(stream));
        matanim_text_draw(material);
        matanim_cmd_set_slot_option_byte(material, section, matanim_stream_read_u32(stream));
        matanim_cmd_set_text_option_byte(material, matanim_stream_read_u32(stream));
        matanim_flip_commit(material, section);
        matanim_cmd_add_actor_entry(material, section, matanim_stream_read_u32(stream));
        matanim_cmd_set_actor_entry_value(material, 0, section, matanim_stream_read_u32(stream));
        matanim_cmd_set_actor_entry_value(material, 1, section, matanim_stream_read_u32(stream));
        matanim_cmd_set_actor_entry_value(material, 2, section, matanim_stream_read_u32(stream));
        matanim_cmd_link_actor_entry(material, section, matanim_stream_read_u32(stream));
    next:
        memset(&matanim_flip_builder, 0, sizeof(MatanimFlip));
        memset(matanim_uv_builder, 0, 0x1c);
        memset(matanim_rgb_builder, 0, 0x1c);
        name = matanim_stream_read_string(stream);
        if (strcmp(name, "##: END") == 0)
            break;
    }
}
