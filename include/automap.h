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
    char unknown_00[0x20];
    void **materials;            /* +0x20 (verified) */
    char unknown_24[0x08];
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
    char unknown_1b6[0x02];
    RpAtomic *object;            /* +0x1b8 an object of the floor whose frame's matrix turns and shifts labels and locks (automap_label_draw reads +4 and then the frame's modelling matrix; inferred) */
    AutomapGeometry *geometry;   /* +0x1bc the floor's geometry; 0 when none (verified) */
    RwV3d *vertices;             /* +0x1c0 raw geometry vertices, 12 bytes each (verified) */
    char unknown_1c4[0x04];      /* the original vertex colours (open) */
    unsigned int *explored;      /* +0x1c8 explored bit set, one bit per vertex (verified) */
    AutomapRoom *rooms;          /* +0x1cc (verified) */
    AutomapPart **parts;         /* +0x1d0 (verified) */
    unsigned short room_count;   /* +0x1d4 (verified) */
    char unknown_1d6[0x02];
    struct AutomapSection *section;   /* +0x1d8 the floor's saved record: legend +0x0c, labels +0x10, locks +0x14 (verified) */
} AutomapFloor;

extern AutomapFloor automap_floors[] AT(0x2e03c0);
extern float automap_scale AT(0x2e1834);          /* 0.002 (verified) */
extern int automap_room_id AT(0x2e1838);          /* the room the player is in; 0 none (verified) */
extern float automap_pan_x AT(0x2e183c);          /* world units (verified) */
extern float automap_pan_y AT(0x2e1840);
extern int automap_opened AT(0x2e1844);           /* set by automap_open (verified) */
extern int automap_floor_index AT(0x2e184c);      /* the floor in view (verified) */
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
    char unknown_06[0x02];
    unsigned int *explored;      /* +0x08 explored bit set (verified) */
    AutomapList *legend;         /* +0x0c (verified) */
    AutomapList *labels;         /* +0x10 (verified) */
    AutomapList *locks;          /* +0x14 positions of locked doors (verified) */
    signed char floor_count;     /* +0x18 floors in this state's array (inferred: read from the first record) */
    char unknown_19[0x27];
} AutomapSection;


extern int automap_loaded AT(0x40fbb0);          /* set when the automap's floors are loaded; cleared by automap_free_room_buffers (inferred) */

/* Helpers the export merged into its neighbours: the list callbacks. */
void automap_free_sections(void *sections);       /* 0x1650e0: the free callback of automap_states (verified: install in automap_reset_cache) */
int automap_state_compare(void *a, void *b) AT(0x1651e0);   /* unnamed: 1 when the two records' first words (the game state) are equal (verified: disassembly; installed by automap_reset_cache) */
int automap_lock_compare(void *a, void *b) AT(0x165218);    /* unnamed, merged into automap_name_empty's export: 1 when two lock records' x and z are equal (verified: disassembly) */

int automap_floor_for_player(void);               /* 0x164358 */
AutomapRoom *automap_find_room_by_id(int id);     /* 0x165658 */
void automap_room_at_player(void);                /* 0x1656a0 */
void automap_paint(void);                         /* 0x165440 */
void automap_reset_cache(void);                   /* 0x1648b8 */
void automap_free_room_buffers(void);             /* 0x1663f0: frees each floor's section buffers (unless a save is loading), drops the saved state and clears automap_loaded (the port's notes) */
void automap_load(void);                          /* 0x166558: loads the automap (the port's notes; arguments open: none set up by screen09_cb6) */
int automap_name_empty(char **record, const char *name);   /* 0x1651f8 */
void automap_label(int id, int kind, RwV3d *position);     /* 0x165250 */
void automap_add_lock(RwV3d *position);           /* 0x165398 */

/* The sorted lists the automap keeps (list.c, 0x17ae60-): the arguments are inferred from the calls. */
void list_free_all(AutomapList *list);            /* 0x17ae60 */
void list_init(AutomapList *list, void (*free_cb)(void *), int (*compare_cb)(void *, void *));   /* 0x17af48 */
int list_add(AutomapList *list, AutomapNode *after, void *item);   /* 0x17af60: links a new node after `after` (0: at the head); returns 0, or -1 when the allocation fails (verified) */
int list_remove(AutomapList *list, AutomapNode *prev, void **data_out);   /* 0x17b020: unlinks the node after `prev` (0: the head), gives its data in *data_out and frees it; 0 done, -1 nothing to remove (verified) */
void *list_find(AutomapList *list, void *key);    /* 0x17aed0: nonzero when an item compares equal to key (inferred) */
extern char automap_label_names[] AT(0x3bd120);   /* the offset table string_lookup reads label names from (open) */
extern char automap_legend_names[] AT(0x3bcfa0);  /* likewise the legend texts (open) */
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

#endif
