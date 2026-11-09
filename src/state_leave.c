/* state_leave 0x1b6c38: byte for byte the original's (match_check.py: MATCH, 2026-11-08). Tears down the current game state when leaving it (verified from the disassembly; names inferred):
 * hides the controlled player's held weapon (sets flag 8 on it and forgets it), stores the level's persistent data for the state being
 * left and the one asked for, runs the state's leave callback (row +0x24), then frees the sound, effects, screens, lights, actors,
 * portals, inventory animations and strings. When a save is loading (mode 3 or 4) it only unloads the world sections 29 down to 0 and
 * returns; otherwise it also shuts the effects and the level's sound bank down, unloads the sections (0 last, and 31 the base world),
 * frees the level file's model groups and bitmap slots (layer 7), releases the world and the model groups and the render layers. */
#include "level.h"
#include "level_data.h"
#include "player.h"
#include "weapon.h"
#include "world.h"
#include "portal.h"
#include "script_actions.h"
#include "bitmap.h"
#include "actor_create.h"
#include "sound.h"
#include "gameplay.h"

OWN(0x410488, int game_state);                  /* the current game state number (screen.h's) */
OWN(0x41048c, unsigned int level_requested);    /* the state asked for (path.h's) */

/* A state row seen by its leave callback at +0x24 (verified: jalr 36(row); GameStateRow leaves the word open). */
typedef struct GameStateRowLeave {
    char unknown_00[0x24];
    void (*leave)(void);
} GameStateRowLeave;

void state_leave(void)
{
    int i;
    char *data = (char *)controlled_actor + 0x168;   /* the player's record: its held weapon is word 29 (Player.weapon, +0x1dc) */

    if (controlled_actor) {
        if (*(Weapon **)(data + 116)) {
            (*(Weapon **)(data + 116))->actor.flags |= 8;
            *(Weapon **)(data + 116) = 0;
        }
    }
    level_persist_store(game_state, level_requested);
    ((GameStateRowLeave *)(game_state_table + game_state))->leave();
    motion_blur_destroy_raster();
    effect_follow_reset();
    sound_stop_all_and_queue(0);
    model_growth_table_clear();
    screens_leave_all();
    world_lights_destroy();
    actors_free_all_and_player();
    door_portals_clear();
    inventory_release_anims();
    actor_sound_slots_stop();
    player_clear_breathing();
    strings_free_level();
    if (save_get_load_mode() == 3 || save_get_load_mode() == 4) {
        for (i = 29; i != -1; i--) {
            if (world_sections[i].loaded)
                section_unload(i);
        }
        return;
    }
    checkpoint_present = 0;
    effects_shutdown();
    sound_unload_level_bank();
    if (level_section_records) {
        for (i = 0; i < 30; i++) {
            if (world_sections[i].world)
                section_unload(i);
        }
        if (world_sections[31].world)
            section_unload(31);
    }
    if (!level_section_records)
        section_unload(0);
    if (level_model_records) {
        for (i = 0; i < level_model_count; i++)
            model_group_free(level_model_records[i].word[2]);
    }
    if (level_bitmap_records) {
        for (i = 0; i < level_bitmap_count; i++)
            bitmap_slot_free(level_bitmap_records[i].word[2], 7);
    }
    level_world_release();
    model_groups_free_all();
    render_layers_free();
}
