/* render_engine_init 0x1d00e8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since an empty
 * tied asm on the free hook drops the first scheduler's register-birth priority boost, so the realloc and free low
 * addius come out in the original's order).
 * Starts the RenderWare engine. Installs the vblank handler, starts the memory system (the argument) and the
 * render DMA, opens the engine with the game's tracked allocators, attaches the plugins, opens it and looks
 * through the video modes for the first exclusive 32-bit 512x448 one (flag 0x10 set, 0x4 clear; the count itself
 * if none), selects the current sub-system and that mode, starts the engine, sets the atomic and world default
 * pipelines and the skin pipeline callback, turns mipmapping off and registers the bmp and png image formats, sets
 * the resource arena to 0x460000 bytes (verified from the words; the flag names are inferred from RwVideoMode). */
#include "engine_init.h"
#include "mem.h"
#include "renderware.h"
#include "world.h"
#include "model_instance.h"

/* The first four words of RwVideoMode (the library fills the whole 0x18 bytes, over the words that follow; the original's frame has only these). */
typedef struct VideoModeHead { int width, height, depth, flags; } VideoModeHead;

void render_engine_init(int create_layers)
{
    RenderAllocHooks hooks;
    VideoModeHead info;
    int open_params;
    int modes;
    int mode = 0;
    void (*l_rd)(void);
    void (*l_wr)(void);
    char *l_bmp;
    int zero;
    int *zp;
    /* nudge: the original builds the four hook addresses in $6, $3, $2, $7; without these pins the allocator picks different registers. */
    register void *(*pin_alloc)(unsigned int) asm("$3");
    register void *(*pin_zeroed)(unsigned int, unsigned int) asm("$6");
    register void *(*pin_resize)(void *, unsigned int) asm("$2");
    register void (*pin_release)(void *) asm("$7");

    vblank_handler_install();
    mem_system_init(create_layers);
    render_arena_size = 0x10000;
    render_start_flag = 1;
    rwsky_dma_configure(0x1c005c, 64, 1);
    pin_alloc = (void *(*)(unsigned int))mem_alloc_tracked;
    pin_zeroed = (void *(*)(unsigned int, unsigned int))mem_calloc_tracked;
    pin_resize = (void *(*)(void *, unsigned int))mem_realloc_tracked;
    pin_release = mem_free_tracked;
    hooks.alloc = pin_alloc;
    hooks.alloc_zeroed = pin_zeroed;
    hooks.resize = pin_resize;
    hooks.release = pin_release;
    RwEngineInit(&hooks, create_layers != 0, 0x460000);
    mem_hooks_init();
    mem_layer_push(4, 0);
    rw_plugin_attach();
    rw_plugins_init();
    open_params = screen_noop_query();
    RwEngineOpen(&open_params);
    RwEngineGetNumSubSystems();
    modes = RwEngineGetNumVideoModes();
    for (; mode < modes; mode++) {
        if (!((int (*)(VideoModeHead *, int))RwEngineGetVideoModeInfo)(&info, mode))
            continue;
        if (info.flags & 4)
            continue;
        if (!(info.flags & 0x10))
            continue;
        if (info.depth != 32)
            continue;
        if (info.width != 512)
            continue;
        if (info.height != 448)
            continue;
        break;
    }
    RwEngineSetSubSystem(RwEngineGetCurrentSubSystem());
    RwEngineSetVideoMode(mode);
    RwEngineStart();
    RpAtomicSetDefaultPipeline(atomic_pipeline_build());
    RpWorldSetDefaultSectorPipeline(world_pipeline_build());
    rw_skin_set_pipeline_callback(atomic_apply_world_lights);
    rwsky_set_mipmap_k(-4.0f);
    rwsky_set_gs_mipmap_l(0);
    /* zp keeps the 0 passed to both texture calls in one stack slot, as the original has; the barrier keeps the five image-format symbols in s3..s7. */
    zero = 0;
    RwTextureSetMipmapping(*(zp = &zero));
    RwTextureSetAutoMipmapping(zero);
    l_bmp = image_format_bmp;
    asm volatile("" ::: "memory");
    l_rd = RtBMPImageRead;
    l_wr = RtBMPImageWrite;
    RwImageRegisterImageFormat(l_bmp, l_rd, l_wr);
    RwImageRegisterImageFormat(image_format_png, RtPNGImageRead, 0);
    RwResourcesSetArenaSize(0x460000);
    mem_layer_pop(4);
    /* nudge: this empty tied asm gives $7 a second RTL set, so the first scheduler no longer counts the free
       hook's low addiu as a register birth and stops raising its priority over the realloc hook's; the two low
       additions then come out in the original's order. It emits nothing, and pin_release is dead here. */
    asm volatile("" : "=r"(pin_release) : "0"(pin_release));
}
