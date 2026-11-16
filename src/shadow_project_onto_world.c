/* shadow_project_onto_world 0x154c20: walks the world's sector tree with the shadow's clip
 * box and gathers the triangles of the sectors the box reaches into shadow_triangles (up to
 * 1024, three vertex positions each); the count ends in shadow_projected_count. A triangle is
 * taken when its material is fully opaque (alpha 255) and its texture has no mask name. */
#include "shadow.h"
#include "movie_timer.h"

/* A node of the world's sector tree. Its leaves are sectors, so the same bytes hold either a
 * node's two children or a sector's geometry arrays; the cast below says which. Offsets
 * verified from the words; what the tree's numbers mean is open. */
typedef struct ReceiverNode {
    int plane;                        /* +0x00 a byte offset into the clip table (four floats per
                                       * node); negative in a sector (verified) */
    char unknown_04[0x04];
    struct ReceiverNode *near_child;  /* +0x08 the child the box's near side descends into (verified) */
    struct ReceiverNode *far_child;   /* +0x0c the child the far side takes, or the one left for
                                       * later on the stack when the near side is also inside (verified) */
    float high;                       /* +0x10 compared with the clip table's fourth float (verified) */
    float low;                        /* +0x14 compared with the clip table's first float (verified) */
} ReceiverNode;

/* A sector, the leaf form of a node: the sector's own geometry arrays. */
typedef struct ReceiverSector {
    int plane;                        /* +0x00 negative in a sector (verified) */
    void *triangles;                  /* +0x04 8-byte triangle records (verified) */
    void *vertices;                   /* +0x08 the vertex array, 12 bytes each (verified) */
    char unknown_0c[0x80];
    unsigned short material_table;    /* +0x8c the index of the sector's material table (verified) */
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
    void **material_tables;           /* +0x10 12-byte records, each starting with a material list (verified) */
    char unknown_14[0x08];
    ReceiverNode *root;               /* +0x1c the sector tree's first node (verified) */
} ReceiverWorld;

/* The stack of sectors still to walk holds 64 (the original's frame, verified). */
#define RECEIVER_NODE_STACK 64
/* The states of a sector's group walk: 34 (the original's frame, verified). */
#define RECEIVER_STATE_STACK 34

void shadow_project_onto_world(void *world_opaque, float *planes)
{
    ReceiverWorld *world = world_opaque;
    ReceiverNode *node = world->root;
    ReceiverNode *nodes[RECEIVER_NODE_STACK];   /* the far children still to take (verified) */
    int nodes_pushed = 0;
    unsigned int count = 0;

    movie_timer_update();
    for (;;) {
        if (node->plane >= 0) {
            const float *clip = (const float *)((char *)planes + node->plane);

            if (clip[3] < node->high) {
                ReceiverNode *near = node->near_child;

                if (node->low <= clip[0])
                    nodes[++nodes_pushed] = node->far_child;
                node = near;
            } else {
                node = node->far_child;
            }
        } else {
            ReceiverSector *sector = (ReceiverSector *)node;
            ReceiverList *list = *(ReceiverList **)((char *)node + sector_receiver_plugin_offset);

            if (list != 0) {
                ReceiverGroup *group = list->group;
                unsigned int states[RECEIVER_STATE_STACK];   /* the group walks still to take (verified) */
                unsigned int indexes[RECEIVER_STATE_STACK];
                int states_pushed = 0;
                /* 1: walk a mesh's triangles; anything else: the splits (verified) */
                unsigned int state = group->splits != 0 ? 2 : 1;
                unsigned int index = 0;

                for (;;) {
                    if (state == 1) {
                        ReceiverMesh *meshes = group->meshes;
                        unsigned short *indices =
                            (unsigned short *)((char *)list->triangle_indices + meshes[index].first * 2);
                        ReceiverTriangle *triangles = sector->triangles;
                        RwV3d *vertices = sector->vertices;
                        void **materials =
                            *(void ***)((char *)world + 0x10 + sector->material_table * 12);
                        unsigned int triangles_here = meshes[index].count;
                        unsigned int i;

                        for (i = 0; i < triangles_here; i++) {
                            ReceiverTriangle *triangle = &triangles[indices[i]];
                            unsigned char *material = materials[triangle->material];
                            void *texture;
                            RwV3d v0, v1, v2;

                            if (((RpMaterial *)material)->color.alpha != 255)   /* the material's alpha (verified) */
                                continue;
                            texture = ((RpMaterial *)material)->texture;
                            if (texture != 0 && ((RwTexture *)texture)->mask[0] != 0)
                                continue;                    /* a mask name: a cut-out (verified) */
                            v0 = vertices[triangle->vertex[0]];
                            v1 = vertices[triangle->vertex[1]];
                            v2 = vertices[triangle->vertex[2]];
                            if (count < 1024) {
                                shadow_triangles[count].position[0] = v0.x;
                                shadow_triangles[count].position[1] = v0.y;
                                shadow_triangles[count].position[2] = v0.z;
                                shadow_triangles[count].position[3] = v1.x;
                                shadow_triangles[count].position[4] = v1.y;
                                shadow_triangles[count].position[5] = v1.z;
                                shadow_triangles[count].position[6] = v2.x;
                                shadow_triangles[count].position[7] = v2.y;
                                shadow_triangles[count].position[8] = v2.z;
                                count++;
                            }
                        }
                        /* the original pops whatever is at its stack top even when that is the
                         * empty first slot, then leaves: the value is never used (verified) */
                        if (states_pushed >= 0) {
                            state = states[states_pushed];
                            index = indexes[states_pushed];
                        }
                        states_pushed--;
                    } else {
                        ReceiverSplit *split = &((ReceiverSplit *)group->splits)[index];
                        const float *clip = (const float *)((char *)planes + split->plane);

                        if (clip[3] < split->high) {
                            state = split->state_near;
                            index = split->index_near;
                            if (split->low <= clip[0]) {
                                states_pushed++;
                                states[states_pushed] = split->state_far;
                                indexes[states_pushed] = split->index_far;
                            }
                        } else {
                            state = split->state_far;
                            index = split->index_far;
                        }
                    }
                    if (states_pushed < 0)
                        break;
                }
            }
            node = nodes[nodes_pushed];
            nodes_pushed--;
        }
        if (nodes_pushed < 0)
            break;
    }
    movie_timer_update();
    shadow_projected_count = count;
}
