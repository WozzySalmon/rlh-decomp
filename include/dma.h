/* dma.h: Sony's EE DMA library, the few calls the game code makes
 * (0x278180-0x278670; library code, not ours). Labels: verified, inferred, open. */
#ifndef DMA_H
#define DMA_H
#include "rlh.h"

typedef struct SceDmaChan {
    unsigned int chcr;  /* +0x00 the channel's control word; the game sets bit 6 (0x40) before a send (verified: automap_init_render_state) */
    unsigned int p0[3]; /* +0x04 (inferred: Sony's sceDmaChan) */
    void *madr;         /* +0x10 memory address (inferred: Sony's layout) */
    unsigned int p1[3]; /* +0x14 (inferred) */
} SceDmaChan;

SceDmaChan *sceDmaGetChan(int channel);               /* 0x278180 */
void sceDmaSend(SceDmaChan *channel, void *tag);      /* 0x278498: Sony's; void as the game's files saw it (verified 2026-11-09: v0 is free after the call in movie_vsync_handler) */
int sceDmaSync(SceDmaChan *channel, int mode, int timeout);   /* 0x278670 */

#endif
