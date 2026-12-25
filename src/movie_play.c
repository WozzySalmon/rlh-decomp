/* movie_play 0x158b00: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Plays the movie `name` (mode is passed on to the graphics set-up and restore): does nothing (returns 0) while a
 * movie is already playing; otherwise saves and clears the fog flag, loads the subtitles, takes the sound master
 * (the larger of two status floats when status bit 0x20 is set, else the first), fades the sound to 0 and the screen
 * to black, pauses sound, sets the SPU master, and, when movie_setup_graphics succeeds, runs the playback and
 * restores the graphics; then silences, resumes sound, fades the master back and the screen in, clears the view and
 * restores the fog flag. Returns the playback's result (verified: disassembly). */
#include "movie.h"
#include "screen.h"
#include "level.h"
#include "level_data.h"
#include "camera_scene.h"
#include "scratchpad.h"
#include "sound.h"
#include "cutscene.h"
#include "system.h"

/* The sound status block sound_get_status_block fills (96 bytes; only these fields are read here). */
typedef struct SoundStatus {
    int flags;               /* +0x00 bit 0x20 selects the larger of the two floats (inferred) */
    int soft_voices_free, soft_voices_active;   /* +0x04 as SoundSystem (verified: the block is sound_system) */
    unsigned int master_fade_total;   /* +0x0c */
    int master_fade_left;    /* +0x10 */
    float master_fade_from;  /* +0x14 */
    float master_volume;     /* +0x18 SoundSystem.master_volume (verified: the block is a copy of sound_system) */
    float master_fade_to;    /* +0x1c SoundSystem.master_fade_to (verified: the same) */
    float volume_limit;      /* +0x20 SoundSystem.volume_limit (verified: the block is sound_system) */
    char unknown_24[0x4c];   /* +0x24 the rest of SoundSystem, not read here */
} SoundStatus;

int movie_play(const char *name, int mode)
{
    SoundStatus status;
    int saved_fog;
    int result;
    float master;

    if (movie_playing)
        return 0;
    saved_fog = fog_enabled;
    fog_enabled = 0;
    movie_load_subtitles(name);
    result = 0;
    sound_get_status_block(&status);
    if (status.flags & 0x20) {
        float other = status.master_fade_to;

        if (other < status.master_volume)
            master = status.master_volume;
        else
            master = other;
    } else
        master = status.master_volume;
    sound_master_fade(480, 0.0f);
    screen_fade(0.5f);
    while (fade_done() == 0) {
        view_start_frame(1);
        brightness_apply(1, 1);
        sound_frame_update();
    }
    view_start_frame(1);
    brightness_apply(1, 1);
    sound_frame_update();
    movie_sound_pause();
    spu_set_master_volume((int)(master * 8191.0f) & 0x7fff);
    if (movie_setup_graphics(mode)) {
        result = movie_run_playback(name, mode);
        movie_restore_graphics(mode);
    }
    sound_set_master(0.0f);
    movie_sound_resume();
    sound_master_fade(480, master);
    screen_fade(-0.5f);
    while (fade_done() == 0) {
        view_start_frame(1);
        brightness_apply(1, 1);
        sound_frame_update();
    }
    view_clear();
    FlushCache(0);
    view_start_frame(1);
    brightness_apply(1, 1);
    sound_frame_update();
    fog_enabled = saved_fog;
    return result;
}
