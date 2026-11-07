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
    int total = 0;
    int state_count = automap_states.count;
    int floors;
    int word;
    AutomapNode *state_node;
    int body_start;

    if (state_count == 0)
        return 0;
    cursor += serialize_u32(&checksum, cursor, 1);
    cursor += serialize_u32(&total, cursor, 1);
    body_start = cursor - buffer;
    cursor += serialize_u32(&state_count, cursor, 1);
    state_node = automap_states.head;
    do {
        AutomapSection *sections = state_node->data;
        int i;

        floors = sections->floor_count;
        cursor += serialize_u32(&floors, cursor, 1);
        for (i = 0; i < floors; i++) {
            AutomapSection *section = &sections[i];
            AutomapNode *node;
            int n, count;

            word = section->state;
            cursor += serialize_u32(&word, cursor, 1);
            word = section->vertex_count;
            cursor += serialize_u32(&word, cursor, 1);
            word = 0;
            if (section->state == game_state) {
                word = ((section->vertex_count >> 5) + 1) * 4;
                cursor += serialize_u32(&word, cursor, 1);
                cursor += save_bytes(section->explored, word, cursor, 1);
            } else {
                cursor += serialize_u32(&word, cursor, 1);
            }

            count = section->legend->count;
            cursor += serialize_u32(&count, cursor, 1);
            node = section->legend->head;
            n = 0;
            if (node != 0 && count > 0) {
                while (1) {
                    AutomapLegend *entry = node->data;

                    n++;
                    cursor += serialize_u32(&entry->index_a, cursor, 1);
                    cursor += serialize_u32(&entry->index_b, cursor, 1);
                    node = node->next;
                    if (node == 0 || n >= count)
                        break;
                }
            }

            count = section->labels->count;
            cursor += serialize_u32(&count, cursor, 1);
            node = section->labels->head;
            n = 0;
            if (node != 0 && count > 0) {
                while (1) {
                    AutomapLabel *entry = node->data;

                    n++;
                    cursor += save_vec3(&entry->position, cursor, 1);
                    cursor += serialize_u32(&entry->index, cursor, 1);
                    node = node->next;
                    if (node == 0 || n >= count)
                        break;
                }
            }

            count = section->locks->count;
            cursor += serialize_u32(&count, cursor, 1);
            node = section->locks->head;
            if (node != 0 && count > 0) {
                n = 0;
                do {
                    cursor += save_vec3(node->data, cursor, 1);
                    n++;
                } while (n < count);
            }
        }
        state_node = state_node->next;
    } while (state_node != 0);

    total = cursor - buffer;
    checksum = adler32(0, buffer + body_start, total - body_start);
    serialize_u32(&checksum, buffer, 1);
    serialize_u32(&total, buffer + 4, 1);
    return total;
}
