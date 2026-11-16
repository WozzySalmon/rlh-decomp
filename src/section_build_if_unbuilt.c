/* section_build_if_unbuilt 0x1e9148: byte for byte the original's (match_check.py: MATCH, 2026-11-10, adopted).
 * Builds a world section when the index is not -1 and its slot is not loaded yet. */
#include "world.h"

void section_build_if_unbuilt(int section)
{
    if (section != -1 && world_sections[section].loaded == 0)
        section_build(section, 0);
}
