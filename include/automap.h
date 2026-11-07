/* automap.h: the automap's floors, rooms and saved records (0x164000-
 * 0x168a48). Offsets from the disassembly (verified); meanings from the
 * port's automap-rules.md. Labels: verified, inferred, open. */
#ifndef AUTOMAP_H
#define AUTOMAP_H
#include "rlh.h"
#include "maths.h"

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
typedef struct AutomapFloor {
    char unknown_00[0x1bc];
    int geometry;                /* +0x1bc nonzero when the floor has geometry (inferred: automap_explore only tests it) */
    RwV3d *vertices;             /* +0x1c0 raw geometry vertices, 12 bytes each (verified) */
    char unknown_1c4[0x04];      /* the original vertex colours (open) */
    unsigned int *explored;      /* +0x1c8 explored bit set, one bit per vertex (verified) */
    AutomapRoom *rooms;          /* +0x1cc (verified) */
    AutomapPart **parts;         /* +0x1d0 (verified) */
    unsigned short room_count;   /* +0x1d4 (verified) */
    char unknown_1d6[0x06];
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
    int count;                   /* +0x00 */
    char unknown_04[0x08];
    AutomapNode *head;           /* +0x0c */
} AutomapList;
extern AutomapList automap_states AT(0x2e03a8);   /* one node per game state; data is its AutomapSection array */

/* A legend entry, a label and a lock as saved. */
typedef struct AutomapLegend { char unknown_00[0x08]; int index_a; int index_b; } AutomapLegend;   /* +0x08, +0x0c */
typedef struct AutomapLabel { char unknown_00[0x10]; RwV3d position; char unknown_1c[0x04]; int index; char unknown_24[0x0c]; } AutomapLabel;   /* position +0x10, index +0x20 */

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


int automap_floor_for_player(void);               /* 0x164358 */
AutomapRoom *automap_find_room_by_id(int id);     /* 0x165658 */
void automap_room_at_player(void);                /* 0x1656a0 */
void automap_paint(void);                         /* 0x165440 */
void automap_reveal(void);
void automap_explore(void);
void automap_open(void);
void automap_input(void);
void automap_floor_sync(void);
int automap_persist_save(char *buffer);
int automap_persist_load(char *buffer);           /* 0x1681a8 */
int automap_persist(int flags, char *buffer);
unsigned int adler32(unsigned int adler, const void *data, int length);   /* 0x1641b8 */

#endif
