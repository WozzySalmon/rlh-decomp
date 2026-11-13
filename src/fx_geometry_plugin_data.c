/* fx_geometry_plugin_data 0x186dc8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * The address of an object's effects plugin data: the object plus the offset the
 * translucent plugin's registration returned (0x4100d8 is the same offset translucent_plugin_register stores; that
 * plugin's data is a pointer and a count, the effects geometry plugin's, per the port's note). The original reads it
 * gp-relative only (verified). */
#include "renderware.h"
#include "bsp.h"
OWN(0x4100d8, int translucent_plugin_offset);

void *fx_geometry_plugin_data(void *geometry)
{
    return (char *)geometry + translucent_plugin_offset;
}
