typedef struct { float x, y, z; } RwV3d;
struct Hit { RwV3d point; int pad0; RwV3d normal; int pad1; float t; int unk; int surface; };
struct Sector { char p0[100]; void *world; char p68[148 - 104]; unsigned short flags; char p96[176 - 150]; };
extern struct Sector *g_sectors;
int collision_trace_world(void *, RwV3d *, RwV3d *, struct Hit *);

int collision_trace_ray_surface(RwV3d *from, RwV3d *to, RwV3d *out_normal, RwV3d *out_point,
                                float *out_t, int *out_surface, int world_only, int start)
{
    struct Hit hit;
    RwV3d a, b;
    int found;
    unsigned int i;

    hit.unk = 0;
    found = 0;
    i = 0;
    if (!world_only) {
        if (start != -1) {
            i = start;
            if ((g_sectors[i].flags & 8) && g_sectors[i].world) {
                a.x = from->x; a.y = from->y; a.z = from->z;
                b.x = to->x; b.y = to->y; b.z = to->z;
                found = collision_trace_world(g_sectors[i].world, &a, &b, &hit);
            }
            if (!found) i = 0;
        }
        if (!found) {
            while (!found && i < 30) {
                if ((g_sectors[i].flags & 8) && g_sectors[i].world) {
                    a.x = from->x; a.y = from->y; a.z = from->z;
                    b.x = to->x; b.y = to->y; b.z = to->z;
                    found = collision_trace_world(g_sectors[i].world, &a, &b, &hit);
                }
                if (!found) i++;
            }
        }
    }
    if (!found) {
        a.x = from->x; a.y = from->y; a.z = from->z;
        b.x = to->x; b.y = to->y; b.z = to->z;
        found = collision_trace_world(g_sectors[31].world, &a, &b, &hit);
        if (!found) return 0;
    }
    out_point->x = hit.point.x; out_point->y = hit.point.y; out_point->z = hit.point.z;
    out_normal->x = hit.normal.x; out_normal->y = hit.normal.y; out_normal->z = hit.normal.z;
    if (out_t) *out_t = hit.t;
    if (out_surface) *out_surface = hit.surface;
    return 1;
}
