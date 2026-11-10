/* automap_tri_box 0x164a50: UNCHECKED (match_check.py: NO MATCH, 34 words differ, ours 285 words, original 288; the four counters are another file's globals, which the original reaches with the assembler's macro form (lui+lw/sw absolute, one gp-relative word in a delay slot), declared OWN here until include/automap.h gives them AT: with `extern int tri_box_edge_hits AT(0x40fbd8);` and the three beside it, 288 of 288 words match (cmp.py) -- see results/084.md). Whether the triangle p0 p1 p2 (their x and y) overlaps the box from box_min to box_max: 0 when all three lie beyond one side, 1 when a corner lies in the box (counted in tri_box_corner_hits), when an edge crosses a box edge (automap_segments_cross; tri_box_edge_hits), or when all four box corners lie inside the triangle (region_point_in_polygon; tri_box_contain_hits); else 0 (tri_box_misses). The disassembly's side tests are asymmetric (the second x and y tests compare p1 and p2 against the box_min side) and a do-while counting 2 down to -1 with nothing in it sits before the polygon is built; both are kept as the code has them (verified: disassembly). The polygon is p0, p1, p1 (verified: the stores at +0x3a4 to +0x3bc). */
#include "automap.h"
#include "path.h"


OWN(0x40fbd4, int tri_box_corner_hits);
OWN(0x40fbd8, int tri_box_edge_hits);
OWN(0x40fbdc, int tri_box_contain_hits);
OWN(0x40fbe0, int tri_box_misses);

int automap_tri_box(RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV2d *box_min, RwV2d *box_max)
{
    RwV3d *tri[3];
    RwV2d seg_a, seg_b;
    RwV2d poly[3];
    int i, k;

    if (p0->x < box_min->x && p1->x < box_min->x && p2->x < box_min->x)
        return 0;
    if (box_max->x < p0->x && box_min->x < p1->x && box_min->x < p2->x)
        return 0;
    if (p0->y < box_min->y && p1->y < box_min->y && p2->y < box_min->y)
        return 0;
    if (box_max->y < p0->y && box_min->y < p1->y && box_min->y < p2->y)
        return 0;
    tri[0] = p0;
    tri[1] = p1;
    tri[2] = p2;
    if (box_min->x <= p0->x && p0->x < box_max->x && box_min->y <= p0->y && p0->y < box_max->y) {
        tri_box_corner_hits++;
        return 1;
    }
    if (box_min->x <= p1->x && p1->x < box_max->x && box_min->y <= p1->y && p1->y < box_max->y) {
        tri_box_corner_hits++;
        return 1;
    }
    if (box_min->x <= p2->x && p2->x < box_max->x && box_min->y <= p2->y && p2->y < box_max->y) {
        tri_box_corner_hits++;
        return 1;
    }
    for (i = 0; i < 3; i++) {
        seg_a.x = box_min->x; seg_a.y = box_min->y; seg_b.x = box_max->x; seg_b.y = box_min->y;
        if (automap_segments_cross(&seg_a, &seg_b, (RwV2d *)tri[i], (RwV2d *)tri[(i + 1) % 3])) {
            tri_box_edge_hits++; return 1;
        }
        seg_a.x = box_max->x; seg_a.y = box_min->y; seg_b.x = box_max->x; seg_b.y = box_max->y;
        if (automap_segments_cross(&seg_a, &seg_b, (RwV2d *)tri[i], (RwV2d *)tri[(i + 1) % 3])) {
            tri_box_edge_hits++; return 1;
        }
        seg_a.x = box_min->x; seg_a.y = box_max->y; seg_b.x = box_max->x; seg_b.y = box_max->y;
        if (automap_segments_cross(&seg_a, &seg_b, (RwV2d *)tri[i], (RwV2d *)tri[(i + 1) % 3])) {
            tri_box_edge_hits++; return 1;
        }
        seg_a.x = box_min->x; seg_a.y = box_min->y; seg_b.x = box_min->x; seg_b.y = box_max->y;
        if (automap_segments_cross(&seg_a, &seg_b, (RwV2d *)tri[i], (RwV2d *)tri[(i + 1) % 3])) {
            tri_box_edge_hits++; return 1;
        }
    }
    k = 2;
    do {
        k--;
    } while (k != -1);
    poly[0].x = p0->x; poly[0].y = p0->y;
    poly[1].x = p1->x; poly[1].y = p1->y;
    poly[2].x = p1->x; poly[2].y = p1->y;
    if (region_point_in_polygon((float *)poly, 3, box_min->x, box_min->y)
        && region_point_in_polygon((float *)poly, 3, box_min->x, box_max->y)
        && region_point_in_polygon((float *)poly, 3, box_max->x, box_min->y)
        && region_point_in_polygon((float *)poly, 3, box_max->x, box_max->y)) {
        tri_box_contain_hits++;
        return 1;
    }
    tri_box_misses++;
    return 0;
}
