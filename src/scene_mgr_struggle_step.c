/* scene_mgr_struggle_step 0x141208: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * manager's own data block is built as one base ((char *)mgr + 0x168), scene_struggle_flag is this file's
 * gp-relative data (OWN), the message buffer is 32 bytes, and the clip's half length is the length over FRAME_TIME
 * in a local that outlives the frame call).
 * Watches the struggle clip of actor a: past half its length it sets the struggle flag; when it ends (or a1 is 0
 * and the flag is set) it clears the flag and sends message 0x47 to the live actors. */
#include "scene_mgr.h"

OWN(0x40f818, int scene_struggle_flag);   /* scene_mgr.h names it */

void scene_mgr_struggle_step(SceneMgr *mgr, int a1)
{
    /* the manager's own data block: scene_mgr.h gives these fields to SceneMgr from +0x168 on; the original builds
     * the block's base once and reads message_value at +0x34, actor_a at +0x94, actor_b at +0x98 and actor_c at
     * +0x9c off it (verified: addiu s0,a0,360, then lw 52(s0), lw 148(s0) ...) */
    char *block = (char *)mgr + 0x168;
    int data[8];      /* the message's data buffer: 32 bytes in the original's frame, only word 3 is set */

    if (!actor_clip_done(*(Actor **)(block + 0x94))) {
        if (a1 != 0) {
            float half = anim_clip_length((*(Actor **)(block + 0x94))->anim) / FRAME_TIME;

            if ((float)actor_clip_frame(*(Actor **)(block + 0x94)) > half * 0.5f)
                scene_struggle_flag = 1;
        }
    } else {
        if (a1 == 0 && scene_struggle_flag == 0)
            return;
        data[3] = *(int *)(block + 0x34);
        scene_struggle_flag = 0;
        actor_send_message(*(Actor **)(block + 0x94), &mgr->actor, MSG_CHANGE_STATE, (int)data, 0);
        if (actor_alive(*(Actor **)(block + 0x98)))
            actor_send_message(*(Actor **)(block + 0x98), &mgr->actor, MSG_CHANGE_STATE, (int)data, 0);
        if (actor_alive(*(Actor **)(block + 0x9c)))
            actor_send_message(*(Actor **)(block + 0x9c), &mgr->actor, MSG_CHANGE_STATE, (int)data, 0);
    }
}
