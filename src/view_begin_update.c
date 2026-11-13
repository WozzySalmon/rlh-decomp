/* view_begin_update 0x1d0348: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Starts the drawing camera's update for the frame. It first reclaims the DMA queue
 * entries the hardware finished with; on every other update (update_counter odd, so once a frame) it then waits for
 * the DMA's frame pacing, and it always resyncs the dirty frame hierarchies and begins the camera's update (verified
 * from the calls and the test; the pacing's role is inferred from RenderWare's own comment on it). */
#include "camera.h"
#include "screen.h"
#include "renderware.h"

void view_begin_update(void)
{
    rwsky_dma_reclaim_completed();
    if (update_counter & 1)
        rwsky_dma_wait_frame_pacing();
    RwFrameSyncDirty();
    RwCameraBeginUpdate(game_view);
}
