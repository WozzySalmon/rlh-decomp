/* game_init.h: the game's start-up routine (game_init 0x1adf98, called from the entry point) and the Sony and engine
 * routines it calls that no other header declares. Addresses from the disassembly (verified); parameter types inferred
 * from the call sites. */
#ifndef GAME_INIT_H
#define GAME_INIT_H
#include "rlh.h"

int game_init(void);                                  /* 0x1adf98: boots the engine, the IOP and the sound system, loads the level, then runs game_main_tick until it returns 0; returns 0 (verified) */
void rwsky_set_display_depth(int depth);              /* 0x255778: RenderWare Sky's; named in the export (the call passes 1) */
void pools_init_all(void);                            /* 0x1bad30 */
void fire_init_hook(void);                            /* 0x1b01b8 */
int sceCdInit(int mode);                              /* 0x1f7ee0: Sony's; named in the export (the call passes 0) */
int sceCdMmode(int media);                            /* 0x1f83b8: Sony's; named in the export (the call passes 2: DVD) */
int sceSifRebootIop(const char *image);               /* 0x29a6b8: Sony's; named in the export; 0 on failure (game_init retries until it is not 0) */
int sceSifSyncIop(void);                              /* 0x29a680: Sony's; named in the export; 0 until the IOP has restarted */
void sceSifInitIopHeap(void);                         /* 0x299fa0: Sony's; named in the export */
void sce_fio_reset(void);                             /* 0x299050: named in the export */
void sceSdRemoteInit(void);                           /* 0x281930: Sony's; named in the export */
int tweaker_process_script(const char *name);         /* 0x1e1350: runs the tweaker script `name` (name from the export; argument verified); -1 when it can't be opened, else 0 (verified) */
void sound_error_ignore(void) AT_FN(0x1ad9a8);           /* unnamed: an empty routine at the end of frame_draw_world's range (verified: jr ra); game_init registers it as the sound error callback */

#endif
