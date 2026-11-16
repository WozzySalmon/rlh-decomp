/* automap_init_render_state 0x164168: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Sets the control word's bit 6 (0x40) of DMA channel 0, sends the fixed packet at 0x2b1c00 on it and waits for
 * the transfer to finish (verified: disassembly; role from the port's note, inferred). */
#include "automap.h"
#include "dma.h"

void automap_init_render_state(void)
{
    SceDmaChan *channel = sceDmaGetChan(0);

    channel->chcr |= 0x40;
    sceDmaSend(channel, automap_render_init_packet);
    sceDmaSync(channel, 0, 0);
}
