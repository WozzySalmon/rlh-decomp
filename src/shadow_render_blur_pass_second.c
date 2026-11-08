/* shadow_render_blur_pass_second 0x153908: draws the second target into the third, then the third into the second with the texture border outline; the camera's raster is the first target again afterwards. */
#include "shadow.h"

void shadow_render_blur_pass_second(void)
{
    float rhw;

    shadow_state.camera->raster = shadow_state.target_b;
    rhw = 1.0f / shadow_state.camera->far_plane;
    if (RwCameraBeginUpdate(shadow_state.camera)) {
        RwRenderStateSet(10, 2);
        RwRenderStateSet(11, 1);
        RwRenderStateSet(6, 0);
        RwRenderStateSet(8, 0);
        RwRenderStateSet(9, 2);
        RwRenderStateSet(1, (int)shadow_state.target_c);
        shadow_draw_im2d_quad(0.0f, 0.0f, 64.0f, 64.0f, RwIm2DGetFarScreenZ(), rhw, 0.015625f);
        RwCameraEndUpdate(shadow_state.camera);
    }
    shadow_state.camera->raster = shadow_state.target_c;
    if (RwCameraBeginUpdate(shadow_state.camera)) {
        RwRenderStateSet(1, (int)shadow_state.target_c);
        shadow_draw_im2d_quad(0.0f, 0.0f, 64.0f, 64.0f, RwIm2DGetFarScreenZ(), rhw, 0.0f);
        shadow_draw_texture_border();
        RwCameraEndUpdate(shadow_state.camera);
    }
    shadow_state.camera->raster = shadow_state.target_a;
}
