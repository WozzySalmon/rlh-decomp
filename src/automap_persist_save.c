/* automap_persist_save 0x168670: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since gcse's PRE
 * creates the reaching registers of the loop-invariant address computations in expression-hash bucket order, and a
 * second, redundant computation of buffer + body_start in the outer loop body makes the body pointer one of them
 * (bucket 25, between &state_word and &vertex_word), which is the original's 60(sp) slot; 57 unused declared
 * locals give the bucket).
 * Writes every state's per-floor records into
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
    /* Nudge, 57 unused scalars, no instruction each (see
     * research/replay-match/results/r1393.md): gcse's PRE hands the frame slots of the
     * seven address reaching registers and of `body` out in pseudo-number order, and
     * `body`'s expression (plus buffer body_start) hashes to a bucket after all seven
     * unless 57 more expand-time pseudos are numbered before `body_start`. Each declared
     * local is one, in declaration order; with them the function is the original's. */
    int nudge01, nudge02, nudge03, nudge04, nudge05,
        nudge06, nudge07, nudge08, nudge09, nudge10,
        nudge11, nudge12, nudge13, nudge14, nudge15,
        nudge16, nudge17, nudge18, nudge19, nudge20,
        nudge21, nudge22, nudge23, nudge24, nudge25,
        nudge26, nudge27, nudge28, nudge29, nudge30,
        nudge31, nudge32, nudge33, nudge34, nudge35,
        nudge36, nudge37, nudge38, nudge39, nudge40,
        nudge41, nudge42, nudge43, nudge44, nudge45,
        nudge46, nudge47, nudge48, nudge49, nudge50,
        nudge51, nudge52, nudge53, nudge54, nudge55,
        nudge56, nudge57;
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
        /* the same value again: gcse keeps one reaching register for the two
         * computations and deletes this one, which is the original's code. */
        body = buffer + body_start;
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
