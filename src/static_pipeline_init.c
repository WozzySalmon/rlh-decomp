/* static_pipeline_init 0x1839a0: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Creates the static overlay's pipeline; returns 1 when static_pipeline_create did not return 1, else 0 (verified from the words). */
#include "overlay.h"

int static_pipeline_init(int a0, int a1, int a2)
{
    return static_pipeline_create() != 1;
}
