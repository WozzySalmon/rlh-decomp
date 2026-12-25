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

/* A polygon record, 0x74 bytes: the material the geometry's mesh had, its three corners, and the free-list link
 * (verified: bsp_build_from_geometry fills the first two, bsp_polygon_alloc chains the last). */
typedef struct BspPolygon {
    FxIm3dSource *material;      /* +0x00 the mesh's material: the callback stores it (verified: bsp_build_from_geometry), the queue draws with it and its tint (verified: fx_im3d_queue_triangle_list) */
    BspVertex vertices[3];       /* +0x04 the triangle's three corners, 0x24 bytes each (verified) */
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

/* The world sector the tree builder reads its vertex arrays from (offsets verified in bsp_build_from_geometry;
 * bsp_build_for_atomic stores the sector in BspBuild.geometry, so this is RenderWare's RpWorldSector as the game reads it;
 * roles inferred from the uses). */
typedef struct BspGeometry {
    int type;                    /* +0x00 RpWorldSector.type (inferred: RenderWare's public layout) */
    void *triangles;             /* +0x04 8-byte triangle records (verified: shadow_project_onto_world's view) */
    RwV3d *vertices;             /* +0x08 one 12-byte position each (verified) */
    signed char (*normals)[4];   /* +0x0c three signed bytes each, 1/128 apart (verified: normal_unpack_s8's input) */
    RwV2d *texcoords;            /* +0x10 two floats each (verified) */
    RwV2d *texcoords_more[7];    /* +0x14 the other texture coordinate sets (inferred: RpWorldSector has 8 from +0x10) */
    RwRGBA *colours;             /* +0x30 one 4-byte colour each, copied to a vertex's +0x18 (verified) */
} BspGeometry;

/* One mesh of the geometry: its triangle index list, how many entries, and its material (verified offsets; the same
 * record automap.h calls AutomapPart). */
typedef struct BspMesh {
    unsigned short *indices;     /* +0x00 (verified) */
    unsigned int count;          /* +0x04 (verified: compared unsigned) */
    void *material;              /* +0x08 the mesh's material; model_name_has_q_prefix reads it, each polygon keeps it (verified) */
} BspMesh;

/* What the per-mesh callback builds into (8 bytes, on translucent_bsp_stream_read's stack): bsp_build_for_atomic
 * 0x188c20 stores the sector it is on, translucent_bsp_stream_read the section's tree (verified offsets). */
typedef struct BspBuild {
    BspGeometry *geometry;       /* +0x00 the sector whose triangles are read (verified: bsp_build_for_atomic stores it) */
    BspNode **tree;              /* +0x04 the plane tree's root pointer, the section's TranslucentTree.root; the node the insert returns goes back here (verified) */
} BspBuild;

/* A world section's translucent data: the 8 bytes translucent_plugin_register reserves with the world plugin, which
 * translucent_plugin_construct zeroes and translucent_plugin_destruct frees. */
typedef struct TranslucentTree {
    BspNode *root;               /* +0x00 the translucent triangles' tree; the draw walks it (verified: translucent_draw_section hands it to the back-to-front draw), the destructor frees it (verified) */
    struct EffectInstance *effects;   /* +0x04 head of the section's effect chain, whose links are EffectInstance.sort_next: effects_bucket_by_section pushes each live instance, translucent_reset_count clears it, translucent_draw_section hands it to effect_depth_sort (verified from the words) */
} TranslucentTree;

/* The state fx_bsp_draw_back_to_front carries down the tree (batch w21; offsets from the words). */
typedef struct BspDraw {
    struct DepthEntry *pairs;    /* +0x00 the depth/particle pairs, sorted at the leaves (verified) */
    int first;                   /* +0x04 the first pair still to draw (verified) */
    int end;                     /* +0x08 one past the last (verified) */
    char unknown_0c[0x08];       /* +0x0c never read or written by the draw (open) */
    RwV3d *eye;                  /* +0x14 the point the plane tests measure (verified: translucent_draw_section sets it from the camera) */
} BspDraw;

BspPolygon *bsp_polygon_alloc(void);   /* 0x186c30: a zeroed polygon, 0 when none are free */
BspNode *bsp_node_alloc(void);   /* 0x186c90: a zeroed node, 0 when none are free */
void bsp_polygon_free(BspPolygon *polygon);   /* 0x186cf0: pushes a polygon record on the free list and counts it out */
void bsp_tree_free(BspNode *node);   /* 0x186d20: frees a node's child subtrees and its polygons, then pushes the node on the free list */
RwV3d *normal_unpack_s8(RwV3d *out, signed char *in);   /* 0x186dd8: returns out; three signed bytes times 1/128 */
BspNode *bsp_node_init(BspPolygon *polygon, RwV3d *normal, float d);   /* 0x186e50 */
void bsp_clip_vertex_at_plane(BspVertex *out, BspVertex *a, BspVertex *b, BspPlane *plane);   /* 0x186ec0 */
BspNode *bsp_insert_polygon(BspNode *node, BspPolygon *polygon, RwV3d *normal, float d);   /* 0x187150: inserts a triangle into the tree below node (0 = a new node) on the plane (normal, d), splitting it across planes it straddles; returns node (or the new one) (verified shape) */

void fx_vertex_pools_init(void);   /* 0x18a4e8: sets up the two pools (see the top of this file) */

BspMesh *bsp_build_from_geometry(BspMesh *mesh, int unused, BspBuild *build);   /* 0x188448: a RpWorldSectorForAllMeshes callback; returns the mesh */
void *bsp_build_for_atomic(void *sector, BspBuild *data);   /* 0x188c20: records the sector in data, then has bsp_build_from_geometry build its tree; returns the sector (verified) */
void translucent_bsp_stream_read(void *world);   /* 0x188c60: when the world's translucent plugin has no tree yet, has bsp_build_for_atomic build one for every sector (inferred) */
void translucent_bsp_stream_read_entry(void *world);   /* 0x18a588: the portal drawing code's name for translucent_bsp_stream_read, a tail jump to it (verified: the words) */
void translucent_draw_section(void *world);   /* 0x18a590: draws a section's translucent tree back to front with its effect particles (verified from the words; roles from the callees) */
void *fx_geometry_plugin_data(void *geometry);   /* 0x186dc8: the world's translucent plugin data (a TranslucentTree), world + translucent_plugin_offset (verified from the words) */
void fx_sort_pairs_by_key_desc(struct DepthEntry *pairs, int count);   /* 0x18a0b8 */
void fx_im3d_queue_triangle_list(BspPolygon *polygon);   /* 0x189ea0: appends a polygon list's triangles to the immediate-mode queue */
void fx_bsp_draw_back_to_front(BspNode *node, BspDraw *draw);   /* 0x18a1a8 */

#endif
