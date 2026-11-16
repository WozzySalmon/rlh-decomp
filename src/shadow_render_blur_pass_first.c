/* shadow_render_blur_pass_first 0x1537d8: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * Draws the first shadow target as a 64 x 64 quad (half a texel of uv offset, 0.5 / 64 taken in double) into the
 * third; the camera's raster is the first target again afterwards. */
#include "shadow.h"
#include "system.h"

void shadow_render_blur_pass_first(void)
{
    float size = 64.0f;
    float half_texel = dptofp(dpdiv(0.5, fptodp(size)));
    float rhw = 1.0f / shadow_state.camera->far_plane;

    shadow_state.camera->raster = shadow_state.target_c;
    if (RwCameraBeginUpdate(shadow_state.camera)) {
        RwRenderStateSet(10, 2);
        RwRenderStateSet(11, 1);
        RwRenderStateSet(6, 0);
        RwRenderStateSet(8, 0);
        RwRenderStateSet(9, 2);
        RwRenderStateSet(1, (int)shadow_state.target_a);
        shadow_draw_im2d_quad(0.0f, 0.0f, size, size, RwIm2DGetFarScreenZ(), rhw, half_texel);
        RwCameraEndUpdate(shadow_state.camera);
    }
    shadow_state.camera->raster = shadow_state.target_a;
}
