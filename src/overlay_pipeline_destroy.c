/* overlay_pipeline_destroy 0x185020: Destroys the shield-flash overlay's pipeline if it exists, and clears the handle
 * either way (verified from the words). */
#include "overlay.h"

void overlay_pipeline_destroy(void)
{
    if (overlay_pipeline != 0)
        RxPipelineDestroy(overlay_pipeline);
    overlay_pipeline = 0;
}
