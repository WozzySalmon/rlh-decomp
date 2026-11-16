/* automap_persist_load 0x1681a8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Reads the automap's cache from a save buffer: returns 0 if no floor is loaded or the adler32 does not match;
 * otherwise resets the cache and, for each state, floor, reads the state, vertex count, explored bytes, then the
 * legend, label and lock records, making their lists; the floors of the current game state are pointed at their
 * records. Returns the bytes used (verified: disassembly). */
#include "automap.h"
#include "anim.h"
#include "save.h"
#include "screen.h"
#include "strings.h"

int automap_persist_load(char *buffer)
{
    char *start = buffer;
    int state_count = 0;
    int checksum = 0;
    int total = 0;
    int floors;
    int state_word, vertex_word, explored_length, legend_count, label_count, lock_count;
    AutomapSection *sections;
    int i, j, k;

    if (model_records[522].clump == 0)
        return 0;
    buffer += serialize_u32(&checksum, buffer, 2);
    buffer += serialize_u32(&total, buffer, 2);
    if (checksum != adler32(0, buffer, total - (buffer - start)))
        return 0;
    automap_reset_cache();
    i = 0;
    buffer += serialize_u32(&state_count, buffer, 2);
    for (i = 0; i < state_count; i++) {
        floors = 0;
        buffer += serialize_u32(&floors, buffer, 2);
        sections = mem_alloc_tracked(floors << 6);
        list_add(&automap_states, 0, sections);
        for (j = 0; j < floors; j++) {
            AutomapSection *section = &sections[j];

            section->legend = mem_alloc_tracked(20);
            section->labels = mem_alloc_tracked(20);
            section->locks = mem_alloc_tracked(20);
            list_init(section->legend, automap_free_item, (int (*)(void *, void *))automap_name_empty);
            list_init(section->labels, automap_free_item_labels, 0);
            list_init(section->locks, automap_free_item_none, (int (*)(void *, void *))automap_lock_compare);
            section->floor_count = floors;
            state_word = 0;
            buffer += serialize_u32(&state_word, buffer, 2);
            vertex_word = 0;
            section->state = state_word;
            buffer += serialize_u32(&vertex_word, buffer, 2);
            explored_length = 0;
            section->vertex_count = vertex_word;
            buffer += serialize_u32(&explored_length, buffer, 2);
            if (explored_length > 0) {
                section->explored = mem_alloc_tracked(explored_length);
                buffer += save_bytes(section->explored, explored_length, buffer, 2);
            }
            legend_count = 0;
            buffer += serialize_u32(&legend_count, buffer, 2);
            for (k = 0; k < legend_count; k++) {
                AutomapLegend *entry = mem_alloc_tracked(16);

                buffer += serialize_u32(&entry->index_a, buffer, 2);
                buffer += serialize_u32(&entry->index_b, buffer, 2);
                entry->text = string_lookup(automap_legend_names, entry->index_a);
                entry->name = string_lookup(automap_label_names, entry->index_b);
                list_add(section->legend, 0, entry);
            }
            label_count = 0;
            buffer += serialize_u32(&label_count, buffer, 2);
            for (k = 0; k < label_count; k++) {
                AutomapLabel *entry = mem_alloc_tracked(48);

                buffer += save_vec3(&entry->position, buffer, 2);
                buffer += serialize_u32(&entry->index, buffer, 2);
                *(char **)entry = string_lookup(automap_label_names, entry->index);
                list_add(section->labels, 0, entry);
            }
            lock_count = 0;
            buffer += serialize_u32(&lock_count, buffer, 2);
            for (k = 0; k < lock_count; k++) {
                RwV3d *position = mem_alloc_tracked(16);

                buffer += save_vec3(position, buffer, 2);
                list_add(section->locks, 0, position);
            }
            if (section->state == game_state) {
                automap_floor_table.floors[j].section = section;
                automap_floor_table.floors[j].vertex_count = section->vertex_count;
                automap_floor_table.floors[j].explored = section->explored;
            }
        }
    }
    return buffer - start;
}
