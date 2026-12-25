/* flashes_draw 0x1bdf30: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since the flash records'
 * pointer is assigned at the top of the flash loop's body (both loops' array bases are built in that loop's
 * preheader, and this is where the original builds them, its two lui of flash_records first), and
 * flash_quad_draw's matrix is its last parameter).
 * Draws the particle bursts and then the flash records
 * as immediate-mode quads, six vertices each, into one batch buffer that it
 * transforms and draws as a triangle list whenever the raster changes or the
 * batch fills at 300 vertices.
 * A burst's particles whose life is left are drawn with the burst's texture
 * coordinates (u, v) to (u + 1/4, v + 1/4), or, for a burst with a texture
 * atlas (cell_count), with the coordinates of the atlas cell the particle's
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
 *   (the original does this: it reads +0x30 of particle_bursts + 0xa0 * i).
 * - The flash records' pointer is assigned at the top of the flash loop's body, not before the
 *   loop: both loops' array bases are built in that loop's preheader, and this is where the
 *   original builds them (its two `lui`s with flash_records' first, then the two `addiu`s with
 *   particle_bursts' first; verified: with the assignment before the loop the two `lui`s come
 *   out the other way round, 2 words, and nothing else moves). */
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
    int cmp_raster;
    int i, j;
    Vec4f quad_a;
    Vec4f quad_b;
    float u, v;
    float u1, v1;
    float f2c, f30, f34, f38;
    int fresh;
    int spin;
    RwV3d *fp;
    ParticleBurst *bursts;
    RwMatrix *view = (RwMatrix *)&game_camera.view[0][0];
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
        u = bursts[i].tex_u;
        v = bursts[i].tex_v;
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
            if (bursts[i].cell_count > 0) {
                float cell_f = (float)(p->life_start - p->life) / (float)p->life_start * (float)bursts[i].cell_count + 0.5f;
                int cell = (int)cell_f;

                if (cell > bursts[i].cell_count - 1)
                    cell = bursts[i].cell_count - 1;
                particle_atlas_cell(cell + bursts[i].atlas_first_cell, &u, &v);
                u1 = u + 0.125f;
                v1 = v + 0.125f;
            }
            quad_a.v[0] = p->position.x;
            quad_a.v[1] = p->position.y;
            quad_a.v[2] = p->position.z;
            spin = p->spin_a;
            quad_b = p->colour;
            flash_quad_draw(verts, spin, (RwV3d *)&quad_a, &quad_b,
                            p->current_size, u, v, u1, v1, view);
            verts += 6;
            vertices += 6;
        }
    }
    for (i = 0; i < 16; i++) {
        FlashRecord *flash;

        flashes = flash_records;

        if (flashes[i].fresh != 0)
            flashes[i].fresh--;
        if (update_counter != flashes[i].stamp) {
            if (flashes[i].stamp == update_counter - 1)
                flashes[i].fresh = 5;
            if (flashes[i].fresh == 0)
                continue;
        }
        flash = &flashes[i];
        f2c = *(float *)&flashes[i].tex_u0;
        f30 = *(float *)&flashes[i].tex_v0;
        f34 = flashes[i].tex_u1;
        f38 = flashes[i].tex_v1;
        if (vertices >= 300 || flashes[i].raster != (void *)raster) {
            if (vertices > 0) {
                if (rw_im3d_transform(flash_vertices, vertices, 0, 1)) {
                    RwIm3DRenderPrimitive(3);
                    RwIm3DEnd();
                }
                verts = flash_vertices;
                vertices = 0;
            }
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER, (int)flash->raster);
            raster = (int)((ParticleBurst *)particle_bursts)[i].raster;
        }
        quad_a.v[0] = (float)flash->colour[2];
        quad_a.v[1] = (float)flash->colour[1];
        quad_a.v[2] = (float)flash->colour[0];
        fresh = flashes[i].fresh;
        if (fresh != 0) {
            if (flashes[i].stamp == update_counter)
                quad_a.v[3] = (float)flash->colour[3] * (5.0f - (float)fresh) / 5.0f;
            else
                quad_a.v[3] = (float)flash->colour[3] * (float)fresh / 5.0f;
        } else {
            quad_a.v[3] = (float)flash->colour[3];
        }
        quad_b.v[0] = flash->position.x;
        fp = &flash->position;
        quad_b.v[1] = fp->y;
        quad_b.v[2] = fp->z;
        /* +0x2c and +0x30 hold no float (flash_add clears them) but the original reads them as
         * floats here, and flash_quad_draw takes them as floats (verified from its words). */
        flash_quad_draw(verts, 1792, (RwV3d *)&quad_b, &quad_a, flash->strength,
                        f2c, f30, f34, f38, view);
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
