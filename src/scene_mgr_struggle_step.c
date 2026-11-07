/* scene_mgr_struggle_step 0x141208: watches the struggle clip of actor a: past half its length it sets the struggle flag; when it ends (or a1 is 0 and the flag is set) it clears the flag and sends message 0x47 to the live actors. */
#include "scene_mgr.h"

void scene_mgr_struggle_step(SceneMgr *mgr, int a1)
{
    int data[4];

    if (!actor_clip_done(mgr->actor_a)) {
        if (a1 != 0) {
            float half = anim_clip_length(mgr->actor_a->anim) / FRAME_TIME * 0.5f;

            if (half < (float)actor_clip_frame(mgr->actor_a))
                scene_struggle_flag = 1;
        }
    } else {
        if (a1 == 0 && scene_struggle_flag == 0)
            return;
        data[3] = mgr->message_value;
        scene_struggle_flag = 0;
        actor_send_message(mgr->actor_a, &mgr->actor, 0x47, (int)data, 0);
        if (actor_alive(mgr->actor_b))
            actor_send_message(mgr->actor_b, &mgr->actor, 0x47, (int)data, 0);
        if (actor_alive(mgr->actor_c))
            actor_send_message(mgr->actor_c, &mgr->actor, 0x47, (int)data, 0);
    }
}
