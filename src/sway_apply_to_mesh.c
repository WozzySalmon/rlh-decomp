/* sway_apply_to_mesh 0x19f268: moves a mesh's vertices along their normals by the change of two sine waves (phases from the tick, per-vertex offsets from a byte table); a welded vertex copies the position of the one it is welded to. */
#include "sway.h"

int model_mesh_arrays(void *clump, void **geometry, int *count, void **positions, void **normals,
                      int a5, int a6, int a7, int a8, int a9);
void *RpGeometryLock(void *geometry, int flags);
void *RpGeometryUnlock(void *geometry);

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

        geometry = g;
        count = *(int *)(g + 0x14);                        /* vertex count */
        positions = *(RwV3d **)(morph + 0x14);
        normals = *(RwV3d **)(morph + 0x18);
        ok = 1;
    } else {
        ok = model_mesh_arrays(clump, &geometry, &count, (void **)&positions, (void **)&normals,
                               0, 0, 0, 0, 0);
    }
    if (!ok)
        return;
    phase_b = (int)((float)sway->tick * sway->rate_b);
    phase_a = (int)((float)sway->tick * sway->rate_a);
    if (!RpGeometryLock(geometry, 2))
        return;
    if (positions && normals && count > 0) {
        for (i = 0; i < count; i++) {
            if (sway->weld[i] == i) {
                int idx = i & 0x1ff;
                int a = sway_phase_table[idx] * 4 + phase_a;
                int b = sway_phase_table[0x1ff - idx] * 4 + phase_b;
                float previous = sway->last[i];
                float now = sway_sine_table[a % 1024] * sway->amplitude
                          + sway_sine_table[b % 1024] * (sway->amplitude * 0.25f);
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
    RpGeometryUnlock(geometry);
}
