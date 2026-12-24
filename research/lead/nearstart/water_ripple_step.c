/* water_ripple_step 0x1e46d0: UNCHECKED (match_check.py: NO MATCH, 536 words differ, ours 647 words, original 649;
 * two instructions short, so what follows is shifted: only about 9 differ in what they do. The original keeps the 1
 * it puts in at_rest in s0 across the memset, copies it to settled, then clears that with a movn; ours folds the two
 * into one sltiu).
 * One step of a water grid's ripple simulation. Each point pulls its eight neighbours
 * (four straight, four at 1/sqrt 2 of the coupling; a cylinder grid wraps its columns) towards its height into an
 * acceleration buffer; velocity += 0.02 acceleration, height += velocity + gain acceleration, then the model's
 * vertices are moved along the normal (a cylinder: scaled about its centre) and heights damped. Tracks the
 * amplitude and marks the grid at rest when every height is under 5e-5. Rebuilds the surface when asked, or when
 * it has just come to rest (verified). */
#include "water.h"

/* One point of the grid's mesh (16 bytes). */
typedef struct WaterPoint { float x, y, z, w; } WaterPoint;

#define GRID (water_grids + grid)

#define POINT(n) (((WaterPoint *)GRID->positions)[n])

/* Point `at` pulls its neighbour n, and is pulled back as much. */
#define PULL(n, strength) \
    pull = (heights[at] - heights[n]) * (strength); \
    GRID->accel[at] -= pull; \
    GRID->accel[n] += pull

void water_ripple_step(int grid_index, void *model, int unused, int force_rebuild)
{
    RpGeometry *geometry;
    RwV3d *points;
    int first;             /* the grid's number from 0; the original keeps it twice */
    int settled;
    int grid;
    float rate;
    float straight;
    float diagonal;
    float keep;
    float limit;
    float pull;
    float *heights;
    int at;
    int j;
    int quiet;
    int k;

    grid_index--;
    first = grid_index;
    if ((unsigned int)first >= WATER_GRID_SLOTS)
        return;
    if (!water_grids[first].used)
        return;
    grid = first;
    if (!GRID->mesh_ready && vec3_length_inline((RwV3d *)&game_camera) != 0.0f) {
        water_ripple_mesh(first + 1, model);
        GRID->mesh_ready = 1;
    } else if (GRID->at_rest) {
        return;
    }

    settled = 0;
    straight = GRID->coupling;
    keep = 1.0f - GRID->damping;
    diagonal = straight * 0.70710677f;
    rate = 0.02f;
    heights = GRID->heights;
    for (quiet = 0; quiet < GRID->vertex_count && __builtin_fabsf(heights[quiet]) < 5e-5f; quiet++)
        ;
    if (quiet == GRID->vertex_count) {
        GRID->at_rest = 1;
        memset(heights, 0, quiet * 4);
        settled = 1;
        if (force_rebuild)
            settled = 0;
        memset(GRID->velocity, 0, quiet * 4);
    }

    geometry = *(RpGeometry **)(*(char **)((char *)model + 8) - 0x28);
    points = geometry->morphTarget->verts;
    RpGeometryLock(geometry, 0x16);
    memset(GRID->accel, 0, GRID->vertex_count * 4);
    at = GRID->columns;
    for (j = 1; j < GRID->rows - 1; j++) {
        if (GRID->shape == 1) {      /* the first column's west neighbours are the last column's points */
            PULL(at - GRID->columns, straight);
            PULL(at + GRID->columns - 1, straight);
            PULL(at + GRID->columns, straight);
            PULL(at + 1, straight);
            PULL(at - GRID->columns + GRID->columns - 1, diagonal);
            PULL(at + GRID->columns + GRID->columns - 1, diagonal);
            PULL(at - GRID->columns + 1, diagonal);
            PULL(at + GRID->columns + 1, diagonal);
        }
        at++;
        for (k = 1; k < GRID->columns - 1; at++, k++) {
            PULL(at - GRID->columns, straight);
            PULL(at - 1, straight);
            PULL(at + GRID->columns, straight);
            PULL(at + 1, straight);
            PULL(at - GRID->columns - 1, diagonal);
            PULL(at + GRID->columns - 1, diagonal);
            PULL(at - GRID->columns + 1, diagonal);
            PULL(at + GRID->columns + 1, diagonal);
        }
        if (GRID->shape == 1) {      /* the last column's east neighbours are the first column's */
            PULL(at - GRID->columns, straight);
            PULL(at - 1, straight);
            PULL(at + GRID->columns, straight);
            PULL(at - GRID->columns + 1, straight);
            PULL(at - GRID->columns - 1, diagonal);
            PULL(at + GRID->columns - 1, diagonal);
            PULL(at - GRID->columns - GRID->columns + 1, diagonal);
            PULL(at + GRID->columns - GRID->columns + 1, diagonal);
        }
        at++;
    }

    limit = GRID->amplitude_limit;
    GRID->amplitude = 0.0f;
    for (at = 0; at < GRID->vertex_count; at++) {
        float height;

        GRID->velocity[at] += GRID->accel[at] * rate;
        GRID->heights[at] += GRID->velocity[at] + GRID->velocity_gain * GRID->accel[at];
        if (limit > 1e-6)
            height = heights[at] < limit ? heights[at] > -limit ? heights[at] : -limit : limit;
        else
            height = heights[at];
        if (height > GRID->amplitude)
            GRID->amplitude = height;
        if (GRID->shape != 1) {
            points[at].x = POINT(at).x + GRID->normal.x * height;
            points[at].y = POINT(at).y + GRID->normal.y * height;
            points[at].z = POINT(at).z + GRID->normal.z * height;
        } else {
            float scale = (height + GRID->offset) / GRID->offset;

            points[at].x = GRID->normal.x + (POINT(at).x - GRID->normal.x) * scale;
            points[at].y = POINT(at).y;
            points[at].z = GRID->normal.z + (POINT(at).z - GRID->normal.z) * scale;
        }
        GRID->heights[at] *= keep;
    }
    if (GRID->amplitude_limit > 1e-6)
        GRID->amplitude /= GRID->amplitude_limit;
    if (GRID->amplitude > 1.0f)
        GRID->amplitude = 1.0f;
    if (force_rebuild || settled)
        water_surface_rebuild(first + 1, model);
    RpGeometryUnlock(geometry);
}
