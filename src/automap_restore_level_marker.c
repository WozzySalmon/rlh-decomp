/* automap_restore_level_marker 0x167e08: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Maps the current game state, through a switch of 21 levels, to the related level's number and looks that level's
 * cached state up in automap_states; *out is the node, 0 if the state has no mapping or none is cached (verified:
 * disassembly and jump table). The first argument is not used (inferred). */
#include "automap.h"
#include "screen.h"

void automap_restore_level_marker(int state, AutomapNode **out)
{
    *out = 0;
    switch (game_state) {
    case 25: {
        int key19 = 19;

        *out = list_find(&automap_states, &key19);
        break;
    }
    case 43: {
        int key25 = 25;

        *out = list_find(&automap_states, &key25);
        break;
    }
    case 49: {
        int key43 = 43;

        *out = list_find(&automap_states, &key43);
        break;
    }
    case 27: {
        int key20 = 20;

        *out = list_find(&automap_states, &key20);
        break;
    }
    case 44: {
        int key27 = 27;

        *out = list_find(&automap_states, &key27);
        break;
    }
    case 45: {
        int key13 = 13;

        *out = list_find(&automap_states, &key13);
        break;
    }
    case 51: {
        int key45 = 45;

        *out = list_find(&automap_states, &key45);
        break;
    }
    case 28: {
        int key21 = 21;

        *out = list_find(&automap_states, &key21);
        break;
    }
    case 46: {
        int key28 = 28;

        *out = list_find(&automap_states, &key28);
        break;
    }
    case 47: {
        int key46 = 46;

        *out = list_find(&automap_states, &key46);
        break;
    }
    case 48: {
        int key47 = 47;

        *out = list_find(&automap_states, &key47);
        break;
    }
    case 52: {
        int key48 = 48;

        *out = list_find(&automap_states, &key48);
        break;
    }
    case 53: {
        int key52 = 52;

        *out = list_find(&automap_states, &key52);
        break;
    }
    case 59: {
        int key53 = 53;

        *out = list_find(&automap_states, &key53);
        break;
    }
    case 22: {
        int key15 = 15;

        *out = list_find(&automap_states, &key15);
        break;
    }
    case 55: {
        int key30 = 30;

        *out = list_find(&automap_states, &key30);
        break;
    }
    case 35: {
        int key33 = 33;

        *out = list_find(&automap_states, &key33);
        break;
    }
    case 39: {
        int key37 = 37;

        *out = list_find(&automap_states, &key37);
        break;
    }
    case 63: {
        int key62 = 62;

        *out = list_find(&automap_states, &key62);
        break;
    }
    case 65: {
        int key64 = 64;

        *out = list_find(&automap_states, &key64);
        break;
    }
    case 70: {
        int key69 = 69;

        *out = list_find(&automap_states, &key69);
        break;
    }
    }
}
