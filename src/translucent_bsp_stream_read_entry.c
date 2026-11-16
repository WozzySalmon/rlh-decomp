/* translucent_bsp_stream_read_entry 0x18a588: byte for byte the original's (match_check.py: MATCH, 2026-11-12,
 * written).
 * The portal drawing code's entry for a section's translucent geometry:
 * hands the world to translucent_bsp_stream_read, which builds the tree when the section has none yet (verified:
 * the two words are a jump to it, its argument untouched). */
#include "bsp.h"

void translucent_bsp_stream_read_entry(void *world)
{
    translucent_bsp_stream_read(world);
}
