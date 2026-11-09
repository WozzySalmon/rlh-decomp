/* bsp.h: the BSP builder's pools and helpers (fx_vertex_pools_init 0x18a4e8 sets the pools up: 999 polygon records
 * at 0x314600 and 99 tree nodes at 0x330b20, each chained through a next field). Offsets are from the disassembly
 * (verified); meanings are from the port's notes (inferred). */
#ifndef BSP_H
#define BSP_H
#include "rlh.h"
#include "renderware.h"

/* A BSP vertex, 0x24 bytes (verified: bsp_clip_vertex_at_plane). */
typedef struct BspVertex {
    RwV3d position;              /* +0x00 (verified) */
    RwV3d normal;                /* +0x0c renormalised after a clip (verified) */
    unsigned char colour[4];     /* +0x18 rgba bytes, blended on a clip (verified) */
    float u;                     /* +0x1c (inferred: blended like a uv) */
    float v;                     /* +0x20 (inferred) */
} BspVertex;

/* A plane: unit normal and the offset d (verified: bsp_node_init, bsp_clip_vertex_at_plane read x y z at +0 and d at +0xc). */
typedef struct BspPlane {
    RwV3d normal;                /* +0x00 */
    float d;                     /* +0x0c */
} BspPlane;

/* A polygon record, 0x74 bytes; only the free-list link is known. */
typedef struct BspPolygon {
    char unknown_00[0x70];
    struct BspPolygon *next;     /* +0x70 the free list link; bsp_node_init clears it (verified) */
} BspPolygon;

/* A tree node, 0x1c bytes. */
typedef struct BspNode {
    RwV3d plane_normal;          /* +0x00 (verified: bsp_node_init) */
    float plane_d;               /* +0x0c (verified) */
    BspPolygon *polygon;         /* +0x10 the first polygon on the plane (verified) */
    struct BspNode *front;       /* +0x14 cleared by bsp_node_init (inferred: a child link) */
    struct BspNode *next;        /* +0x18 the free list link; cleared by bsp_node_init (verified link; as a child after init: inferred) */
} BspNode;

extern BspPolygon bsp_polygon_pool[1000] AT_ABS(0x314600);   /* the polygon pool: 1000 records of 0x74, chained into the free list by fx_vertex_pools_init (verified: the last link is at 0x330b1c) */
extern BspNode bsp_node_pool[100] AT_ABS(0x330b20);   /* the node pool: 100 records of 0x1c, chained the same way (verified: the last link is at 0x33160c) */
extern BspPolygon *bsp_free_polygons AT(0x4100e8);   /* free list head (verified) */
extern BspNode *bsp_free_nodes AT(0x4100ec);         /* free list head (verified) */
extern float bsp_polygon_count AT(0x4100f0);         /* polygons in use, kept as a float (verified) */
extern float bsp_node_count AT(0x4100f4);            /* nodes in use, kept as a float (verified) */

BspPolygon *bsp_polygon_alloc(void);   /* 0x186c30: a zeroed polygon, 0 when none are free */
BspNode *bsp_node_alloc(void);   /* 0x186c90: a zeroed node, 0 when none are free */
RwV3d *normal_unpack_s8(RwV3d *out, signed char *in);   /* 0x186dd8: returns out; three signed bytes times 1/128 */
BspNode *bsp_node_init(BspPolygon *polygon, RwV3d *normal, float d);   /* 0x186e50 */
void bsp_clip_vertex_at_plane(BspVertex *out, BspVertex *a, BspVertex *b, BspPlane *plane);   /* 0x186ec0 */
BspNode *bsp_insert_polygon(BspNode *node, BspPolygon *polygon, RwV3d *normal, float d);   /* 0x187150: inserts a triangle into the tree below node (0 = a new node) on the plane (normal, d), splitting it across planes it straddles; returns node (or the new one) (verified shape) */

void fx_vertex_pools_init(void);   /* 0x18a4e8: sets up the two pools (see the top of this file) */

#endif
