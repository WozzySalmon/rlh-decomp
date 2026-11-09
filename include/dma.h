/* dma.h: Sony's EE DMA library, the few calls the game code makes
 * (0x278180-0x278670; library code, not ours). Labels: verified, inferred, open. */
#ifndef DMA_H
#define DMA_H
#include "rlh.h"

typedef struct SceDmaChan {
    unsigned int chcr;  /* +0x00 the channel's control word; the game sets bit 6 (0x40) before a send (verified: automap_init_render_state) */
    char unknown_04[0x1c];       /* open */
} SceDmaChan;

SceDmaChan *sceDmaGetChan(int channel);               /* 0x278180 */
int sceDmaSend(SceDmaChan *channel, void *tag);       /* 0x278498 (return unused here; open) */
int sceDmaSync(SceDmaChan *channel, int mode, int timeout);   /* 0x278670 */

#endif
