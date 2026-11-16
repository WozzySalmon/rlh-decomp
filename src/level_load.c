/* level_load 0x1b69b8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Switches to the requested game state (the level): resets the pads, makes the requested state current,
 * clears a few per-level globals, loads the state's level file unless a save is loading in mode 3 or 4, and, when the state has a level
 * file, resets every per-level system (sound silenced then faded in over 700, effects, actors, camera, HUD, lights, creatures, squads...)
 * and spawns the level's actor declarations; then runs the state's enter callback (row +0x18), restores the level's persisted data and
 * relinks the inventory (verified from the disassembly; the names and the grouping are inferred). */
#include "level.h"
#include "level_data.h"
#include "creature.h"
#include "player.h"
#include "camera_actor.h"
#include "item.h"
#include "actor_create.h"
#include "sound.h"
#include "shield.h"
#include "screenfx.h"
#include "maths.h"
#include "matanim.h"

OWN(0x410488, int game_state);                  /* the current game state number (screen.h's) */
OWN(0x41048c, unsigned int level_requested);    /* the state asked for (path.h's) */
OWN(0x410490, int state_frame_counter);         /* updates run in this state (state.h's) */

/* A state row seen by its enter callback at +0x18 (verified: jalr 24(row); GameStateRow leaves the word open). */
typedef struct GameStateRowEnter {
    char unknown_00[0x18];
    void (*enter)(void);
    char unknown_1c[0x0c];   /* the rest of the 0x28-byte row */
} GameStateRowEnter;

void level_load(void)
{
    int previous;
    float status[28];

    pad_set_vibration_large(0, 0);
    pad_set_vibration_small(0, 0);
    cinematic_reset_pads();
    previous = game_state;
    game_state = level_requested;
    state_frame_counter = 0;
    creature_spawned_count = 0;
    screen_fade(0.0f);
    boss_health_bar_set(0);
    boss_health_bar_set_max(0);
    player_aim_flag_730 = 0;
    player_switch_lock = 0;
    camera_free_look_state = 0;
    trigger_zone_actor = 0;
    effect_container = 0;
    if (game_state == 0)
        level_choice();
    if (game_state_table[game_state].file_name) {
        if (save_get_load_mode() != 3) {
            if (save_get_load_mode() != 4)
                level_data_load(game_state_table[game_state].file_name);
        }
    }
    if (game_state_table[game_state].file_name) {
        if (game_state_table[game_state].journal_chapter != game_state_table[previous].journal_chapter)
            screens_level_load();
        sound_reset();
        sound_get_status_block(status);
        sound_set_master_db(-47);
        sound_master_fade(700, status[6]);
        effects_stop_all();
        effect_follow_clear();
        motion_blur_create_raster(game_view);
        static_reset();
        shield_effects_clear();
        wave_pool_init();
        level_reset_actors();
        camera_targets_reset();
        script_effects_reset();
        ring_fx_clear_jump();
        hud_level_setup();
        world_lights_create();
        actor_sound_slots_clear();
        player_enable_all_weapons();
        creature_level_reset();
        squad_load();
        vermin_reset_all();
        egg_reset_all();
        scriptent_set_creature_cap();
        matanim_models();
        matanim_level_load_hook_noop(game_state);
        camera_reset(&game_camera);
        if (decl_table)
            actor_spawn_level_declarations();
    }
    ((GameStateRowEnter *)game_state_table)[game_state].enter();
    level_persist_restore(game_state);
    inventory_relink();
    shadow_register();
}
