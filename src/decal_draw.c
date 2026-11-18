/* decal_draw 0x1de6d0: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the second 128-bit
 * word's halves were written as chains of empty asm nodes (one on the high mask, two on each half) and its tag
 * materialised before the shift, which gives the original's order for the two loads and three constants, with the
 * pins putting them in its registers).
 * Draws the pool's two kinds of quads (decal_blend_state_set, then fx_quads_draw), then the
 * level's line records (level_text_records, the 52-byte records strings_free_level frees; level_text_count of
 * them): with the first section's world loaded and a record's two flags set, and its sphere in the camera's
 * frustum, it binds the record's raster (uploading the record's image to the texture cache first when the raster's
 * flag bit asks for it), pushes two ALPHA_1 values and draws the record's vertices as a line list. Near clip 0.5,
 * far clip 1000; the fog-free states are set before the loop and put back after it (verified from the words; the
 * roles of the records are inferred).
 * The nudges, all of them in the texture-upload packet at +0x180-+0x1dc, where the original's schedule and
 * registers come from the shape of its 128-bit words: the pins put the packet word, the two loaded words, the two
 * tags and the low half's 0x3f00000 in the original's registers. The empty asms take no instruction but give the
 * word the original's chain of dependences, which is what orders the two loads and the three constants as the
 * original has them (without them GCC puts each constant one slot after the load or shift it feeds).
 * The replays run only the first 25 of its 166 instructions (the early return), so only a match proves the rest.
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
    register u128 word asm("$2");           /* nudge: the packet word in the original's v0 */
    register unsigned int mlo asm("$6");    /* nudge: the low half's 0x3f00000 in the original's a2 */
    unsigned int msk;                       /* nudge: the high half's 0xffffffe0, see the empty asm below */
    register unsigned int w1 asm("$5");     /* nudge: the first loaded word in the original's a1 */
    register unsigned int w0 asm("$4");     /* nudge: the second loaded word in the original's a0 */
    register unsigned long hi asm("$6");    /* nudge: the packet's tag word in the original's a2 */
    unsigned long long lo;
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
            lo = 0x1000000000008001UL;
            hi = 14UL;
            MAKE128(word, hi, lo);
            *((u128 *)dma_cursor)++ = word;
            __asm__ volatile("" : "=r"(word) : "0"(word));
            mlo = 0x3f00000;
            w1 = word_1;
            w0 = word_0;
            /* nudge: the high mask keeps a register copy of its own, one dependence deeper than the load it feeds,
               which is what makes the original's `lui v0,0xffff` come out before the two loads */
            msk = 0xffffffe0U;
            asm("" : "=&r"(msk) : "0"(msk));
            /* nudge: two empty asm nodes on the first masked half put its chain one and two levels deeper, so
               `lui a2,0x3f0` and the load of word_0 tie and go before `and a1,a1,a2` as in the original */
            { unsigned long long x = w1 & mlo;
              unsigned long long t, u;
              unsigned int y;
              y = w0 & msk;
              asm("" : "=&r"(t) : "0"(x));
              asm("" : "=&r"(u) : "0"(t));
              /* nudge: the tag's `addiu a2,zero,22` needs two levels of its own to come out before the shift */
              hi = 22UL;
              asm("" : "=&r"(hi) : "0"(hi));
              asm("" : "=&r"(hi) : "0"(hi));
              lo = u | ((unsigned long long)y << 32); }
            MAKE128(word, hi, lo);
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
