/* camera_jitter 0x19fbb0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Sets the RenderWare view offset to a random x and a random y, each in -range .. range-1 and scaled by
 * scale / 1256 (verified: disassembly; 1256.0 is the constant 0x449d0000). */
#include "camera_actor.h"
#include "camera.h"
#include "system.h"
#include "renderware.h"

OWN(0x410244, void *game_view);

void camera_jitter(float scale, int range)
{
    RwV2d offset;

    offset.x = (float)(rand() % (range * 2) - range) * scale / 1256.0f;
    offset.y = (float)(rand() % (range * 2) - range) * scale / 1256.0f;
    RwCameraSetViewOffset(game_view, &offset);
}
