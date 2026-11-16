/* render_engine_init: decomp-permuter's try (2026-11-16): 2 words differ from the original's, where src/render_engine_init.c has 16.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void render_engine_init(int create_layers)
{
  RenderAllocHooks hooks;
  VideoModeHead info;
  int new_var;
  void (*new_var3)(void);
  int open_params;
  void *(*new_var2)(void *, unsigned int);
  int modes;
  int mode = 0;
  int *new_var4;
  int new_var5;
  vblank_handler_install();
  mem_system_init(create_layers);
  render_arena_size = 0x10000;
  render_start_flag = 1;
  rwsky_dma_configure(0x1c005c, 64, 1);
  new_var2 = (void *(*)(void *, unsigned int)) mem_realloc_tracked;
  hooks.alloc = (void *(*)(unsigned int)) mem_alloc_tracked;
  hooks.resize = new_var2;
  hooks.alloc_zeroed = (void *(*)(unsigned int, unsigned int)) mem_calloc_tracked;
  new_var5 = 0x460000;
  hooks.release = mem_free_tracked;
  RwEngineInit(&hooks, create_layers != 0, new_var5);
  mem_hooks_init();
  mem_layer_push(4, 0);
  rw_plugin_attach();
  rw_plugins_init();
  open_params = screen_noop_query();
  RwEngineOpen(&open_params);
  RwEngineGetNumSubSystems();
  modes = RwEngineGetNumVideoModes();
  for (; mode < modes; mode++)
  {
    if (!((int (*)(VideoModeHead *, int)) RwEngineGetVideoModeInfo)(&info, mode))
    {
      continue;
    }
    if ((&info)->flags & 4)
    {
      if (1)
      {
        continue;
      }
    }
    if (!(info.flags & 0x10))
    {
      continue;
    }
    if (info.depth != 32)
    {
      continue;
    }
    if (info.width != 512)
    {
      continue;
    }
    if (info.height != 448)
    {
      continue;
    }
    break;
  }

  if (new_var5 || mem_alloc_tracked)
  {
    RwEngineSetSubSystem(RwEngineGetCurrentSubSystem());
    RwEngineSetVideoMode(mode);
    RwEngineStart();
    RpAtomicSetDefaultPipeline(atomic_pipeline_build());
    RpWorldSetDefaultSectorPipeline(world_pipeline_build());
    rw_skin_set_pipeline_callback(atomic_apply_world_lights);
    rwsky_set_mipmap_k(-4.0f);
    rwsky_set_gs_mipmap_l(0);
    new_var = 0;
    RwTextureSetMipmapping(*(new_var4 = &new_var));
    RwTextureSetAutoMipmapping(new_var);
    RwImageRegisterImageFormat(image_format_bmp, new_var3 = RtBMPImageRead, RtBMPImageWrite);
    RwImageRegisterImageFormat(image_format_png, RtPNGImageRead, 0);
    RwResourcesSetArenaSize(new_var5);
    mem_layer_pop(4);
  }
  else
  {
    RwEngineSetSubSystem(RwEngineGetCurrentSubSystem());
    RwEngineSetVideoMode(mode);
    RwEngineStart();
    RpAtomicSetDefaultPipeline(atomic_pipeline_build());
    RpWorldSetDefaultSectorPipeline(world_pipeline_build());
    rw_skin_set_pipeline_callback(atomic_apply_world_lights);
    rwsky_set_mipmap_k(-4.0f);
    rwsky_set_gs_mipmap_l(0);
    new_var = 0;
    RwTextureSetMipmapping(*(new_var4 = &new_var));
    RwTextureSetAutoMipmapping(new_var);
    RwImageRegisterImageFormat(image_format_bmp, new_var3 = RtBMPImageRead, RtBMPImageWrite);
    RwImageRegisterImageFormat(image_format_png, RtPNGImageRead, 0);
    RwResourcesSetArenaSize(new_var5);
    mem_layer_pop(4);
  }
}
