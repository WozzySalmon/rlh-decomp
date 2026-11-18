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
    /* the manager's own data block: the original builds its base once and reads through it. Casting that base
     * back to SceneMgr gives the header's fields without changing the address the compiler uses. */
    char *block = (char *)mgr + 0x168;
    int data[8];      /* the message's data buffer: 32 bytes in the original's frame, only word 3 is set */

    if (!actor_clip_done(DATA_OWNER(SceneMgr, block)->actor_a)) {
        if (a1 != 0) {
            float half = anim_clip_length(DATA_OWNER(SceneMgr, block)->actor_a->anim) / FRAME_TIME;

            if ((float)actor_clip_frame(DATA_OWNER(SceneMgr, block)->actor_a) > half * 0.5f)
                scene_struggle_flag = 1;
        }
    } else {
        if (a1 == 0 && scene_struggle_flag == 0)
            return;
        data[3] = DATA_OWNER(SceneMgr, block)->message_value;
        scene_struggle_flag = 0;
        actor_send_message(DATA_OWNER(SceneMgr, block)->actor_a, &mgr->actor, MSG_CHANGE_STATE, (int)data, 0);
        if (actor_alive(DATA_OWNER(SceneMgr, block)->actor_b))
            actor_send_message(DATA_OWNER(SceneMgr, block)->actor_b, &mgr->actor, MSG_CHANGE_STATE, (int)data, 0);
        if (actor_alive(DATA_OWNER(SceneMgr, block)->actor_c))
            actor_send_message(DATA_OWNER(SceneMgr, block)->actor_c, &mgr->actor, MSG_CHANGE_STATE, (int)data, 0);
    }
}
