/* flashes_draw 0x1bdf30: draws the particle bursts and then the flash records
 * as immediate-mode quads, six vertices each, into one batch buffer that it
 * transforms and draws as a triangle list whenever the raster changes or the
 * batch fills at 300 vertices.
 * A burst's particles whose life is left are drawn with the burst's texture
 * coordinates (u, v) to (u + 1/4, v + 1/4), or, for a burst with a texture
 * atlas (locked cells), with the coordinates of the atlas cell the particle's
 * age picks, to (u + 1/8, v + 1/8). The flash records fade their alpha by their
 * fresh counter before they are drawn. The render states are the blend ones,
 * the bound raster is kept in a local, and the registers it binds are opened
 * and closed around the whole pass.
 * The quad at 1792 (315 degrees) is the flash records' upright one. Verified
 * from the words; the states' meanings are open.
 *
 * Why it is written this way (each verified from the original's words, 2026-11-13):
 * - Its frame is 256 bytes: it keeps five float registers ($f20 to $f24). The flash
 *   loop reads the record's four floats (+0x2c to +0x38) into four of them before the
 *   batch test, which is why they are locals read there (f2c .. f38). With them read at
 *   the call the frame was 240 and every function called from here ran 0x10 higher.
 * - The two 16-byte locals at sp+0 and sp+16 are the quad's position and colour in the
 *   burst loop (position at sp+0) and the colour and position in the flash loop (colour at
 *   sp+0); they are two Vec4f, one name for each place, and the positions are copied a
 *   float at a time.
 * - The bursts and flash records are read through a pointer variable and an index: the
 *   original keeps the array's address in a register and multiplies i by the record size
 *   at every use (a bare array name folds the record's offset into the address instead).
 * - The flash loop's raster is set from the burst array's record i, not the flash record
 *   (the original does this: it reads +0x30 of particle_bursts + 0xa0 * i). */
#include "renderware.h"
#include "burst.h"
#include "hud.h"
#include "camera.h"
#include "screen.h"

void flashes_draw(void)
{
    Im3DVertex *verts;
    int vertices;
    int raster;
    /* nudge: the original compares the bound raster through $t1 (`lw t1,40(sp)` at +0xfc), and $t1
     * still holds that value when the function returns; the function after it in the draw pass
     * (beam_draw_all, by fx_draw_shot_effects' tail call) copies $t1 into a draw packet's unused word
     * (scratchpad 0x70000118), which swap_check compares. GCC picks another register for the same
     * reload ($a0 or $a1), so the packet word came out different (u0088634-C2D06b update 140). The
     * copy is named $9 here. It is set and read in one expression, with no call between, so no value
     * lives across a call in a caller-saved register. */
    register int cmp_raster asm("$9");
    int i, j;
    Vec4f quad_a;
    Vec4f quad_b;
    float u, v;
    float u1, v1;
    float f2c, f30, f34, f38;
    ParticleBurst *bursts;
    FlashRecord *flashes;

    gs_reg_set(1, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    vertices = 0;
    raster = 0;
    verts = flash_vertices;
    bursts = particle_bursts;
    for (i = 0; i < 256; i++) {
        BurstParticle *p;

        if (!bursts[i].stamp)
            continue;
        p = bursts[i].particles;
        u = bursts[i].arg_b;
        v = bursts[i].arg_c;
        u1 = u + 0.25f;
        v1 = v + 0.25f;
        for (j = 0; j < bursts[i].count; j++) {
            if (j > 0)
                p++;
            cmp_raster = raster;
            if (vertices >= 300 || bursts[i].raster != (void *)cmp_raster) {
                if (vertices > 0) {
                    if (rw_im3d_transform(flash_vertices, vertices, 0, 1)) {
                        RwIm3DRenderPrimitive(3);
                        RwIm3DEnd();
                    }
                    verts = flash_vertices;
                    vertices = 0;
                }
                RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)bursts[i].raster);
                raster = (int)bursts[i].raster;
            }
            if (p->life <= 0)
                continue;
            if (bursts[i].locked > 0) {
                float cell_f = (float)(p->life_start - p->life) / (float)p->life_start * (float)bursts[i].locked + 0.5f;
                int cell = (int)cell_f;

                if (cell > bursts[i].locked - 1)
                    cell = bursts[i].locked - 1;
                particle_atlas_cell(cell + bursts[i].atlas_first_cell, &u, &v);
                u1 = u + 0.125f;
                v1 = v + 0.125f;
            }
            quad_a.v[0] = p->position.x;
            quad_a.v[1] = p->position.y;
            quad_a.v[2] = p->position.z;
            quad_b = p->vec4;
            flash_quad_draw(verts, p->spin_a, (RwV3d *)&quad_a, &quad_b, (RwMatrix *)&game_camera.view[0][0],
                            p->current_size, u, v, u1, v1);
            verts += 6;
            vertices += 6;
        }
    }
    flashes = flash_records;
    for (i = 0; i < 16; i++) {
        FlashRecord *flash;

        if (flashes[i].fresh != 0)
            flashes[i].fresh--;
        if (flashes[i].stamp != update_counter) {
            if (flashes[i].stamp == update_counter - 1)
                flashes[i].fresh = 5;
            if (flashes[i].fresh == 0)
                continue;
        }
        flash = &flashes[i];
        f2c = *(float *)&flash->tex_u0;
        f30 = *(float *)&flash->tex_v0;
        f34 = flash->tex_u1;
        f38 = flash->tex_v1;
        if (vertices >= 300 || flash->raster != (void *)raster) {
            if (vertices > 0) {
                if (rw_im3d_transform(flash_vertices, vertices, 0, 1)) {
                    RwIm3DRenderPrimitive(3);
                    RwIm3DEnd();
                }
                verts = flash_vertices;
                vertices = 0;
            }
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)flash->raster);
            raster = (int)particle_bursts[i].raster;
        }
        quad_a.v[0] = (float)flash->colour[2];
        quad_a.v[1] = (float)flash->colour[1];
        quad_a.v[2] = (float)flash->colour[0];
        if (flash->fresh != 0) {
            if (flash->stamp == update_counter)
                quad_a.v[3] = (float)flash->colour[3] * (5.0f - (float)flash->fresh) / 5.0f;
            else
                quad_a.v[3] = (float)flash->colour[3] * (float)flash->fresh / 5.0f;
        } else {
            quad_a.v[3] = (float)flash->colour[3];
        }
        quad_b.v[0] = flash->position.x;
        quad_b.v[1] = flash->position.y;
        quad_b.v[2] = flash->position.z;
        /* tex_u0 and tex_v0 (+0x2c, +0x30) are cleared, not set, in flash_add, but they are the
         * quad's first texture corner and the original reads them as floats here: flash_quad_draw
         * takes all four fields as its u0, v0, u1, v1 (verified from its words). */
        flash_quad_draw(verts, 1792, (RwV3d *)&quad_b, &quad_a, (RwMatrix *)&game_camera.view[0][0], flash->strength,
                        f2c, f30, f34, f38);
        verts += 6;
        vertices += 6;
    }
    if (vertices > 0) {
        if (rw_im3d_transform(flash_vertices, vertices, 0, 1)) {
            RwIm3DRenderPrimitive(3);
            RwIm3DEnd();
        }
    }
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 1);
    gs_reg_set(1, 1);
}
