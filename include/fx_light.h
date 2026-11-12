/* fx_light.h: the lit-geometry (light) render pipeline of the 0x188fb8-0x18a000 code. Addresses from the disassembly
 * (verified); roles from the port's notes (inferred). */
#ifndef FX_LIGHT_H
#define FX_LIGHT_H
#include "rlh.h"
#include "renderware.h"

void rwsky_light_pipeline_node_setup(void);       /* 0x1890f0: the instance node's callback in slot 1 (the export's name) */
void rwsky_light_pipeline_build_packet(void);     /* 0x189370: the render node's material callback in slot 4 (the export's name) */
void rw_sky2_emit_gs_state_packet(void);          /* 0x2360f8: material callback slot 5 (the export's name) */
void rw_sky2_node_callback_8(void) AT(0x236f58);  /* unnamed in the export: the callback in material slot 8 (open) */
void *fx_light_pipeline_create_instance(void);    /* 0x189988: the render node's pipeline, 0 on failure (verified shape) */
void *fx_light_pipeline_create(void);             /* 0x189b58: the instance pipeline wrapped around the render pipeline, 0 on failure (verified shape) */
void fx_light_pipeline_ensure(void);              /* 0x189c50: creates the lit-geometry pipeline once and caches it in the global at 0x4100e4 (verified from its words) */

#endif
