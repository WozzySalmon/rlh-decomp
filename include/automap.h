/* automap.h: the automap's floors, rooms and saved records (0x164000-
 * 0x168a48). Offsets from the disassembly (verified); meanings from the
 * port's automap-rules.md. Labels: verified, inferred, open. */
#ifndef AUTOMAP_H
#define AUTOMAP_H
#include "rlh.h"
#include "strings.h"
#include "mem.h"
#include "maths.h"
#include "renderware.h"

/* A room's part (a rim mesh; automap_room_mesh_match): the floor vertices it
 * uses and its material. */
typedef struct AutomapPart {
    unsigned short *indices;     /* +0x00 indices of the floor's vertices (verified) */
    int count;                   /* +0x04 (verified) */
    void *material;              /* +0x08 the mesh's material; its name's byte 4 is the type letter (verified) */
} AutomapPart;

/* A room: its id and the range of parts it owns in the floor's part list. */
typedef struct AutomapRoom {
    int id;                      /* +0x00 (verified) */
    unsigned short first_part;   /* +0x04 (verified) */
    unsigned short end_part;     /* +0x06 (verified) */
} AutomapRoom;

/* The floor being shown: 0x1dc bytes each, from 0x2e03c0 (verified:
 * automap_floor_sync). Only the fields some function uses are named. */
/* A cell of the floor's 10 x 10 grid of triangles: the range of entries it
 * owns in the floor's triangle index list (verified: automap_room_at_player). */
typedef struct AutomapCell {
    unsigned short first;        /* +0x00 */
    unsigned short end;          /* +0x02 */
} AutomapCell;

/* The floor's RenderWare geometry; only what the automap reads. */
typedef struct AutomapTriangle {
    unsigned short vertex[3];    /* +0x00 indices into the floor's vertices (verified) */
    short material;              /* +0x06 index into the geometry's materials (verified) */
} AutomapTriangle;
typedef struct AutomapGeometry {
    char object[0x08];           /* +0x00 RenderWare's RwObject (RpGeometry, renderware.h) */
    unsigned int flags;          /* +0x08 geometry flags */
    unsigned short lock_flags;   /* +0x0c */
    unsigned short ref_count;    /* +0x0e */
    int triangle_count;          /* +0x10 */
    unsigned short vertex_count; /* +0x14 the vertex count, read as 16 bits (verified: automap_restore_section_new/saved) */
    unsigned short vertex_count_high;   /* +0x16 the upper half of RpGeometry.numVertices */
    int morph_count;             /* +0x18 morph targets */
    int texcoord_set_count;      /* +0x1c texture coordinate sets */
    void **materials;            /* +0x20 (verified) */
    int material_count;          /* +0x24 the number of materials; automap_build_rooms counts the rooms and loops over it (verified) */
    int material_space;          /* +0x28 RpMaterialList's allocated room */
    AutomapTriangle *triangles;  /* +0x2c (verified) */
    unsigned char (*colours)[4]; /* +0x30 the vertex colours, RGBA bytes (verified: automap_paint) */
} AutomapGeometry;

typedef struct AutomapFloor {
    AutomapCell cells[10][10];   /* +0x00 the triangle grid, row = x cell (verified) */
    float origin_x;              /* +0x190 the grid's corner (verified) */
    float origin_z;              /* +0x194 (the map's second axis; verified) */
    float cell_width;            /* +0x198 (verified) */
    float cell_height;           /* +0x19c (verified) */
    unsigned short *cell_triangles;   /* +0x1a0 triangle indices the cells point into (verified) */
    float min_x;                 /* +0x1a4 the floor's bounds (verified) */
    float max_x;                 /* +0x1a8 */
    float min_z;                 /* +0x1ac */
    float max_z;                 /* +0x1b0 */
    unsigned short vertex_count; /* +0x1b4 (verified) */
    char pad_1b6[0x02];          /* +0x1b6 alignment */
    RpAtomic *object;            /* +0x1b8 an object of the floor whose frame's matrix turns and shifts labels and locks (automap_label_draw reads +4 and then the frame's modelling matrix; inferred) */
    AutomapGeometry *geometry;   /* +0x1bc the floor's geometry; 0 when none (verified) */
    RwV3d *vertices;             /* +0x1c0 raw geometry vertices, 12 bytes each (verified) */
    /* +0x1c4 a 4-byte slot that holds the pointer to the copy of the geometry's prelit vertex colours, made when
     * the floors load and put back by automap_restore_vertex_colours (verified: automap_save_vertex_colours writes
     * it, automap_restore_vertex_colours and automap_free_room_buffers read it, all as a void **). */
    char saved_colours[0x04];
    unsigned int *explored;      /* +0x1c8 explored bit set, one bit per vertex (verified) */
    AutomapRoom *rooms;          /* +0x1cc (verified) */
    AutomapPart **parts;         /* +0x1d0 (verified) */
    unsigned short room_count;   /* +0x1d4 (verified) */
    char pad_1d6[0x02];          /* +0x1d6 alignment */
    struct AutomapSection *section;   /* +0x1d8 the floor's saved record: legend +0x0c, labels +0x10, locks +0x14 (verified) */
} AutomapFloor;

extern AutomapFloor automap_floors[] AT(0x2e03c0);
extern float automap_scale AT(0x2e1834);          /* 0.002 (verified) */
extern int automap_room_id AT(0x2e1838);          /* the room the player is in; 0 none (verified) */
extern float automap_pan_x AT(0x2e183c);          /* world units (verified) */
extern float automap_pan_y AT(0x2e1840);
extern int automap_opened AT_ABS(0x2e1844);           /* set by automap_open (verified) */
extern int automap_floor_index AT_ABS(0x2e184c);      /* the floor in view (verified) */
extern AutomapFloor *automap_floor AT(0x2e1850);  /* &automap_floors[automap_floor_index] (verified) */

/* Lists (the saved records): a count and a head node; a node holds a data
 * pointer and the next node (verified: automap_persist_save). */
typedef struct AutomapNode {
    void *data;                  /* +0x00 */
    struct AutomapNode *next;    /* +0x04 */
} AutomapNode;
typedef struct AutomapList {
    int count;                   /* +0x00 nodes (verified: list_add, list_free_all) */
    int (*compare)(void *, void *);   /* +0x04 list_find's test: nonzero when a node's data matches the key; set by list_init's 3rd argument (verified) */
    void (*free_cb)(void *);     /* +0x08 called on each node's data by list_free_all; 0 none; list_init's 2nd argument (verified) */
    AutomapNode *head;           /* +0x0c */
    AutomapNode *tail;           /* +0x10 last node (verified: list_add) */
} AutomapList;
extern AutomapList automap_states AT(0x2e03a8);   /* one node per game state; data is its AutomapSection array */

/* A legend entry, a label and a lock as saved. */
typedef struct AutomapLegend { char *name; char *text; int index_a; int index_b; } AutomapLegend;   /* name +0x00, text +0x04 (verified: automap_label, automap_legend_draw), index_a +0x08, index_b +0x0c */
typedef struct AutomapLabel { char *name; char unknown_04[0x0c]; RwV3d position; char unknown_1c[0x04]; int index; char unknown_24[0x0c]; } AutomapLabel;   /* position +0x10, index +0x20 */

/* A state's per-floor saved record, 0x40 bytes; an array in a node's data. */
typedef struct AutomapSection {
    int state;                   /* +0x00 game state (verified) */
    unsigned short vertex_count; /* +0x04 (verified) */
    char pad_06[0x02];           /* +0x06 alignment */
    unsigned int *explored;      /* +0x08 explored bit set (verified) */
    AutomapList *legend;         /* +0x0c (verified) */
    AutomapList *labels;         /* +0x10 (verified) */
    AutomapList *locks;          /* +0x14 positions of locked doors (verified) */
    signed char floor_count;     /* +0x18 floors in this state's array (inferred: read from the first record) */
    char unknown_19[0x27];       /* +0x19 nothing reads or writes it; the records are allocated 0x40 bytes each
                                  * (verified: automap_state_find, automap_persist_load) */
} AutomapSection;


extern int automap_loaded AT(0x40fbb0);          /* set when the automap's floors are loaded; cleared by automap_free_room_buffers (inferred) */

/* Helpers the export merged into its neighbours: the list callbacks. */
void automap_free_sections(void *sections);       /* 0x1650e0: the free callback of automap_states (verified: install in automap_reset_cache) */
int automap_state_compare(void *a, void *b) AT_FN(0x1651e0);   /* unnamed: 1 when the two records' first words (the game state) are equal (verified: disassembly; installed by automap_reset_cache) */
int automap_lock_compare(void *a, void *b) AT_FN(0x165218);    /* unnamed, merged into automap_name_empty's export: 1 when two lock records' x and z are equal (verified: disassembly) */

int automap_floor_for_player(void);               /* 0x164358 */
AutomapRoom *automap_find_room_by_id(int id);     /* 0x165658 */
void automap_room_at_player(void);                /* 0x1656a0 */
void *automap_paint(void);                         /* 0x165440 */
void automap_reset_cache(void);                   /* 0x1648b8 */
void automap_free_room_buffers(void);             /* 0x1663f0: frees each floor's section buffers (unless a save is loading), drops the saved state and clears automap_loaded (the port's notes) */
void automap_load(void);                          /* 0x166558: loads the automap (the port's notes; arguments open: none set up by screen09_cb6) */
int automap_name_empty(char **record, const char *name);   /* 0x1651f8 */
void automap_label(int id, int kind, RwV3d *position);     /* 0x165250 */
unsigned int automap_add_lock(RwV3d *position);           /* 0x165398 */

/* The sorted lists the automap keeps (list.c, 0x17ae60-): the arguments are inferred from the calls. */
void list_free_all(AutomapList *list);            /* 0x17ae60 */
void list_init(AutomapList *list, void (*free_cb)(void *), int (*compare_cb)(void *, void *));   /* 0x17af48 */
int list_add(AutomapList *list, AutomapNode *after, void *item);   /* 0x17af60: links a new node after `after` (0: at the head); returns 0, or -1 when the allocation fails (verified) */
int list_remove(AutomapList *list, AutomapNode *prev, void **data_out);   /* 0x17b020: unlinks the node after `prev` (0: the head), gives its data in *data_out and frees it; 0 done, -1 nothing to remove (verified) */
void *list_find(AutomapList *list, void *key);    /* 0x17aed0: nonzero when an item compares equal to key (inferred) */
extern char *automap_label_names[] AT(0x3bd120);   /* the offset table string_lookup reads label names from (open) */
extern char *automap_legend_names[] AT(0x3bcfa0);  /* likewise the legend texts (open) */
void automap_reveal(void);
void automap_explore(void);
void automap_open(void);
void automap_input(void);   /* 0x1676a0 */
void automap_floor_sync(void);
int automap_persist_save(char *buffer);
int automap_persist_load(char *buffer);           /* 0x1681a8 */
int automap_persist(int flags, char *buffer);
unsigned int adler32(unsigned int adler, const void *data, int length);   /* 0x1641b8 */
void automap_remove_lock(RwV3d *position);   /* 0x165560 */
void automap_locks_draw(AutomapList *list);   /* 0x166e58 */
void automap_legend_draw(AutomapList *list);  /* 0x1670a8 */
void automap_label_draw(char *text, RwV3d *position);   /* 0x167168: turns *position into the screen position as it goes (verified) */
void automap_labels_draw(AutomapList *list);  /* 0x1674b8 */

/* Batch 10 additions (0x164168-0x1666c0). */
#include "dma.h"
/* A RenderWare material as the whiten callback uses it (only what it touches). */
typedef struct AutomapColour { unsigned char red, green, blue, alpha; } AutomapColour;
typedef struct AutomapSurface { float ambient, specular, diffuse; } AutomapSurface;   /* +0x00, +0x04, +0x08 (verified) */
typedef struct AutomapMaterial {
    RwTexture *texture;          /* +0x00 RpMaterial's texture; the automap does not use it (verified: renderware.h) */
    AutomapColour colour;        /* +0x04 (verified) */
    void *callback;              /* +0x08 RpMaterial's pipeline or callback word; unused here (inferred: renderware.h) */
    AutomapSurface surface;      /* +0x0c (verified) */
} AutomapMaterial;
/* The floors and the automap's globals that follow them, as the original's code reaches them: one object from 0x2e03c0
 * (the functions of batch 10 address them as offsets from one `lui`; the same bytes as automap_floors, automap_scale ...
 * automap_floor above, which stay for the older files). Offsets verified from the disassembly. */
typedef struct AutomapFloorTable {
    AutomapFloor floors[11];     /* +0x0000 */
    float scale;                 /* +0x1474 = automap_scale */
    int room_id;                 /* +0x1478 = automap_room_id */
    float pan_x;                 /* +0x147c = automap_pan_x */
    float pan_y;                 /* +0x1480 = automap_pan_y */
    int opened;                  /* +0x1484 = automap_opened */
    int floor_count;             /* +0x1488 floors loaded (verified) */
    int floor_index;             /* +0x148c = automap_floor_index */
    AutomapFloor *floor;         /* +0x1490 = automap_floor */
} AutomapFloorTable;
extern AutomapFloorTable automap_floor_table AT(0x2e03c0);
extern char automap_render_init_packet[] AT(0x2b1c00);   /* the fixed DMA packet automap_init_render_state sends (open: contents) */
void automap_init_render_state(void);             /* 0x164168 */
void *automap_material_whiten(AutomapMaterial *material);   /* 0x164fa8: a RpGeometryForAllMaterials callback (verified) */
AutomapPart *automap_paint_vertices(AutomapPart *mesh, int unused, AutomapGeometry *geometry);   /* 0x164ff8: a RpGeometryForAllMeshes callback (verified) */
AutomapPart *automap_mesh_count(AutomapPart *mesh, int unused, int *count) AT_FN(0x1650c8);   /* unnamed, merged into automap_paint_vertices' export: *count += 1, returns the mesh (verified: disassembly) */
void automap_list_init_empty(void);               /* 0x165c40 */
void automap_save_vertex_colours(void);           /* 0x165cd8 */

void automap_state_drop(void);                  /* 0x168060 (no arguments; role open) */
void automap_state_restore(int state);           /* 0x168140: the argument is game_state (verified: automap_load) */
void automap_restore_vertex_colours(void);       /* 0x167528: copies the saved vertex colours back into each floor's geometry (the port's notes) */
/* The floor geometry's morph target list, which the load reads the raw vertices from (RenderWare's RpGeometry: +0x68, then +0x14 of
 * the first target; verified offsets, roles inferred). */
typedef struct AutomapMorphTarget {
    struct RpGeometry *parent_geom;   /* +0x00 RpMorphTarget's geometry */
    RwSphere bounding_sphere;    /* +0x04 its bounding sphere */
    RwV3d *vertices;             /* +0x14 (verified) */
} AutomapMorphTarget;
typedef struct AutomapGeometryMorphs {
    char unknown_00[0x68];       /* +0x00 RpGeometry's fields before its morph target array (verified: renderware.h
                                  * RpGeometry) */
    AutomapMorphTarget *morph_targets;   /* +0x68 (verified) */
} AutomapGeometryMorphs;
void automap_load_floor_geometry(void);           /* 0x1666c0 */
void automap_build_grid(void);                   /* 0x165d68 */
void automap_build_rooms(void);                  /* 0x1660e8 */
int automap_segments_cross(RwV2d *a0, RwV2d *a1, RwV2d *a2, RwV2d *a3);   /* 0x164908: 1 when segment a0-a1 crosses segment a2-a3 (verified) */
/* What automap_build_rooms hands the mesh callback: the floor's rooms, parts and their counts, from AutomapFloor +0x1cc (verified:
 * the callback is given &floor->rooms). While rooms are being built a room's first word holds the material it was made from. */
typedef struct AutomapRoomBuild {
    AutomapRoom *rooms;          /* +0x00 (verified) */
    AutomapPart **parts;         /* +0x04 (verified) */
    unsigned short room_count;   /* +0x08 (verified) */
    unsigned short part_count;   /* +0x0a (verified) */
} AutomapRoomBuild;
AutomapPart *automap_room_mesh_match(AutomapPart *mesh, int unused, AutomapRoomBuild *build);   /* 0x164ed8: a RpGeometryForAllMeshes callback (verified) */
int automap_tri_box(RwV3d *a, RwV3d *b, RwV3d *c, RwV2d *box_min, RwV2d *box_max);   /* 0x164a50: 1 when the triangle (the x and y of its three vertices) overlaps the box (verified: disassembly; the port's note) */
/* automap_tri_box's counters, another file's globals: the original reaches them absolute, gp-relative only in a branch
 * delay slot (verified: disassembly; pass 2, batch 084) */
extern int tri_box_corner_hits AT(0x40fbd4);    /* a triangle corner in the box */
extern int tri_box_edge_hits AT(0x40fbd8);      /* an edge crossing a box edge */
extern int tri_box_contain_hits AT(0x40fbdc);   /* the box inside the triangle */
extern int tri_box_misses AT(0x40fbe0);         /* no overlap */

/* Batch 15 additions (0x167528-0x168af8). */
int automap_state_find(int state, AutomapNode **out);   /* 0x167d10: 1 when the current game state's section array is cached (or a save is loading), else makes and caches an empty one and gives 0; *out gets its list node (verified; `state` is ignored, inferred). */
void automap_restore_level_marker(int state, AutomapNode **out);   /* 0x167e08: *out is the cached node of the level the current game state maps to, else 0 (verified; `state` is ignored, inferred) */
void automap_restore_section_saved(int state, AutomapSection *saved, AutomapSection *sections, int floor);   /* 0x167880 (inferred) */
void automap_restore_section_new(int state, AutomapSection *sections, int floor);   /* 0x167968 (inferred) */
void automap_restore_sections(int state, AutomapNode *node, AutomapNode *old);   /* 0x167a88 (inferred) */
void automap_restore_visited(int state, AutomapNode *node);   /* 0x167cc0 (inferred) */
void automap_free_item(void *item) AT_FN(0x1651c8);     /* unnamed: tail-calls mem_free_tracked (verified); the legend list's free callback */
void automap_free_item_labels(void *item) AT_FN(0x1651d0);   /* unnamed: the same, the label list's (verified) */
void automap_free_item_none(void *item) AT_FN(0x1651d8);   /* unnamed: returns at once, the lock list's free callback (verified) */

/* automap_to_map: turns a world position into the automap's space in place: shifted by 256 on x and z, z negated,
 * moved by the floor object's frame, turned half a turn about x and then about y (verified: automap_locks_draw and
 * automap_label_draw both run these words, and match with it inline). Nothing is done when the floor object has no
 * frame. Inline, as the original's two copies show: a function of its own would be a call. */
static __inline__ void automap_to_map(RwV3d *position)
{
    RwMatrix *frame_matrix = &((RwFrame *)automap_floor_table.floor->object->frame)->modelling;
    RwMatrix *turn;
    RwV3d v;
    RwV3d axis;
    float x, z;

    if (frame_matrix != 0) {
        x = position->x - 256.0f;
        z = position->z - 256.0f;
        position->z = z;
        position->x = x;
        z = 0.0f - z;
        position->x = x - frame_matrix->pos.x;
        z -= frame_matrix->pos.y;
        position->z = z;
        turn = RwMatrixCreate();
        do {
            turn->right.x = turn->up.y = turn->at.z = 1.0f;
            turn->right.y = turn->right.z = turn->up.x = 0.0f;
            turn->up.z = turn->at.x = turn->at.y = 0.0f;
            turn->pos.x = turn->pos.y = turn->pos.z = 0.0f;
            turn->flags |= 0x20003;
        } while (0);
        v.x = position->x;
        v.y = position->y;
        v.z = position->z;
        axis.x = 1.0f;
        axis.y = 0.0f;
        axis.z = 0.0f;
        RwMatrixRotate(turn, &axis, 180.0f, 2);
        axis.x = 0.0f;
        axis.y = 1.0f;
        axis.z = 0.0f;
        RwMatrixRotate(turn, &axis, 180.0f, 0);
        RwV3dTransformVectors(&v, &v, 1, turn);
        RwMatrixDestroy(turn);
        position->x = v.x;
        position->y = v.y;
        position->z = v.z;
    }
}

#endif
