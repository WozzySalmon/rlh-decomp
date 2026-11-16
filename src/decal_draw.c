/* decal_draw 0x1de6d0: draws the pool's two kinds of quads (decal_blend_state_set, then fx_quads_draw), then the
 * level's line records (level_text_records, the 52-byte records strings_free_level frees; level_text_count of
 * them): with the first section's world loaded and a record's two flags set, and its sphere in the camera's
 * frustum, it binds the record's raster (uploading the record's image to the texture cache first when the raster's
 * flag bit asks for it), pushes two ALPHA_1 values and draws the record's vertices as a line list. Near clip 0.5,
 * far clip 1000; the fog-free states are set before the loop and put back after it (verified from the words; the
 * roles of the records are inferred). Closest attempt, unchecked: 21 words differ from the original
 * (match_check.py 2026-11-13, written), all in the texture-upload packet at +0x180-+0x1dc (which registers hold
 * the two 128-bit words and the schedule of the second word's loads); every other word is the original's. The
 * replays run only the first 25 of its 166 instructions (the early return), so only a match would prove the rest.
 */
#include "decal.h"
#include "strings.h"
#include "world.h"
#include "camera.h"
#include "renderware.h"
#include "movie.h"
#include "shadow.h"
#include "hud.h"
#include "fx.h"

OWN(0x410780, int level_text_count);   /* strings.h: the count of level_text_records in use (inferred) */
OWN(0x41079c, int overlay_alpha_1);    /* the ALPHA_1 value decal_draw pushes after each record's own (open: its writers are not gp-relative) */

typedef unsigned int u128 __attribute__((mode(TI)));
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %2, %1" : "=r"(ret) : "r"(lo), "r"(hi))

void decal_draw(void)
{
    unsigned char *raster;
    unsigned int word_0, word_1;
    u128 word;
    int i;

    decal_blend_state_set();
    fx_quads_draw();
    if (level_text_count == 0)
        return;
    if (world_sections[1].world == 0)
        return;
    gs_reg_set(1, 0x55555555);
    i = 0;
    decal_draw_camera = game_view;
    RwCameraSetNearClipPlane(game_view, 0.5f);
    RwCameraSetFarClipPlane(decal_draw_camera, 1000.0f);
    RwRenderStateSet(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSCLAMP);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    for (i = 0; i < level_text_count; i++) {
        if (level_text_records[i].draw_flag_4 == 0)
            continue;
        if (level_text_records[i].draw_flag_0 == 0)
            continue;
        if (RwCameraFrustumTestSphere(decal_draw_camera, (RwSphere *)&level_text_records[i].sphere_centre) == 0)
            continue;
        raster = (unsigned char *)*level_text_records[i].raster_slot;
        RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)raster);
        if (((raster[35] << 8) & 0x2000) != 0) {
            rw_sky2_raster_get_tex_words(raster, &word_0, &word_1);
            rw_sky2_texcache_upload_image(16, 16, level_text_records[i].image, 0, 1, 16, (word_0 >> 19) & 0xf, 16);
            word_0 = word_0 & 0xfff8001f;
            rw_sky2_raster_set_tex_words(raster, word_0, word_1);
            rwsky_dma_ensure_packet_space(1, 0);
            MAKE128(word, 14UL, 0x1000000000008001UL);
            *((u128 *)dma_cursor)++ = word;
            MAKE128(word, 22UL, (word_1 & 0x3f0000) | ((unsigned long long)(word_0 & 0xffffffe0) << 32));
            *((u128 *)dma_cursor)++ = word;
        }
        gs_push_alpha_1(level_text_records[i].alpha_1);
        gs_push_alpha_1(overlay_alpha_1);
        if (rw_im3d_transform((Im3DVertex *)level_text_records[i].buffer, level_text_records[i].vertex_count, 0, 1) == 0)
            continue;
        rw_im3d_render_lines(3, level_text_records[i].indices, level_text_records[i].index_count);
        RwIm3DEnd();
    }
    gs_reg_set(1, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
}
