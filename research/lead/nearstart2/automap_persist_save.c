/* automap_persist_save 0x168670: writes every state's per-floor records into
 * `buffer`: a header (checksum, total length), the state count, then for
 * each state its floor count and for each floor the state, vertex count,
 * explored bits (only for the current state, else length 0), legend, label
 * and lock lists. Returns the total length, 0 with no states (verified).
 * Original bug kept (verified, automap-rules.md): the lock writer never
 * advances its node, so it writes the first lock's position `count` times. */
#include "automap.h"
#include "save.h"
#include "screen.h"

int automap_persist_save(char *buffer)
{
    char *cursor = buffer;
    int checksum = 0;
    int total;
    int state_count = automap_states.count;
    int floors;
    int state_word;
    int vertex_word;
    int explored_length;
    int legend_count;
    int label_count;
    int lock_count;
    int body_start;
    AutomapSection *sections;
    AutomapNode *state_node;
    AutomapNode *lock_node;
    int i;
    int n;
    int k;
    char *body;

    total = 0;
    if (state_count == 0)
        return 0;
    cursor += serialize_u32(&checksum, cursor, 1);
    cursor += serialize_u32(&total, cursor, 1);
    body_start = cursor - buffer;
    body = buffer + body_start;
    cursor += serialize_u32(&state_count, cursor, 1);
    state_node = automap_states.head;
    do {
        sections = state_node->data;
        floors = sections->floor_count;
        cursor += serialize_u32(&floors, cursor, 1);
        for (i = 0; i < floors; i++) {
            AutomapSection *section = &sections[i];
            AutomapNode *node;

            state_word = section->state;
            cursor += serialize_u32(&state_word, cursor, 1);
            vertex_word = section->vertex_count;
            cursor += serialize_u32(&vertex_word, cursor, 1);
            explored_length = 0;
            if (section->state == game_state) {
                explored_length = ((section->vertex_count >> 5) + 1) * 4;
                cursor += serialize_u32(&explored_length, cursor, 1);
                cursor += save_bytes(section->explored, explored_length, cursor, 1);
            } else {
                cursor += serialize_u32(&explored_length, cursor, 1);
            }

            legend_count = section->legend->count;
            n = 0;
            cursor += serialize_u32(&legend_count, cursor, 1);
            node = section->legend->head;
            if (node != 0 && legend_count > 0) {
                do {
                    AutomapLegend *entry = node->data;

                    n++;
                    cursor += serialize_u32(&entry->index_a, cursor, 1);
                    cursor += serialize_u32(&entry->index_b, cursor, 1);
                    node = node->next;
                } while (node != 0 && n < legend_count);
            }

            label_count = section->labels->count;
            n = 0;
            cursor += serialize_u32(&label_count, cursor, 1);
            node = section->labels->head;
            if (node != 0 && label_count > 0) {
                do {
                    AutomapLabel *entry = node->data;

                    n++;
                    cursor += save_vec3(&entry->position, cursor, 1);
                    cursor += serialize_u32(&entry->index, cursor, 1);
                    node = node->next;
                } while (node != 0 && n < label_count);
            }

            lock_count = section->locks->count;
            k = 0;
            cursor += serialize_u32(&lock_count, cursor, 1);
            lock_node = section->locks->head;
            if (lock_node != 0 && lock_count > 0) {
                do {
                    cursor += save_vec3(lock_node->data, cursor, 1);
                    k++;
                } while (k < lock_count);
            }
        }
        state_node = state_node->next;
    } while (state_node != 0);

    total = cursor - buffer;
    checksum = adler32(0, body, total - body_start);
    cursor = buffer;
    cursor += serialize_u32(&checksum, cursor, 1);
    cursor += serialize_u32(&total, cursor, 1);
    return total;
}
