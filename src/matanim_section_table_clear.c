/* matanim_section_table_clear 0x14ff40: Clears the first 16 bytes of a section's texture-flip table (the head of entry
 * 0) when the section is built. */
#include "matanim.h"
#include "system.h"

void matanim_section_table_clear(int section)
{
    memset(matanim_flips[section], 0, 16);
}
