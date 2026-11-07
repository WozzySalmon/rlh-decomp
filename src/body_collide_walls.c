/* body_collide_walls 0x1a63b0: a body's move across the floor this
 * update (start -> pos) against the walls near it (the port's
 * findings.md, "Wall sweep"): a sweep through the world to the actor's
 * point, then the end pushed out of the walls in steps of 0.75 x radius
 * along the move, the remainder last. If the straight path to the
 * pushed-out end crosses a wall, the body goes back to its start and
 * keeps its slide. Flags2 bits say whether it met a wall and whether it
 * then moved under 0.01. */
#include "body.h"
#include "system.h"

#define MOVE_MIN 1e-6          /* squared, and the moved distance (doubles, verified) */
#define SLIDE_MIN 0.0001f
#define STUCK_UNDER 0.01f
#define PUSH_STEP 0.75f        /* x the radius (verified) */
#define SLIDE_UPDATES 10

typedef struct { float x, z, r; } Circle;   /* the push-out circle (x, z, radius; verified layout) */
typedef struct { float x, z; } Point2;

float body_radius(Actor *actor);
void wall_list_init(WallList *walls);
void wall_list_clear(WallList *walls);
void collision_gather_wall_segments(Actor *actor, RwV3d *at, WallList *walls, float step, float reach);
RwMatrix *path_point_position(void *attach);
int collision_sweep_world(RwV3d *from, WallList *walls, RwV3d *to, int flag,
                          float travel, float y, float top);
int collision_push_out_of_walls(Circle *c, WallList *walls);

void body_collide_walls(Body *b)
{
    Actor *actor = b->actor;
    float dx, dz, d2, len, left, radius, step, inv, ex, ez, moved = 0.0f, y, top;
    RwV3d from, to, *point, saved;
    Circle c;
    Point2 p, q, at;
    int walls, hit, count, i;

    b->travel = b->travel_start;
    if ((actor->flags & 0x2020001) != ACTOR_MOVED)
        goto clear;
    dx = b->pos.x - b->start.x;
    dz = b->pos.z - b->start.z;
    d2 = dx * dx + dz * dz;
    if ((double)d2 < MOVE_MIN)
        goto clear;
    len = vu0_sqrt(d2);
    left = len;
    b->travel += left;
    if (!body_walls_ready) {
        wall_list_init(&body_walls);
        body_walls_ready = 1;
    }
    wall_list_clear(&body_walls);
    radius = body_radius(b->actor);
    collision_gather_wall_segments(b->actor, &b->pos, &body_walls, b->step, radius + len);
    walls = body_walls.count;
    from.x = b->frame->pos.x + b->offset.x;
    from.y = b->frame->pos.y + b->offset.y;
    from.z = b->frame->pos.z + b->offset.z;
    y = b->pos.y;
    point = b->actor->attach ? &path_point_position(b->actor->attach)->pos : &b->actor->body_pos;
    to = *point;
    top = 0.0f < to.y ? y + b->step : y - b->step;
    hit = collision_sweep_world(&from, &body_walls, &to, b->sweep_flag != 0, b->travel, y, top);

    if (body_walls.count > 0) {
        actor = b->actor;
        actor->wall_point = to;
        inv = 1.0f / len;
        step = radius * PUSH_STEP;
        dx *= inv;
        dz *= inv;
        c.x = b->start.x;
        c.z = b->start.z;
        c.r = radius;
        if (0.0f < len) {
            do {
                if (step < left) {
                    c.x += step * dx;
                    c.z += step * dz;
                } else {
                    c.x += left * dx;
                    c.z += left * dz;
                }
                left -= step;
                collision_push_out_of_walls(&c, &body_walls);
            } while (0.0f < left);
        }
        saved = b->slide;
        ex = c.x - b->pos.x;
        ez = c.z - b->pos.z;
        count = b->slide_count;
        at.x = b->pos.x;
        at.z = b->pos.z;
        moved = fpu_sqrt(ex * ex + ez * ez);
        if (SLIDE_MIN < moved) {
            b->slide.x = ex;
            b->slide.y = 0.0f;
            b->slide_count = SLIDE_UPDATES;
            b->slide.z = ez;
            b->pos.x = c.x;
            b->pos.z = c.z;
            b->slide.x /= moved;
            b->slide.z /= moved;
            for (i = 0; i < walls; i++) {
                p.x = b->pos.x;
                p.z = b->pos.z;
                q.x = b->start.x;
                q.z = b->start.z;
                if (segment_cross_2d((RwV3d *)&body_walls.seg[i].ax, (RwV3d *)&body_walls.seg[i].bx,
                                     (RwV3d *)&p, (RwV3d *)&q, (float *)&at)) {
                    b->slide_count = count;
                    b->pos = b->start;
                    moved = 0.0f;
                    b->slide = saved;
                    if (count > 0)
                        b->slide_count = count - 1;
                    break;
                }
            }
        } else {
            moved = 0.0f;
            if (b->slide_count > 0)
                b->slide_count--;
        }
    }

    if ((double)moved > MOVE_MIN && hit) {
        unsigned int f;

        actor = b->actor;
        f = actor->flags2 | ACTOR2_MET_WALL;
        actor->flags2 = f;
        if (vu0_distance(&b->pos, &b->start) < STUCK_UNDER)
            actor->flags2 = f | ACTOR2_WALL_STUCK;
        else
            actor->flags2 = f & ~ACTOR2_WALL_STUCK;
        return;
    }
    actor = b->actor;
clear:
    actor->flags2 &= ~(ACTOR2_MET_WALL | ACTOR2_WALL_STUCK);
}
