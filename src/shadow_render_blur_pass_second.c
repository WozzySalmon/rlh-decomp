/* shadow_render_blur_pass_second 0x153908: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since
 * the 64x64 quad size is a named local (64.0f), which the compiler materialises straight into the argument
 * register for each call instead of keeping a constant in a saved float, so the frame stays 64 bytes with only two
 * saved floats).
 * Draws the second target into the third, then the third into the second with the texture border outline; the
 * camera's raster is the first target again afterwards. */
#include "shadow.h"

void shadow_render_blur_pass_second(void)
{
    float rhw;
    float size;

    size = 64.0f;
    shadow_state.camera->raster = shadow_state.target_b;
    rhw = 1.0f / shadow_state.camera->far_plane;
    if (RwCameraBeginUpdate(shadow_state.camera)) {
        RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
        RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
        RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
        RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
        RwRenderStateSet(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)shadow_state.target_c);
        shadow_draw_im2d_quad(0.0f, 0.0f, size, size, RwIm2DGetFarScreenZ(), rhw, 0.015625f);
        RwCameraEndUpdate(shadow_state.camera);
    }
    shadow_state.camera->raster = shadow_state.target_c;
    if (RwCameraBeginUpdate(shadow_state.camera)) {
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)shadow_state.target_c);
        shadow_draw_im2d_quad(0.0f, 0.0f, size, size, RwIm2DGetFarScreenZ(), rhw, 0.0f);
        shadow_draw_texture_border();
        RwCameraEndUpdate(shadow_state.camera);
    }
    shadow_state.camera->raster = shadow_state.target_a;
}
