/* sway_apply_to_mesh 0x19f268: byte for byte the original's (match_check.py: MATCH, 2026-11-13, the mesh branch's
 * five loads into named temps with its stores in the original's order, phase_a stated before phase_b, no count>0
 * test (the loop's own test is the original's), the sine indices named ia/ib so GCC does not fold each into its
 * phase's register, and the store of RpGeometryUnlock's result).
 * Moves a mesh's vertices along their normals by the change of two sine waves (phases from the tick, per-vertex
 * offsets from a byte table); a welded vertex copies the position of the one it is welded to. */
#include "sway.h"
#include "model.h"


void sway_apply_to_mesh(void *clump, SwayRecord *sway)
{
    void *geometry;
    int count;
    RwV3d *positions, *normals;
    int phase_a, phase_b, i, ok;

    if (!clump)
        return;
    if (sway->mesh) {
        char *g = *(char **)((char *)sway->mesh + 0x18);   /* the geometry (inferred) */
        char *morph = *(char **)(g + 0x68);                /* its first morph target (inferred) */
        int n = *(int *)(g + 0x14);                        /* the vertex count (from the words) */
        RwV3d *nm = *(RwV3d **)(morph + 0x18);
        RwV3d *p = *(RwV3d **)(morph + 0x14);

        count = n;
        normals = nm;
        positions = p;
        geometry = g;
        ok = 1;
    } else {
        ok = model_mesh_arrays(clump, &geometry, &count, (void **)&positions, (void **)&normals,
                               0, 0, 0, 0, 0);
    }
    if (!ok)
        return;
    phase_a = (int)((float)sway->tick * sway->rate_a);
    phase_b = (int)((float)sway->tick * sway->rate_b);
    if (!RpGeometryLock(geometry, 2))
        return;
    if (positions && normals) {                 /* count <= 0 runs no pass either way */
        for (i = 0; i < count; i++) {
            if (sway->weld[i] == i) {
                int idx = i & 0x1ff;
                int a = sway_phase_table[idx] * 4 + phase_a;
                int ia = a % 1024;              /* named: the original keeps the phase's index (from the words) */
                int b = sway_phase_table[0x1ff - idx] * 4 + phase_b;
                int ib = b % 1024;
                float previous = sway->last[i];
                float now = sway_sine_table[ia] * sway->amplitude
                          + sway_sine_table[ib] * (sway->amplitude * 0.25f);
                float delta;

                sway->last[i] = now;
                delta = now - previous;
                positions[i].x += delta * normals[i].x;
                positions[i].y += delta * normals[i].y;
                positions[i].z += delta * normals[i].z;
            } else {
                positions[i] = positions[sway->weld[i]];
            }
        }
    }
    /* the original keeps the result's store into the geometry slot (the word after the call) */
    geometry = RpGeometryUnlock(geometry);
}
