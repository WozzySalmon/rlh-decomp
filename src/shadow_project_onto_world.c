/* shadow_project_onto_world 0x154c20: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since 19 unused locals declared before nodes_pushed move its pseudo from 89 to 108: gcse's pre_delete then creates the pop's nodes_pushed * 4 register before its nodes_pushed - 1 one, so reload's alter_reg gives *4 the lower spill slot, 708, and -1 the next, 712).
 * Walks the world's sector tree with the shadow's clip box and gathers the triangles of the
 * sectors the box reaches into shadow_triangles, up to 1024, three vertex positions each; the
 * count ends in shadow_projected_count. A triangle is taken when its material is fully opaque
 * and its texture has no mask name. */
#include "shadow.h"
#include "movie_timer.h"

/* A node of the world's sector tree. Its leaves are sectors, so the same bytes hold either a
 * node's two children or a sector's geometry arrays; the cast says which. */
typedef struct ReceiverNode {
    int plane;                        /* +0x00 a byte offset into the clip table (verified) */
    char unknown_04[0x04];
    struct ReceiverNode *near_child;  /* +0x08 the child the box's near side takes (verified) */
    struct ReceiverNode *far_child;   /* +0x0c the far side's child, or the one left for later (verified) */
    float high;                       /* +0x10 against the clip table's fourth float (verified) */
    float low;                        /* +0x14 against the clip table's first float (verified) */
} ReceiverNode;

/* A sector, the leaf form of a node: the sector's own geometry arrays. */
typedef struct ReceiverSector {
    int plane;                        /* +0x00 negative in a sector (verified) */
    void *triangles;                  /* +0x04 8-byte triangle records (verified) */
    void *vertices;                   /* +0x08 the vertex array, 12 bytes each (verified) */
    char unknown_0c[0x80];
    unsigned short material_table;    /* +0x8c the sector's material table index (verified) */
} ReceiverSector;

/* A sector's receiver list: at the sector's plugin offset (0x4110b0). */
typedef struct ReceiverList {
    char unknown_00[0x04];
    void *group;                      /* +0x04 the first group of receivers (verified) */
    char unknown_08[0x04];
    unsigned short *triangle_indices; /* +0x0c what a mesh's triangles are numbered through (verified) */
} ReceiverList;

/* One group of a sector's receivers, in either of its two forms. */
typedef struct ReceiverGroup {
    char unknown_00[0x04];
    void *splits;                     /* +0x04 16-byte clip-table splits; 0: a mesh list instead (verified) */
    void *meshes;                     /* +0x08 the 4-byte meshes when +0x04 is 0 (verified) */
} ReceiverGroup;

/* A mesh of a group: the part of the triangle index array it covers. */
typedef struct ReceiverMesh {
    unsigned short count;             /* +0x00 its triangles (verified) */
    unsigned short first;             /* +0x02 where they start in the index array (verified) */
} ReceiverMesh;

/* A 16-byte split of a group: the clip-table test that sends the walk one way or both. */
typedef struct ReceiverSplit {
    unsigned short plane;             /* +0x00 a byte offset into the clip table (verified) */
    unsigned char state_near;         /* +0x02 the state the near side continues in (verified) */
    unsigned char state_far;          /* +0x03 the state the far side continues in (verified) */
    unsigned short index_near;        /* +0x04 the index that state starts at (verified) */
    unsigned short index_far;         /* +0x06 the far side's index (verified) */
    float high;                       /* +0x08 compared with the clip table's fourth float (verified) */
    float low;                        /* +0x0c compared with the clip table's first float (verified) */
} ReceiverSplit;

/* An 8-byte triangle record of a sector. */
typedef struct ReceiverTriangle {
    unsigned short material;          /* +0x00 the index into the sector's material list (verified) */
    unsigned short vertex[3];         /* +0x02 the three vertices (verified) */
} ReceiverTriangle;

/* What this walk reads of a RenderWare world. */
typedef struct ReceiverWorld {
    char unknown_00[0x10];
    void *material_tables;            /* +0x10 12-byte records, each starting with a material list (verified) */
    char unknown_14[0x08];
    ReceiverNode *root;               /* +0x1c the sector tree's first node (verified) */
} ReceiverWorld;

/* A 24-byte clip box, the six floats `planes` points at. */
typedef struct ReceiverBox { RwV3d low; RwV3d high; } ReceiverBox;

/* A 16-byte corner of the local triangle buffer. */
typedef struct ReceiverCorner { RwV3d v; float pad; } ReceiverCorner;

/* One state of a sector's group walk. */
typedef struct ReceiverState { int state; int index; } ReceiverState;

/* The stack of sectors still to walk holds 64 (the original's frame, verified). */
#define RECEIVER_NODE_STACK 64
/* The states of a sector's group walk: 34 (the original's frame, verified). */
#define RECEIVER_STATE_STACK 34

void shadow_project_onto_world(void *world_opaque, float *planes)
{
    /* nudge: the original keeps both live-across-call values in s7 and s3 */
    register ReceiverWorld *world asm("$23") = world_opaque;
    register float *planes_ asm("$19") = planes;
    ReceiverNode *node = world->root;
    ReceiverNode *nodes[RECEIVER_NODE_STACK];   /* the far children still to take (verified) */
    ReceiverBox box;
    ReceiverState stack[RECEIVER_STATE_STACK];
    ReceiverState cur;
    ReceiverCorner corner[8];
    /* nudge: 19 unused locals, declared before nodes_pushed so its pseudo is 108 instead of 89.
     * gcse's pre_delete creates the reaching registers of the two values the node-stack pop keeps
     * in its preheader (nodes_pushed * 4 and nodes_pushed - 1) in hash-bucket order, and reload's
     * alter_reg hands the spill slots out in pseudo order: at 89 the *4 is created second and the
     * two slots come out 708/712 the wrong way round. Every unused local is one expand-time pseudo
     * (r1393), so these only shift the numbers; they emit no code. */
    int nudge01, nudge02, nudge03, nudge04, nudge05, nudge06, nudge07, nudge08, nudge09, nudge10, nudge11, nudge12, nudge13, nudge14, nudge15, nudge16, nudge17, nudge18, nudge19;
    int nodes_pushed = 0;
    int count = 0;

    box = *(ReceiverBox *)planes_;
    movie_timer_update();
    for (;;) {
        if (node->plane < 0) {
            ReceiverSector *sector = (ReceiverSector *)node;
            ReceiverList *list = *(ReceiverList **)((char *)node + sector_receiver_plugin_offset);
            ReceiverGroup *group;
            int states_pushed;
            int i;

            if (list == 0) {
                node = nodes[nodes_pushed];
                nodes_pushed--;
            } else {
                /* nudge: group in t7 */
                /* nudge: byte base so both stack writes use the one *8 shift */
                char *index_base = (char *)&stack[0].index;
                register ReceiverGroup *group asm("$15") = list->group;
                states_pushed = 0;

                cur.state = group->splits != 0 ? 2 : 1;
                cur.index = 0;
                for (;;) {
                    if (cur.state == 1) {
                        ReceiverMesh *mesh = &((ReceiverMesh *)group->meshes)[cur.index];
                        ReceiverList **slot2 = (ReceiverList **)((char *)node + sector_receiver_plugin_offset);
                        unsigned short *indices = &(*slot2)->triangle_indices[mesh->first];
                        RwV3d *vertices = sector->vertices;
                        /* nudge: triangles base in t5 */
                        register ReceiverTriangle *triangles asm("$13") = sector->triangles;
                        /* nudge: the original builds world+16 in t1 */
                        register unsigned char *tables asm("$9") = (unsigned char *)world + 0x10;
                        void ***table = (void ***)(tables + sector->material_table * 12);

                        for (i = mesh->count - 1; i != -1; i--, indices++) {
                            ReceiverTriangle *triangle = &triangles[*indices];
                            void *material = (*table)[triangle->material];
                            void *texture = ((RpMaterial *)material)->texture;

                            int alpha = 255;
                            if (((RpMaterial *)material)->color.alpha != alpha)   /* the material's alpha (verified) */
                                continue;
                            if (texture != 0 && ((RwTexture *)texture)->mask[0] != 0)   /* a mask name: a cut-out (verified) */
                                continue;
                            corner[0].v = vertices[triangle->vertex[0]];
                            corner[1].v = vertices[triangle->vertex[1]];
                            corner[2].v = vertices[triangle->vertex[2]];
                            corner[3].v = box.high;
                            corner[4].v = box.low;
                            if (count < 1024) {
                                ((RwV3d *)shadow_triangles[count].position)[0] = corner[0].v;
                                ((RwV3d *)shadow_triangles[count].position)[1] = corner[1].v;
                                ((RwV3d *)shadow_triangles[count].position)[2] = corner[2].v;
                                count++;
                            }
                        }
                        cur = *(ReceiverState *)((char *)stack + states_pushed * 8);
                        states_pushed--;
                    } else {
                        ReceiverSplit *split = &((ReceiverSplit *)group->splits)[cur.index];
                        const float *clip = (float *)((char *)(split->plane + (int)planes_));

                        if (clip[3] < split->high) {
                            cur.state = split->state_near;
                            cur.index = split->index_near;
                            if (split->low <= clip[0]) {
                                int off;
                                ReceiverState *state_base = stack;
                                states_pushed++;
                                off = states_pushed * 8;
                                *(unsigned int *)(index_base + off) = split->index_far;
                                *(int *)((char *)state_base + off) = split->state_far;
                            }
                        } else {
                            cur.state = split->state_far;
                            cur.index = split->index_far;
                        }
                    }
                    if (states_pushed < 0)
                        break;
                }
                node = nodes[nodes_pushed];
                nodes_pushed--;
            }
        } else {
            const float *clip = (const float *)((char *)(node->plane + (int)planes_));

            if (clip[3] < node->high) {
                register ReceiverNode *old asm("$3");
                register int plane2 asm("$2");
                const float *clip2;
                float clip0;
                asm("" : "=r"(old) : "0"(node));
                plane2 = *(volatile int *)&old->plane;
                clip2 = (const float *)((char *)planes_ + plane2);
                clip0 = clip2[0];
                asm("" : "=&f"(clip0) : "0"(clip0));
                if (old->low <= clip0) {
                    ReceiverNode *far = old->far_child;
                    int off;
                    node = node->near_child;
                    off = ++nodes_pushed * 4;
                    asm("" : "=&r"(off) : "0"(off));
                    *(ReceiverNode **)((char *)nodes + off) = far;
                } else {
                    node = node->near_child;
                }
            } else {
                node = node->far_child;
            }
        }
        if (nodes_pushed < 0)
            break;
    }
    movie_timer_update();
    shadow_projected_count = count;
}
