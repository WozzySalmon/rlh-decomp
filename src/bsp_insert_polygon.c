/* bsp_insert_polygon 0x187150: byte for byte the original's (match_check.py: MATCH, 2026-12-24, the debug flag the
 * checks set is a volatile local; the links and corners written plainly).
 * Inserts a triangle into the plane tree (verified from the words; the names of the cases are inferred).
 * A null node becomes a new node holding the triangle (bsp_node_init). Otherwise the triangle's three corners are measured
 * against the node's plane (distance = n . p - d, a distance within 0.01 of the plane counts as 0). If the triangle's plane
 * is the node's plane or its opposite (normal and d each within 0.01), it joins the node's polygon list. If no corner
 * is on the other side from another (s0*s1 and s0*s2 both >= 0) the whole triangle goes down the front link (+0x14) when the
 * distances sum below 0, else the link at +0x18. Otherwise it is cut: corner 0's side decides which link its piece
 * goes to (near_link) and the other link (far_link) is the opposite side; the cut edges are clipped with bsp_clip_vertex_at_plane
 * (the node starts with its plane, so it is passed as the plane) and the triangle becomes two pieces (a corner on the plane)
 * or three (every corner off it), each inserted below its side. The local copy of the triangle is the source of every piece.
 * Finally the node's list is walked, checking that no polygon appears twice and the count stays at or below 1000; a failure only
 * stores 4 in a local nothing reads (verified). That local is volatile here, so the match counts as forced; the volatile is
 * probably the original's own (inferred: without it, this compiler drops the stores in every form tried). Returns the node. */
#include "bsp.h"
#include "system.h"

static inline int near_to(float a, float b)
{
    return a < b + 0.01f && b - 0.01f < a;
}

BspNode *bsp_insert_polygon(BspNode *node, BspPolygon *polygon, RwV3d *normal, float d)
{
    float sides[3];
    BspPolygon copy;
    BspPolygon *first;
    BspPolygon *second;
    BspPolygon *third;
    BspNode **near_link;
    BspNode **far_link;
    RwV3d zero;
    volatile int error;          /* nothing reads it: a flag to look at in a debugger (inferred) */
    BspPolygon *p;
    BspPolygon *q;
    int same, opposite;
    int count, j;

    if (node == 0)
        return bsp_node_init(polygon, normal, d);
    same = near_to(node->plane_normal.x, normal->x) && near_to(node->plane_normal.y, normal->y)
        && near_to(node->plane_normal.z, normal->z) && near_to(node->plane_d, d);
    opposite = near_to(node->plane_normal.x, -normal->x) && near_to(node->plane_normal.y, -normal->y)
        && near_to(node->plane_normal.z, -normal->z) && near_to(node->plane_d, -d);
    if (same || opposite) {
        BspPolygon **link = &polygon->next;

        *link = node->polygon;
        node->polygon = polygon;
    } else {
        sides[0] = node->plane_normal.x * polygon->vertices[0].position.x + node->plane_normal.y * polygon->vertices[0].position.y
            + node->plane_normal.z * polygon->vertices[0].position.z - node->plane_d;
        sides[1] = node->plane_normal.x * polygon->vertices[1].position.x + node->plane_normal.y * polygon->vertices[1].position.y
            + node->plane_normal.z * polygon->vertices[1].position.z - node->plane_d;
        sides[2] = node->plane_normal.x * polygon->vertices[2].position.x + node->plane_normal.y * polygon->vertices[2].position.y
            + node->plane_normal.z * polygon->vertices[2].position.z - node->plane_d;
        if (near_to(0.0f, sides[0]))
            sides[0] = 0.0f;
        if (near_to(0.0f, sides[1]))
            sides[1] = 0.0f;
        if (near_to(0.0f, sides[2]))
            sides[2] = 0.0f;
        if (sides[0] * sides[1] >= 0.0f && sides[0] * sides[2] >= 0.0f) {
            if (sides[0] + sides[1] + sides[2] < 0.0f)
                node->front = bsp_insert_polygon(node->front, polygon, normal, d);
            else
                node->next = bsp_insert_polygon(node->next, polygon, normal, d);
        } else {
            copy = *polygon;
            first = polygon;
            second = bsp_polygon_alloc();
            *second = *polygon;
            memset(&zero, 0, 12);
            first->vertices[0].position = zero;
            first->vertices[1].position = zero;
            first->vertices[2].position = zero;
            second->vertices[0].position = zero;
            second->vertices[1].position = zero;
            second->vertices[2].position = zero;
            /* near_link: where corner 0's side goes; far_link: the other side */
            if (sides[0] < 0.0f)
                near_link = &node->front;
            else if (sides[0] > 0.0f)
                near_link = &node->next;
            else if (sides[1] < 0.0f)
                near_link = &node->front;
            else
                near_link = &node->next;
            far_link = &node->front;
            if (near_link == far_link)
                far_link = &node->next;
            if (sides[0] * sides[1] * sides[2] == 0.0f) {
                first->vertices[0] = copy.vertices[0];
                if (sides[0] * sides[1] < 0.0f) {
                    bsp_clip_vertex_at_plane(&polygon->vertices[1], &copy.vertices[0], &copy.vertices[1], (BspPlane *)node);
                    first->vertices[2] = copy.vertices[2];
                    second->vertices[0] = first->vertices[1];
                    second->vertices[1] = copy.vertices[1];
                    second->vertices[2] = copy.vertices[2];
                } else {
                    first->vertices[1] = copy.vertices[1];
                    if (sides[1] * sides[2] < 0.0f) {
                        bsp_clip_vertex_at_plane(&polygon->vertices[2], &copy.vertices[1], &copy.vertices[2], (BspPlane *)node);
                        second->vertices[0] = first->vertices[2];
                        second->vertices[1] = copy.vertices[2];
                        second->vertices[2] = copy.vertices[0];
                    } else {
                        bsp_clip_vertex_at_plane(&polygon->vertices[2], &copy.vertices[2], &copy.vertices[0], (BspPlane *)node);
                        second->vertices[0] = copy.vertices[1];
                        second->vertices[1] = copy.vertices[2];
                        second->vertices[2] = first->vertices[2];
                    }
                }
            } else {
                third = bsp_polygon_alloc();
                *third = copy;
                third->vertices[0].position = zero;
                third->vertices[1].position = zero;
                third->vertices[2].position = zero;
                first->vertices[0] = copy.vertices[0];
                if (sides[0] * sides[1] < 0.0f) {
                    bsp_clip_vertex_at_plane(&polygon->vertices[1], &copy.vertices[0], &copy.vertices[1], (BspPlane *)node);
                    second->vertices[0] = first->vertices[1];
                    second->vertices[1] = copy.vertices[1];
                    if (sides[1] * sides[2] < 0.0f) {
                        bsp_clip_vertex_at_plane(&polygon->vertices[2], &copy.vertices[1], &copy.vertices[2], (BspPlane *)node);
                        second->vertices[2] = first->vertices[2];
                        third->vertices[0] = first->vertices[0];
                        third->vertices[1] = first->vertices[2];
                        third->vertices[2] = copy.vertices[2];
                        *near_link = bsp_insert_polygon(*near_link, third, normal, d);
                    } else {
                        bsp_clip_vertex_at_plane(&polygon->vertices[2], &copy.vertices[2], &copy.vertices[0], (BspPlane *)node);
                        second->vertices[2] = first->vertices[2];
                        third->vertices[0] = second->vertices[1];
                        third->vertices[1] = copy.vertices[2];
                        third->vertices[2] = second->vertices[2];
                        *far_link = bsp_insert_polygon(*far_link, third, normal, d);
                    }
                } else {
                    first->vertices[1] = copy.vertices[1];
                    bsp_clip_vertex_at_plane(&polygon->vertices[2], &copy.vertices[1], &copy.vertices[2], (BspPlane *)node);
                    second->vertices[0] = first->vertices[2];
                    second->vertices[1] = copy.vertices[2];
                    bsp_clip_vertex_at_plane(&second->vertices[2], &copy.vertices[2], &copy.vertices[0], (BspPlane *)node);
                    third->vertices[0] = first->vertices[0];
                    third->vertices[1] = first->vertices[2];
                    third->vertices[2] = second->vertices[2];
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
    return node;
}
