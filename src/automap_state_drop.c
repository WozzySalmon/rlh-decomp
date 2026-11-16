/* automap_state_drop 0x168060: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Drops the current game state's cached automap sections (unlinks the list node and frees its sections) unless the
 * state is one of the 21 levels the automap keeps (13 15 19 20 21 25 27 28 30 33 37 43 45 46 47 48 52 53 62 64 69;
 * verified from the jump table). */
#include "automap.h"
#include "screen.h"

void automap_state_drop(void)
{
    AutomapSection *sections;
    AutomapNode *node;
    AutomapNode *found;

    switch (game_state) {
    case 13: case 15: case 19: case 20: case 21: case 25: case 27: case 28:
    case 30: case 33: case 37: case 43: case 45: case 46: case 47: case 48:
    case 52: case 53: case 62: case 64: case 69:
        return;
    }
    sections = 0;
    node = automap_states.head;
    found = list_find(&automap_states, &game_state);
    if (node == found) {
        list_remove(&automap_states, 0, (void **)&sections);
    } else {
        while (node->next != found)
            node = node->next;
        list_remove(&automap_states, node, (void **)&sections);
    }
    automap_free_sections(sections);
}
