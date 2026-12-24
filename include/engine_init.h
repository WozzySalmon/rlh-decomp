/* engine_init.h: the engine start-up code around RenderWare's plugins, the vblank interrupt handler and the file
 * streams (0x1cffa0-0x1d1a00). Labels: verified, inferred, open. */
#ifndef ENGINE_INIT_H
#define ENGINE_INIT_H
#include "rlh.h"

void rw_plugin_attach(void);           /* 0x1cffa0: a tail call of rw_file_interface_plugin_register (verified: `j`; the original may return its result, open) */
void rw_plugins_init(void);            /* 0x1cffa8: attaches the RenderWare plugins and the game's own, then sets up the fx vertex pools (verified) */
void vblank_handler_install(void);     /* 0x1d0060 */
void vblank_handler_remove(void);      /* 0x1d00a8 */
void *stream_open_cdrom_path(char *name, int access);   /* 0x1d1980: builds the cdrom path of `name` in a local buffer and opens it as a RenderWare file stream (type 2) with `access` (verified) */

int rw_file_interface_plugin_register(void);    /* 0x15a4a8: whether the registration succeeded (verified) */
int RpWorldPluginAttach(void);                 /* 0x223d58 */
int rw_frameanim_plugin_attach(void);          /* 0x2195f0 */
int RpUserDataPluginAttach(void);              /* 0x1f6938 */
int RpSkinPluginAttach(void);                  /* 0x1f2be0 */
int RpCollisionPluginAttach(void);             /* 0x274158 */
int model_name_plugin_register(void);          /* 0x1d3358 */
int RpHAnimPluginAttach(void);                 /* 0x216b80 */
int matanim_plugin_noop(void);                 /* 0x150070 */
int matanim_plugin_init(void);                 /* 0x1511f0 */
int fx_plugin_register(void);                  /* 0x17f328 */
int translucent_plugin_register(void);         /* 0x18a750 */
void *translucent_plugin_construct(void *object, int offset, int size);   /* 0x18a3f8: zeroes the section's translucent-tree pointer and count (the export's name) */
void *translucent_plugin_destruct(void *object, int offset, int size);    /* 0x18a438: the world plugin's destructor (the export's name) */
int RpWorldRegisterPlugin(int size, int plugin_id, void *(*constructor)(void *object, int offset, int size), void *(*destructor)(void *object, int offset, int size), void *copier);   /* 0x224768: the plugin data's offset in a world, or -1 (inferred) */
void translucent_reset_count(void *world);     /* 0x18a690: clears the world's translucent effect chain (verified: the store) */
void effects_bucket_by_section(void);          /* 0x18a6b8: pushes each live effect onto its section world's chain, skipping those with no world (verified) */
int render_subsystems_init(int *capture_args);   /* 0x18a790: 0 on success, 1 after tearing everything down (a0 points at the capture's three RwRasterCreate arguments; verified) */
int render_subsystems_shutdown(void);   /* 0x18a828: returns 0 */

int vblank_handler(int cause) AT_FN(0x1d0028);    /* 0x1d0028: the INTC handler vblank_handler_install registers (unnamed in the export; written in screen_noop_query.c) */
extern int AddIntcHandler(int cause, int (*handler)(int), int next);   /* 0x295b90 */
extern int RemoveIntcHandler(int cause, int id);                       /* 0x295ba0 */

/* The render engine's start-up (batch 30). The RenderWare calls are the export's names; argument roles from the words. */
void render_engine_init(int create_layers);   /* 0x1d00e8: starts RenderWare with the game's allocators, picks the 32-bit 512x448 video mode and sets the pipelines, mipmapping off and the image formats (verified from the words; the argument is handed to mem_system_init and, as a flag, to RwEngineInit) */
int screen_noop_query(void);                  /* 0x1d0020: returns 0, the word render_engine_init gives RwEngineOpen as its open parameters (verified: two words) */
extern int render_arena_size AT(0x411070);    /* set to 0x10000 by render_engine_init (role open) */
extern int render_start_flag AT(0x410e20);    /* set to 1 by render_engine_init (role open) */
/* The two names are ours, but the first one's spelling decides which registers render_engine_init keeps the addresses in
 * (GCC sorts them by a hash of the name), so it was picked among names that give the original's (verified). */
extern char image_name_bmp[] AT(0x410650);  /* "bmp": the extension render_engine_init registers RtBMPImageRead / Write for (verified) */
extern char image_name_png[] AT(0x410658);  /* "png": the extension registered with RtPNGImageRead and no writer (verified) */
int rwsky_dma_configure(int a, int b, int c);    /* 0x24d180 (args from render_engine_init's one call; roles open; that it returns a value is inferred: render_engine_init is 5 words closer) */
int RwEngineInit(void *memory_functions, int flag, int arena_size);   /* 0x242888 (args from render_engine_init's one call) */
int RwEngineOpen(void *open_params);          /* 0x242740 */
int RwEngineGetNumSubSystems(void);           /* 0x242a10 */
int RwEngineGetNumVideoModes(void);           /* 0x242b10 */
int RwEngineGetCurrentSubSystem(void);        /* 0x242a60 */
int RwEngineSetSubSystem(int subsystem);      /* 0x242aa0 */
int RwEngineSetVideoMode(int mode);           /* 0x242c50 */
int RwEngineStart(void);                      /* 0x242640 */
int RwEngineRegisterPlugin(int size, int plugin_id, void *(*constructor)(void *object, int offset, int size), void *(*destructor)(void *object, int offset, int size));   /* 0x2429a0: reserves `size` bytes in the engine instance; returns the offset, or negative (inferred from rw_file_interface_plugin_register, which tests for > -1) */
void *atomic_pipeline_build(void);            /* 0x152630 (result handed to RpAtomicSetDefaultPipeline; role inferred) */
void RpAtomicSetDefaultPipeline(void *pipeline);      /* 0x226950 */
void RpWorldSetDefaultSectorPipeline(void *pipeline); /* 0x226910 */
void rw_skin_set_pipeline_callback(void *callback);   /* 0x1f3cb8 */
void rwsky_set_mipmap_k(float k);             /* 0x2557b8 */
void rwsky_set_gs_mipmap_l(int l);            /* 0x255828 */
void RwTextureSetMipmapping(int enable);      /* 0x2478f0 */
void RwTextureSetAutoMipmapping(int enable);  /* 0x247928 */
int RwImageRegisterImageFormat(char *extension, void *read, void *write);   /* 0x244848 */
void RtBMPImageRead(void);                         /* named by the export; used only as a pointer here */
void RtBMPImageWrite(void);                        /* same */
void RtPNGImageRead(void) AT(0x1f89f8);       /* unnamed in the export; a PNG reader by its registration under "png" (inferred) */
int RwResourcesSetArenaSize(int size);        /* 0x23ddb0 */

#endif
