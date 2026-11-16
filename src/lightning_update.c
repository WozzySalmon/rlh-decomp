/* lightning_update 0x1d3820: one update of a Lightning actor: turns the loop sound on and off with its two trigger
 * flags, moves the lit window along its path, and when the flicker phase passes 1 spawns a bolt for each lit path
 * segment; with damage on, hits and pushes off every actor a segment meets. */
#include "lightning.h"
#include "actor_kind.h"
#include "bolt.h"
#include "body.h"
#include "path.h"
#include "platform.h"
#include "player.h"
#include "system.h"

void lightning_update(Actor *actor)
{
    LightningData *d = LIGHTNING(actor);
    int on = 0;
    int count;
    int reply = 0;     /* the slot message 0x71 answers in; the original never clears it between segments */
    int node_index;
    float t;
    BoltColour core, edge;
    PathNode *node, *link, *prev;

    if (trigger_get(d->trigger_a)) {
        if (trigger_get(d->trigger_b))
            on = 1;
    }
    if (on) {
        if (!d->was_on) {
            d->sound = actor_play_sound(0x1b7, actor, 0, lightning_sound_volume, 0.0f, 0);
            d->head = 0.0f;
        }
    } else if (d->was_on) {
        actor_sound_stop(d->sound, lightning_sound_fade);
        d->tail = 0.0f;
    }
    {
        float head = d->head + d->window_speed;
        float tail = d->tail + d->window_speed;
        float phase = d->phase + d->flicker_rate;

        d->was_on = on;
        d->head = head;
        d->tail = tail;
        d->phase = phase;
        if (1000.0f < head && 1000.0f < tail) {
            d->tail = tail - 500.0f;
            d->head = head - 500.0f;
        }
    }
    count = 0;
    if (1.0f <= d->phase) {
        float phase = d->phase;

        do {
            phase = phase - 1.0f;
            count++;
            d->phase = phase;
        } while (1.0f <= phase);
    }
    core.rgba[3] = d->colour_a[0].value;
    core.rgba[2] = d->colour_a[1].value;
    core.rgba[1] = d->colour_a[2].value;
    core.rgba[0] = d->colour_a[3].value;
    edge.rgba[3] = d->colour_b[0].value;
    edge.rgba[2] = d->colour_b[1].value;
    edge.rgba[1] = d->colour_b[2].value;
    edge.rgba[0] = d->colour_b[3].value;
    node_index = d->path;
    if (node_index == -1)
        return;
    node = path_node_by_index(node_index);
    link = path_first_link(node, 0);
    if (!link)
        return;
    {
        float head = d->head;     /* the window, shifted down by one for each segment passed */
        float tail = d->tail;

        for (;;) {
            RwV3d a, b, p40, p50;
            int draw = 1, stop = 0;

            a = node->pos;
            b = link->pos;
            if (d->tail < d->head) {
                if (tail < 0.0f) {
                    p40 = a;
                } else if (tail < 1.0f) {
                    float dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z;
                    p40.x = tail * dx + a.x;
                    p40.y = tail * dy + a.y;
                    p40.z = tail * dz + a.z;
                } else {
                    draw = 0;
                }
                if (head < 0.0f) {
                    stop = 1;
                } else if (head < 1.0f) {
                    float dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z;
                    p50.x = head * dx + a.x;
                    p50.y = head * dy + a.y;
                    p50.z = head * dz + a.z;
                } else {
                    p50 = b;
                }
            } else if (head < 0.0f) {
                p50 = b;
                if (tail < 0.0f) {
                    p40 = a;
                } else if (tail < 1.0f) {
                    float dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z;
                    p40.x = tail * dx + a.x;
                    p40.y = tail * dy + a.y;
                    p40.z = tail * dz + a.z;
                } else {
                    draw = 0;
                }
            } else {
                p40 = a;
                if (head < 1.0f) {
                    float dx = b.x - a.x, dy = b.y - a.y, dz = b.z - a.z;
                    p50.x = head * dx + a.x;
                    p50.y = head * dy + a.y;
                    p50.z = head * dz + a.z;
                } else {
                    p50 = b;
                }
            }
            prev = node;
            if (stop) {
                draw = 0;
                link = 0;
            } else {
                PathNode *next;

                head = head - 1.0f;
                tail = tail - 1.0f;
                node = link;
                next = path_first_link(node, prev);
                link = (next != prev) ? next : 0;
            }
            if (draw) {
                if (d->damage_on) {
                    RwV3d start, end, point, normal;
                    Actor *hit = 0;

                    start = p40;
                    end = p50;
                    lightning_segment_hit(actor, &start, &end, &hit, &point, &normal);
                    if (hit) {
                        int data[3];

                        data[0] = (int)d->damage;
                        data[1] = 2;
                        data[2] = 0x446;
                        actor_send_message(hit, actor, MSG_IS_DOWN, (int)&reply, 0);
                        if (!reply && (hit->kind - KIND_PLAYER < 2U || (hit->kind == KIND_CREATURE && hit->type != 0x29))) {
                            RwV3d *hp, *lp;
                            RwV3d pos, closest, push;
                            float v[4] __attribute__((aligned(16)));
                            float radius;

                            actor_send_message(hit, actor, MSG_HIT, (int)data, 0);
                            hp = hit->attach ? actor_target_position(hit->attach) : &hit->pos;
                            pos.x = hp->x;
                            pos.y = hp->y;
                            pos.z = hp->z;
                            t = segment_param_xz(&start, &end, &pos);
                            {
                                float dx = end.x - start.x;
                                float dy = end.y - start.y;
                                float dz = end.z - start.z;

                                (void)dy;
                                closest.x = start.x + t * dx;
                                closest.y = pos.y;
                                closest.z = start.z + t * dz;
                            }
                            v[0] = pos.x - closest.x;
                            v[1] = pos.y - pos.y;
                            v[2] = pos.z - closest.z;
                            v[3] = 0.0f;
                            __asm__ __volatile__(
                                "lqc2 $vf5, 0(%0)\n\t"
                                "vmul.xyz $vf4, $vf5, $vf5\n\t"
                                "vaddy.x $vf4, $vf4, $vf4\n\t"
                                "vaddz.x $vf4, $vf4, $vf4\n\t"
                                "vrsqrt Q, $vf0w, $vf4x\n\t"
                                "vwaitq\n\t"
                                "vmulq.xyz $vf5, $vf5, Q\n\t"
                                "vnop\n\t"
                                "sqc2 $vf5, 0(%0)"
                                : : "r"(v) : "memory");
                            radius = ((Body *)hit->body)->radius + 0.05f;
                            push.x = v[0] * radius;
                            push.y = v[1] * radius;
                            push.z = v[2] * radius;
                            lp = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                            hit->last_pos.x = lp->x;
                            hit->flags2 |= 0x40000;
                            hit->last_pos.y = lp->y;
                            hit->last_pos.z = lp->z;
                            pos.x = closest.x + push.x;
                            pos.y = closest.y + push.y;
                            pos.z = closest.z + push.z;
                            actor_set_body_position(hit, &pos);
                        }
                    }
                }
                {
                    int n = count;

                    while (n-- > 0) {
                        int h = bolt_spawn();

                        bolt_set_endpoints(h, &p40, &p50);
                        bolt_set_shape(h, d->shape);
                        bolt_set_step_base(h, d->step_base);
                        bolt_set_jitter(h, d->jitter);
                        bolt_set_life(h, d->life / 30.0f);
                        bolt_set_core_colour(h, &core);
                        bolt_set_edge_colour(h, &edge);
                        bolt_set_half_width(h, d->half_width);
                    }
                }
            }
            if (!link)
                break;
        }
    }
}
