/* music_cues_update 0x1d8e68: every update steps each active music cue whose interval has passed, by its mode 1 to 6 (play to the end, loop, fade up or down, ping-pong). */
#include "music.h"
#include "timer_clock.h"
#include "system.h"

void music_cues_update(void)
{
    int n;

    for (n = 0; n < 3; n++) {
        MusicCue *cue = &music_cues[n];
        unsigned int now;

        if (cue->mode == 0)
            continue;
        now = fptoui((float)clock_accumulate_elapsed() * 0.01f);
        if (!(cue->interval < now - cue->last_step))
            continue;
        switch (cue->mode) {
        case 1:
            if (music_tracks[cue->track].length - 1 <= cue->frame)
                cue->mode = 0;
            break;
        case 2:
            if (cue->frame == 0)
                cue->mode = 0;
            break;
        case 3:
            if (music_tracks[cue->track].length - 1 <= cue->frame) {
                cue->step = -1;
            } else if (cue->step == -1 && cue->frame == 0) {
                cue->mode = 0;
            }
            break;
        case 4:
            if (music_tracks[cue->track].length - 1 <= cue->frame)
                cue->frame = 0;
            break;
        case 5:
            if (cue->frame == 0)
                cue->frame = music_tracks[cue->track].length;
            break;
        case 6:
            if (cue->frame < music_tracks[cue->track].length - 1) {
                if (cue->frame == 0)
                    cue->step = 1;
            } else {
                cue->step = -1;
            }
            break;
        }
        cue->last_step = now;
        cue->frame += cue->step;
    }
}
