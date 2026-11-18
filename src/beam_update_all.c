/* beam_update_all 0x1c5a28: one update of the 32 beams (800 bytes each at
 * 0x38c4c0). A live beam (life, +0x60) loses one update, moves its texture
 * phase (the phase at +0x58 by the record's scroll (+0x5c) / 30, wrapped into
 * 0 to 1) and adds its fade (+0x88) to its alpha (+0x74): an alpha of 0 or
 * less ends the beam, one above 255 is held at 255. It then writes the 18
 * vertices of its draw (+0x8c, SparkVertex): a camera-facing square at each
 * end of the beam, its corners start_width (or end_width, +0x10 and +0x30)
 * along the view's right and up axes out, only when the record's +0x40 word
 * is set, then the body between them, `repeat` (+0x54) wide, each end's width
 * direction the cross of the beam axis with the vector from the camera eye to
 * that end, its u from the phase on to the phase plus the beam's length and
 * its v from the row (+0x50) to the row + 0.5. A square's texture coordinates
 * run over 0 to 0.25 (the far end's starting at its +0x34 word, with its
 * +0x38 word as the v base); the vertices are 12 for the two caps then 6 for
 * the body (verified from the words: the twelve start at +0x8c, the six at
 * +0x23c, which is what beam_draw_all draws, 12 then 6 as triangle lists). */
#include "fx.h"
#include "camera.h"
#include "sound.h"

/* The unit vector *n on VU0, as this function's own code does it (vrsqrt;
 * verified from the words). */
static void beam_normalize(RwV3d *n)
{
    float t[4] __attribute__((aligned(16)));

    t[0] = n->x; t[1] = n->y; t[2] = n->z; t[3] = 0.0f;
    __asm__ __volatile__(
        "lqc2 $vf5, %0\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, %0"
        : "=m"(*(Vec4f *)t) : "0"(*(Vec4f *)t));
    n->x = t[0]; n->y = t[1]; n->z = t[2];
}

/* The length of to - from on VU0, the subtraction and the square sum there as
 * the original does them, and its vsqrt read back out of the Q register
 * (verified from the words). */
static float beam_length(RwV3d *from, RwV3d *to)
{
    float r;

    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $8, $vi22\n\t"
        "mtc1 $8, %0"
        : "=f"(r) : "r"(from), "r"(to) : "$8");
    return r;
}

/* One of the beam's draw vertices: its colour now, its texture coordinates,
 * and `off` (the width direction at that end) added to `base`. */
static void beam_vertex(SparkVertex *v, Beam *beam, RwV3d *base, RwV3d *off,
                        float u, float tv)
{
    RwV3d p;

    v->colour[0] = beam->colour[0];
    v->colour[1] = beam->colour[1];
    v->colour[2] = beam->colour[2];
    v->colour[3] = beam->colour[3];
    v->u = u;
    v->v = tv;
    p.x = off->x + base->x;
    p.y = off->y + base->y;
    p.z = off->z + base->z;
    v->position = p;
}

/* The four corners of a cap `w` wide, along the view's right and up axes:
 * of the square's half diagonals, -right + up, -right - up, right - up and
 * right + up. */
static void beam_cap_offsets(RwV3d *off, float w, RwV3d *right, RwV3d *up)
{
    float nw = -w;

    off[0].x = nw * right->x + w * up->x;
    off[0].y = nw * right->y + w * up->y;
    off[0].z = nw * right->z + w * up->z;
    off[1].x = nw * right->x - w * up->x;
    off[1].y = nw * right->y - w * up->y;
    off[1].z = nw * right->z - w * up->z;
    off[2].x = w * right->x - w * up->x;
    off[2].y = w * right->y - w * up->y;
    off[2].z = w * right->z - w * up->z;
    off[3].x = w * right->x + w * up->x;
    off[3].y = w * right->y + w * up->y;
    off[3].z = w * right->z + w * up->z;
}

void beam_update_all(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        Beam *beam = &beams[i];
        SparkVertex *v = beam->vertices;
        RwV3d right, up, off[4], d, from_eye, to_eye, eye, eye2, n, n1, n2;
        RwV3d side1, side2, neg1, neg2;
        float *view;
        float phase, alpha, w, length, u1, row, tv;
        float *phase_word = (float *)&beam->zero_58;    /* +0x58 holds a float; fx.h names it as an int */

        if (beam->life <= 0)
            continue;
        beam->life--;
        phase = *phase_word + beam->scroll * (1.0f / 30.0f);
        if (phase > 1.0f)
            phase = phase - (int)phase;
        else if (phase < 0.0f)
            phase = 1.0f - (phase - (int)phase);
        *phase_word = phase;
        alpha = beam->colour[3] + beam->fade;
        beam->colour[3] = alpha;
        if (alpha <= 0.0f) {
            beam->life = 0;
            continue;
        }
        if (alpha > 255.0f)
            beam->colour[3] = 255.0f;

        /* the caps: a camera-facing square at each end */
        if (beam->wide) {
            float z0, z1, q2;

            view = &game_camera.view[0][0];
            right.x = view[0]; right.y = view[4]; right.z = view[8];
            up.x = view[1]; up.y = view[5]; up.z = view[9];
            z0 = *(float *)&beam->zero_38;   /* +0x38 holds a float; fx.h names it as an int */
            z1 = z0 + 0.25f;
            q2 = beam->quarter_b + 0.25f;
            beam_cap_offsets(off, beam->start_width, &right, &up);
            beam_vertex(&v[0], beam, &beam->start, &off[1], 0.0f, 0.0f);
            beam_vertex(&v[1], beam, &beam->start, &off[2], 0.25f, 0.0f);
            beam_vertex(&v[2], beam, &beam->start, &off[0], 0.0f, 0.25f);
            beam_vertex(&v[3], beam, &beam->start, &off[2], 0.25f, 0.0f);
            beam_vertex(&v[4], beam, &beam->start, &off[3], 0.25f, 0.25f);
            beam_vertex(&v[5], beam, &beam->start, &off[0], 0.0f, 0.25f);
            beam_cap_offsets(off, beam->end_width, &right, &up);
            beam_vertex(&v[6], beam, &beam->end, &off[1], beam->quarter_b, z0);
            beam_vertex(&v[7], beam, &beam->end, &off[2], q2, z0);
            beam_vertex(&v[8], beam, &beam->end, &off[0], beam->quarter_b, z1);
            beam_vertex(&v[9], beam, &beam->end, &off[2], q2, z0);
            beam_vertex(&v[10], beam, &beam->end, &off[3], q2, z1);
            beam_vertex(&v[11], beam, &beam->end, &off[0], beam->quarter_b, z1);
        }

        /* the body: a ribbon from the start to the end */
        d.x = beam->end.x - beam->start.x;
        d.y = beam->end.y - beam->start.y;
        d.z = beam->end.z - beam->start.z;
        camera_eye_position(&eye, &game_camera);
        from_eye.x = beam->start.x - eye.x;
        from_eye.y = beam->start.y - eye.y;
        from_eye.z = beam->start.z - eye.z;
        camera_eye_position(&eye2, &game_camera);
        to_eye.x = beam->end.x - eye2.x;
        to_eye.y = beam->end.y - eye2.y;
        to_eye.z = beam->end.z - eye2.z;
        n.x = d.y * from_eye.z - d.z * from_eye.y;
        n.y = d.z * from_eye.x - d.x * from_eye.z;
        n.z = d.x * from_eye.y - d.y * from_eye.x;
        beam_normalize(&n);
        n1 = n;
        n.x = d.y * to_eye.z - d.z * to_eye.y;
        n.y = d.z * to_eye.x - d.x * to_eye.z;
        n.z = d.x * to_eye.y - d.y * to_eye.x;
        beam_normalize(&n);
        n2 = n;
        length = beam_length(&beam->start, &beam->end);
        w = beam->repeat;
        side1.x = w * n1.x; side1.y = w * n1.y; side1.z = w * n1.z;
        neg1.x = -side1.x; neg1.y = -side1.y; neg1.z = -side1.z;
        side2.x = w * n2.x; side2.y = w * n2.y; side2.z = w * n2.z;
        neg2.x = -side2.x; neg2.y = -side2.y; neg2.z = -side2.z;
        u1 = phase + length;
        row = beam->row;
        tv = row + 0.5f;
        beam_vertex(&v[12], beam, &beam->start, &side1, phase, row);
        beam_vertex(&v[13], beam, &beam->end, &side2, u1, row);
        beam_vertex(&v[14], beam, &beam->start, &neg1, phase, tv);
        beam_vertex(&v[15], beam, &beam->end, &side2, u1, row);
        beam_vertex(&v[16], beam, &beam->end, &neg2, u1, tv);
        beam_vertex(&v[17], beam, &beam->start, &neg1, phase, tv);
    }
}
