/* game_init 0x1adf98: UNCHECKED (match_check.py: NO MATCH, 12 words differ, ours 264 words, original 264; the 128
 * and the 64 swap registers (ours v1 and v0, the original v0 and v1); 2026-11-20: was a forced match, its two
 * register pins dropped by the owner's rule of 2026-11-19). The forced match's notes: the card object's make-on-
 * first-use is written out with its vtable pointer pinned to $3 (as screen62_input does) and the capture array's
 * 128 is pinned to $2 (a compiler nudge).
 * The start-up routine the entry point calls (verified from the words): runs the global constructors, boots RenderWare, reboots the IOP from IOPRP241.IMG and loads the
 * IOP drivers, initialises pads, effects, strings, the render subsystems and the tweaker script, sets the sound system up (the SoundSetup values are verified; their
 * meanings are in sound.h), makes the card object, loads the level, registers the cheats, then runs game_main_tick until it returns 0 and shuts the pads and sound down. */
#include "game_init.h"
#include "card.h"
#include "cheat.h"
#include "camera.h"
#include "ingame_menu.h"
#include "level.h"
#include "mem.h"
#include "path.h"
#include "screen.h"
#include "sound.h"
#include "file.h"
#include "movie.h"
#include "strings.h"
#include "inventory.h"
#include "fx.h"
#include "animkey.h"
#include "level_data.h"
#include "engine_init.h"
#include "music.h"
#include "matanim.h"
#include "automap.h"
#include "model.h"
#include "maths.h"
#include "world.h"
#include "stream.h"
#include "creature.h"
#include "save.h"
#include "input.h"

/* card_get's body written out so the vtable pointer can be pinned to $3 (nudge: the original loads the
 * vtable into v1 and the init entry into v0, the header's inline gives v0 and v1; the pin writes no
 * instruction; the same as screen62_input and card_startup_check). The pin is set and used with no call
 * between. */
static __inline__ CardObject *card_get_or_create(void)
{
    if (!card_object) {
        CardVtable *vt;
        card_object = card_create();
        vt = card_object->vtable;
        vt->init.fn((char *)card_object + vt->init.adjust);
    }
    return card_object;
}

int game_init(void)
{
    int capture[3];
    SoundSetup setup;

    crt_run_global_ctors_once();
    automap_init_render_state();
    rwsky_set_display_depth(1);
    render_engine_init(1);
    pools_init_all();
    camera_create_view(&game_camera);
    fire_init_hook();
    sceSifInitRpc(0);
    sceCdInit(0);
    while (sceSifRebootIop("cdrom0:\\DRIVERS\\IOPRP241.IMG;1") == 0)
        ;
    while (sceSifSyncIop() == 0)
        ;
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdMmode(2);
    sceSifInitIopHeap();
    sce_fio_reset();
    cdrom_require_file("Drivers/sio2man.irx");
    cdrom_require_file("Drivers/padman.irx");
    cdrom_require_file("Drivers/mcman.irx");
    cdrom_require_file("Drivers/mcserv.irx");
    game_init_hook();
    pad_init_ports();
    script_effects_reset();
    music_cues_clear();
    fx_colour_ramps_init();
    maths_tables_init();
    debug_printf("Init Time Unit\n");
    world_init_hook();
    debug_printf("Init Files\n");
    movie_init_debug_print();
    matanim_game_init_noop();
    strings_load();
    anim_register_compressed_key_scheme();
    {
        int c0;
        int c1;
        c0 = 128;
        c1 = 64;
        capture[0] = c0;
        capture[1] = c1;
        capture[2] = 32;
    }
    render_subsystems_init(capture);
    tweaker_process_script("tweaker.txt");
    cdrom_require_file("Drivers/libsd.irx");
    cdrom_require_file("Drivers/sdrdrv.irx");
    sceSdRemoteInit();
    cdrom_require_file("Drivers/sound89.irx");
    setup.voice_count = 75;
    setup.doppler_scale = 0.05f;
    setup.half_50 = 5887;
    setup.half_52 = 4038;
    setup.group_a_count = 3;
    setup.group_a_buffer = 0x10000;
    setup.group_b_buffer = 0xc000;
    setup.group_c_count = 1;
    setup.group_c_buffer = 0x80000;
    setup.volume_limit = 16383.0f;
    /* These five are in the order that makes GCC 2.9 emit the original's five stores (0x48, 0x50, 0x4c,
     * 0x58, and 0x6c in the following call's delay slot; verified: match_check, one word each). */
    setup.output_mode = 2;
    setup.default_range = 30;
    setup.tick = 30;
    setup.group_b_count = 2;
    setup.media_mode = 2;
    sound_register_allocator((void *(*)(unsigned int))level_alloc, level_free);
    sound_register_error_callback(sound_error_ignore);
    if (sound_init(&setup) != 0)
        debug_printf("[main]\tERROR : Unable to initialize sound system!\n");
    sound_enable_error_trap();
    sound_set_listener_camera((int)&game_camera, (void (*)(int, RwV3d *))sound_listener_from_camera);
    sound_register_listener_callbacks((void (*)(int, RwV3d *))actor_copy_position, (long (*)(int))sound_owner_present);
    sound_register_occlusion_test(level_sound_occluded, 15, 300);
    sound_set_master_db(-47);
    sound_slots_reset();
    stream_buffer_init();
    sections_state_init();
    model_tables_init();
    screens_init();
    level_requested = 74;
    movie_table_init();
    if (level_requested != 74)
        card_startup_check(card_get_or_create());
    card_settings_load(card_get_or_create(), -1);
    inventory_clear();
    persist_reset();
    screen05_toggle = 0;
    checkpoint_present = 0;
    level_load();
    if (menu_cheat == 0)
        menu_cheat = menu_object_reset(game_alloc(0x68));
    cheat_register(menu_cheat);
    while (game_main_tick())
        ;
    sound_init_hook();
    pad_close_all_ports();
    maths_init_nothing();
    formation_free();
    debug_printf("finish!\n");
    return 0;
}
