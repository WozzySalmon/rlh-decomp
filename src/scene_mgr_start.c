/* scene_mgr_start 0x1413f8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the manager's
 * own data block is one base at (char *)mgr + 0x168 with the fields read off it, scene_struggle_flag is this
 * file's gp-relative data (OWN), and the message buffer is 32 bytes in the frame).
 * Starts the scene by mode: 1 runs the instant hook and sets a trigger, 2 the struggle (finds its actors, tells
 * them 0x47), 3 resets the bars; then marks it started. */
#include "scene_mgr.h"
#include "trigger.h"

OWN(0x40f818, int scene_struggle_flag);   /* scene_mgr.h names it */

void scene_mgr_start(SceneMgr *mgr)
{
    /* the manager's own data block: scene_mgr.h gives these fields to SceneMgr from +0x168 on; the original builds
     * the block's base once and reads the start trigger at +0x18, the mode at +0x24, the declaration indexes at
     * +0x28 to +0x30, the message value at +0x34, the actors at +0x94 to +0x9c, the struggle count and progress at
     * +0xa0 and +0xa4 and the started flag at +0xe0 off it (verified: addiu s0,a0,360) */
    char *block = (char *)mgr + 0x168;
    int data[8];      /* the message's data buffer: 32 bytes in the original's frame, only word 3 is set */

    switch (*(int *)(block + 0x24)) {
    case 1:
        scene_mgr_instant_hook();
        trigger_set(*(int *)(block + 0x18), 1);
        break;
    case 2:
        scene_struggle_flag = 0;
        *(int *)(block + 0xa0) = 0;
        *(int *)(block + 0xa4) = 0;
        scene_mgr_current = mgr;
        *(Actor **)(block + 0x94) = actor_by_decl_index(*(int *)(block + 0x28));
        *(Actor **)(block + 0x98) = actor_by_decl_index(*(int *)(block + 0x2c));
        *(Actor **)(block + 0x9c) = actor_by_decl_index(*(int *)(block + 0x30));
        if (*(Actor **)(block + 0x98) == *(Actor **)(block + 0x94))
            *(Actor **)(block + 0x98) = 0;
        if (*(Actor **)(block + 0x9c) == *(Actor **)(block + 0x94))
            *(Actor **)(block + 0x9c) = 0;
        data[3] = *(int *)(block + 0x34);
        if (actor_alive(*(Actor **)(block + 0x94)))
            actor_send_message(*(Actor **)(block + 0x94), &mgr->actor, MSG_CHANGE_STATE, (int)data, 0);
        if (actor_alive(*(Actor **)(block + 0x98)))
            actor_send_message(*(Actor **)(block + 0x98), &mgr->actor, MSG_CHANGE_STATE, (int)data, 0);
        if (actor_alive(*(Actor **)(block + 0x9c)))
            actor_send_message(*(Actor **)(block + 0x9c), &mgr->actor, MSG_CHANGE_STATE, (int)data, 0);
        break;
    case 3:
        scene_mgr_bars_reset(mgr);
        break;
    }
    *(int *)(block + 0xe0) = 1;
}
