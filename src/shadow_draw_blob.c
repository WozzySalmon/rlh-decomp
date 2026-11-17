/* shadow_draw_blob 0x154530: byte for byte the original's (match_check.py: MATCH, 2026-11-16, since r698/r912:
 * local function-pointer cast for the 4-byte RwRGBA argument, and shadow.h's int return).
 * Draws an actor's blob shadow: a square of half the actor's bounding radius a side,
 * turned with the actor and lying 0.2 above its position, in the `circle` texture of bitmap slot 53, black and
 * opaque, as two immediate-mode triangles. Gives up (returning 0; 1 when it draws) when the actor is farther from
 * the camera than the far plane (across the floor), when its flags have 0x60000, or when the texture can't be
 * loaded (verified from the words: the two early returns put v0 = 0 in their branch-delay slots and the tail sets
 * v0 = 1 after the draw, so the header needs `int`, not `void`; its callers ignore the value).
 *
 * Matched with the header's second shadow_im2d_vertex_set parameter changed from `unsigned int` to `RwRGBA`: the
 * original copies a 4-byte colour into a second local before every vertex and passes it as a struct by value, and
 * that whole-struct pass is what puts `and a1,a1,s1` (the mask 0xffffffff materialised once, in s1) in each call's
 * delay slot. The local shapes below are load-bearing: the order of the declarations and of the corner statements
 * is what gives the original's f20-f29 allocation and its instruction order. */
#include "shadow.h"
#include "bitmap.h"
#include "camera.h"
#include "camera_scene.h"
#include "attach.h"
#include "sound.h"
#include "system.h"

/* The same 64 bytes as a RwMatrix, 8-aligned, so a copy is ld/sd pairs as in the original. */
/* nudge: the original's caller passes a 4-byte colour record by value, while this translation unit's
 * header declares the callee's colour as unsigned int. The cast gives the caller-side record ABI without
 * changing the shared header (r698/r912). */
typedef void (*VertexSet)(ShadowBorderVertex *, RwRGBA, float, float, float, float, float);

typedef struct BlobMatrix {
    long align8[0];
    RwMatrix matrix;
} BlobMatrix;

int shadow_draw_blob(Actor *actor)
{
    RwV3d target;        /* sp+0x00 the actor's target position, copied */
    RwV3d eye;           /* sp+0x10 the camera's eye */
    RwV3d delta;         /* sp+0x20 eye - target */
    RwV3d position;      /* sp+0x30 the target position, copied again */
    RwV3d centre;        /* sp+0x40 (position.x, position.y + 0.2, position.z) */
    BlobMatrix matrix;   /* sp+0x50 the actor's (or its attachment's) matrix */
    void *first;         /* nudge: a named local for the texture's first word is the original's load-before-store order */
    RwV3d *point;
    BlobMatrix *source;
    RwRGBA colour;       /* sp+0x90 black with a 255 alpha byte */
    RwRGBA word;         /* the colour copied again per vertex; its 16-byte-aligned copy temp is sp+0xa0 */
    unsigned char *colour_bytes;   /* nudge: a pointer destination keeps the memset a call, as the original's is, so
                                    * the corners live across it and take the callee-saved registers f20-f29 */
    float py;            /* nudge: a named local for position.y holds it in f20 across the call, not a stack reload */
    float radius;
    float ax, bz;                /* half an edge's x and z parts: the first row's x and z times the radius */
    float x0, x1, x2, x3;        /* the square's four corners, turned with the actor */
    float z0, z1, z2, z3;
    float far;

    point = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    target.x = point->x;
    target.y = point->y;
    target.z = point->z;
    camera_eye_position(&eye, &game_camera);
    delta.x = eye.x - target.x;
    delta.y = eye.y - target.y;
    delta.z = eye.z - target.z;
    far = camera_far(&game_camera);
    if (delta.x * delta.x + delta.z * delta.z > far * far)
        return 0;
    if (actor->flags & 0x60000)
        return 0;
    if (bitmap_slots[53] == 0) {
        bitmap_slot_load_default("circle.bmp", "circle.bmp", 53);
        if (bitmap_slots[53] == 0)
            return 0;
    }
    if (shadow_blob.texture != bitmap_slots[53]) {
        first = *(void **)bitmap_slots[53];
        shadow_blob.texture = bitmap_slots[53];
        shadow_blob.texture_first = first;
    }
    point = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    position.x = point->x;
    py = point->y;
    position.y = py;
    position.z = point->z;
    source = actor->attach ? (BlobMatrix *)path_point_position(actor->attach) : (BlobMatrix *)&actor->right;
    matrix = *source;
    radius = actor->bounding_radius;
    ax = matrix.matrix.right.x * radius;
    bz = matrix.matrix.right.z * radius;
    centre.x = position.x;
    centre.y = py + 0.2f;
    centre.z = position.z;
    x0 = (centre.x - bz) - ax;
    z0 = (centre.z + ax) - bz;
    x1 = (centre.x + bz) - ax;
    z1 = (centre.z - ax) - bz;
    x2 = (centre.x - bz) + ax;
    z2 = (centre.z + ax) + bz;
    x3 = (centre.x + bz) + ax;
    z3 = (centre.z - ax) + bz;
    colour_bytes = (unsigned char *)&colour;
    memset(colour_bytes, 0, 4);
    colour.alpha = 255;
    word = colour;
    ((VertexSet)shadow_im2d_vertex_set)(&shadow_blob.vertices[0], word, 0.0f, 0.0f, x0, centre.y, z0);
    word = colour;
    ((VertexSet)shadow_im2d_vertex_set)(&shadow_blob.vertices[1], word, 1.0f, 0.0f, x1, centre.y, z1);
    word = colour;
    ((VertexSet)shadow_im2d_vertex_set)(&shadow_blob.vertices[2], word, 0.0f, 1.0f, x2, centre.y, z2);
    word = colour;
    ((VertexSet)shadow_im2d_vertex_set)(&shadow_blob.vertices[3], word, 1.0f, 0.0f, x1, centre.y, z1);
    word = colour;
    ((VertexSet)shadow_im2d_vertex_set)(&shadow_blob.vertices[4], word, 1.0f, 1.0f, x3, centre.y, z3);
    word = colour;
    ((VertexSet)shadow_im2d_vertex_set)(&shadow_blob.vertices[5], word, 0.0f, 1.0f, x2, centre.y, z2);
    RwRenderStateSet(7, 2);
    RwRenderStateSet(6, 1);
    RwRenderStateSet(10, 1);
    RwRenderStateSet(11, 6);
    RwRenderStateSet(1, *(void **)bitmap_slots[53]);
    if (rw_im3d_transform(shadow_blob.vertices, 6, 0, 1)) {
        RwIm3DRenderPrimitive(3);
        RwIm3DEnd();
    }
    shadow_count_reset++;
    return 1;
}
