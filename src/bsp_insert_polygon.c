/* bsp_insert_polygon 0x187150: UNCHECKED (match_check.py: NO MATCH, 45 words differ, ours 1205 words, original
 * 1213; the final duplicate-check loop lacks the original's stack store of its unused error flag and uses
 * different registers).
 * The same/opposite case's list store is written through a BspPolygon ** view of polygon->next (the other alias set
 * stops GCC 2.9 swapping the two stores; verified by the instruction compare). The one-byte local keeps the original's
 * 16 bytes of frame padding and the argument's spill at 164(sp); without it the whole prologue and every stack offset
 * is 16 bytes short (verified the same way). The original's write of 4 to its dead error flag
 * inside the duplicate test needs a volatile local or an empty asm to survive this compiler; both are ruled out, so
 * that store is dropped here and only the list walk differs.
 * Inserts a triangle into the plane tree (verified from the words; the names of the cases are inferred).
 * A null node becomes a new node holding the triangle (bsp_node_init). Otherwise the triangle's three corners are measured
 * against the node's plane (distance = n . p - d, a distance within 0.01 of the plane counts as 0). If the triangle's plane
 * is the node's plane or its opposite (normal and d each within 0.01), it joins the node's polygon list. If no corner
 * is on the other side from another (s0*s1 and s0*s2 both >= 0) the whole triangle goes down the front link (+0x14) when the
 * distances sum below 0, else the link at +0x18. Otherwise it is cut: corner 0's side decides which link (s7) its piece
 * goes to and the other link (s8) is the opposite side; the cut edges are clipped with bsp_clip_vertex_at_plane (the node starts
 * with its plane, so it is passed as the plane) and the triangle becomes two pieces (a corner on the plane) or three
 * (every corner off it), each inserted below its side. The local copy of the triangle (with each corner a 0x24 byte vertex at
 * +4, +0x28, +0x4c and the list link at +0x70) is the source of every piece. Finally the node's list is walked, checking that
 * no polygon appears twice and the count stays at or below 1000; a failure only stores 4 in a local (an unused debug flag; verified).
 * Returns the node. */
#include "bsp.h"
#include "system.h"

static inline int near_to(float a, float b)
{
    return a < b + 0.01f && b - 0.01f < a;
}
#define NEAR(a, b) near_to(a, b)
#define VERTEX(p, i) ((BspVertex *)((char *)(p) + 4 + (i) * 36))

BspNode *bsp_insert_polygon(BspNode *node, BspPolygon *polygon, RwV3d *normal, float d)
{
    float sides[3];
    BspPolygon copy;
    BspPolygon *first;
    BspVertex *c0;
    BspVertex *c1;
    BspPolygon *copy_ptr;
    BspPolygon *second;
    BspPolygon *third;
    BspPolygon **near_link;
    BspPolygon **far_link;
    RwV3d zero;
    RwV3d *zp;   /* &zero is taken after the first struct copy: the original keeps it in s7 from there to the memset */
    int error;
    char dead;
    BspPolygon *p;
    BspPolygon *head;
    BspPolygon *q;
    int same, opposite;
    int count, j;

    if (node == 0)
        return bsp_node_init(polygon, normal, d);
    same = NEAR(node->plane_normal.x, normal->x) && NEAR(node->plane_normal.y, normal->y)
        && NEAR(node->plane_normal.z, normal->z) && NEAR(node->plane_d, d);
    opposite = NEAR(node->plane_normal.x, -normal->x) && NEAR(node->plane_normal.y, -normal->y)
        && NEAR(node->plane_normal.z, -normal->z) && NEAR(node->plane_d, -d);
    if (same || opposite) {
        head = node->polygon;
        *(BspPolygon **)&polygon->next = head;
        node->polygon = polygon;
    } else {
        sides[0] = node->plane_normal.x * VERTEX(polygon, 0)->position.x + node->plane_normal.y * VERTEX(polygon, 0)->position.y
            + node->plane_normal.z * VERTEX(polygon, 0)->position.z - node->plane_d;
        sides[1] = node->plane_normal.x * VERTEX(polygon, 1)->position.x + node->plane_normal.y * VERTEX(polygon, 1)->position.y
            + node->plane_normal.z * VERTEX(polygon, 1)->position.z - node->plane_d;
        sides[2] = node->plane_normal.x * VERTEX(polygon, 2)->position.x + node->plane_normal.y * VERTEX(polygon, 2)->position.y
            + node->plane_normal.z * VERTEX(polygon, 2)->position.z - node->plane_d;
        if (NEAR(0.0f, sides[0]))
            sides[0] = 0.0f;
        if (NEAR(0.0f, sides[1]))
            sides[1] = 0.0f;
        if (NEAR(0.0f, sides[2]))
            sides[2] = 0.0f;
        if (sides[0] * sides[1] >= 0.0f && sides[0] * sides[2] >= 0.0f) {
            if (sides[0] + sides[1] + sides[2] < 0.0f)
                node->front = (BspNode *)bsp_insert_polygon(node->front, polygon, normal, d);
            else
                node->next = (BspNode *)bsp_insert_polygon(node->next, polygon, normal, d);
        } else {
            copy_ptr = &copy;
            *copy_ptr = *polygon;
            zp = &zero;
            c0 = VERTEX(&copy, 0);
            c1 = VERTEX(&copy, 1);
                        first = polygon;
            second = bsp_polygon_alloc();
            *second = *polygon;
            memset(zp, 0, 12);
            VERTEX(first, 0)->position = zero;
            VERTEX(first, 1)->position = zero;
            VERTEX(first, 2)->position = zero;
            VERTEX(second, 0)->position = zero;
            VERTEX(second, 1)->position = zero;
            VERTEX(second, 2)->position = zero;
            /* near_link: where corner 0's side goes; far_link: the other side */
            if (sides[0] < 0.0f)
                near_link = (BspPolygon **)&node->front;
            else if (sides[0] > 0.0f)
                near_link = (BspPolygon **)&node->next;
            else if (sides[1] < 0.0f)
                near_link = (BspPolygon **)&node->front;
            else
                near_link = (BspPolygon **)&node->next;
            far_link = (BspPolygon **)&node->front;
            if (near_link == far_link)
                far_link = (BspPolygon **)&node->next;
            if (sides[0] * sides[1] * sides[2] == 0.0f) {
                *VERTEX(first, 0) = *VERTEX(&copy, 0);
                if (sides[0] * sides[1] < 0.0f) {
                    bsp_clip_vertex_at_plane(VERTEX(polygon, 1), c0, c1, (BspPlane *)node);
                    *VERTEX(first, 2) = *VERTEX(&copy, 2);
                    *VERTEX(second, 0) = *VERTEX(first, 1);
                    *VERTEX(second, 1) = *VERTEX(&copy, 1);
                    *VERTEX(second, 2) = *VERTEX(&copy, 2);
                } else {
                    *VERTEX(first, 1) = *VERTEX(&copy, 1);
                    if (sides[1] * sides[2] < 0.0f) {
                        bsp_clip_vertex_at_plane(VERTEX(polygon, 2), c1, VERTEX(&copy, 2), (BspPlane *)node);
                        *VERTEX(second, 0) = *VERTEX(first, 2);
                        *VERTEX(second, 1) = *VERTEX(&copy, 2);
                        *VERTEX(second, 2) = *VERTEX(&copy, 0);
                    } else {
                        bsp_clip_vertex_at_plane(VERTEX(polygon, 2), VERTEX(&copy, 2), c0, (BspPlane *)node);
                        *VERTEX(second, 0) = *VERTEX(&copy, 1);
                        *VERTEX(second, 1) = *VERTEX(&copy, 2);
                        *VERTEX(second, 2) = *VERTEX(first, 2);
                    }
                }
            
            } else {
                third = bsp_polygon_alloc();
                *third = copy;
                VERTEX(third, 0)->position = zero;
                VERTEX(third, 1)->position = zero;
                VERTEX(third, 2)->position = zero;
                *VERTEX(first, 0) = *VERTEX(&copy, 0);
                if (sides[0] * sides[1] < 0.0f) {
                    bsp_clip_vertex_at_plane(VERTEX(polygon, 1), c0, c1, (BspPlane *)node);
                    *VERTEX(second, 0) = *VERTEX(first, 1);
                    *VERTEX(second, 1) = *VERTEX(&copy, 1);
                    if (sides[1] * sides[2] < 0.0f) {
                        bsp_clip_vertex_at_plane(VERTEX(polygon, 2), c1, VERTEX(&copy, 2), (BspPlane *)node);
                        *VERTEX(second, 2) = *VERTEX(first, 2);
                        *VERTEX(third, 0) = *VERTEX(first, 0);
                        *VERTEX(third, 1) = *VERTEX(first, 2);
                        *VERTEX(third, 2) = *VERTEX(&copy, 2);
                        *near_link = bsp_insert_polygon(*near_link, third, normal, d);
                    } else {
                        bsp_clip_vertex_at_plane(VERTEX(polygon, 2), VERTEX(&copy, 2), c0, (BspPlane *)node);
                        *VERTEX(second, 2) = *VERTEX(first, 2);
                        *VERTEX(third, 0) = *VERTEX(second, 1);
                        *VERTEX(third, 1) = *VERTEX(&copy, 2);
                        *VERTEX(third, 2) = *VERTEX(second, 2);
                        *far_link = bsp_insert_polygon(*far_link, third, normal, d);
                    }
                } else {
                    *VERTEX(first, 1) = *VERTEX(&copy, 1);
                    bsp_clip_vertex_at_plane(VERTEX(polygon, 2), c1, VERTEX(&copy, 2), (BspPlane *)node);
                    *VERTEX(second, 0) = *VERTEX(first, 2);
                    *VERTEX(second, 1) = *VERTEX(&copy, 2);
                    bsp_clip_vertex_at_plane(VERTEX(second, 2), VERTEX(&copy, 2), c0, (BspPlane *)node);
                    *VERTEX(third, 0) = *VERTEX(first, 0);
                    *VERTEX(third, 1) = *VERTEX(first, 2);
                    *VERTEX(third, 2) = *VERTEX(second, 2);
                    *near_link = bsp_insert_polygon(*near_link, third, normal, d);
                }
            }
            *near_link = bsp_insert_polygon(*near_link, polygon, normal, d);
            *far_link = bsp_insert_polygon(*far_link, second, normal, d);
        }
    }
    count = 0;
    for (p = node->polygon; p != 0; p = p->next, count++) {
        q = node->polygon;
        for (j = 0; j < count; j++) {
            if (p == q)
                error = 4;
            q = q->next;
        }
    }
    if (count > 1000)
        error = 4;
    (void)&dead;
    return node;
}
