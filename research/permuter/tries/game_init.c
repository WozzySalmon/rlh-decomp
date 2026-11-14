/* game_init: decomp-permuter's try (2026-11-13): 8 words differ from the original's, where src/game_init.c has 12.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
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
  {
    ;
  }

  while (sceSifSyncIop() == 0)
  {
    ;
  }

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
  anim_register_compressed_key_scheme();
  movie_init_debug_print();
  matanim_game_init_noop();
  strings_load();
  capture[0] = 128;
  capture[1] = 64;
  capture[2] = 32;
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
  setup.output_mode = 2;
  setup.default_range = 30;
  setup.tick = 30;
  setup.group_b_count = 2;
  setup.media_mode = 2;
  sound_register_allocator((void *(*)(unsigned int)) level_alloc, level_free);
  sound_register_error_callback(sound_error_ignore);
  if (sound_init(&setup) != 0)
  {
    debug_printf("[main]\tERROR : Unable to initialize sound system!\n");
  }
  sound_enable_error_trap();
  sound_set_listener_camera((int) (&game_camera), (void (*)(int, RwV3d *)) sound_listener_from_camera);
  sound_register_listener_callbacks((void (*)(int, RwV3d *)) actor_copy_position, (long (*)(int)) sound_owner_present);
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
  {
    card_startup_check(card_get());
  }
  card_settings_load(card_get(), -1);
  inventory_clear();
  persist_reset();
  screen05_toggle = 0;
  checkpoint_present = 0;
  level_load();
  if (menu_cheat == 0)
  {
    menu_cheat = menu_object_reset(game_alloc(0x68));
  }
  cheat_register(menu_cheat);
  while (game_main_tick())
  {
    ;
  }

  sound_init_hook();
  pad_close_all_ports();
  maths_init_nothing();
  formation_free();
  debug_printf("finish!\n");
  return 0;
}
