/* shadow_draw_blob 0x154530: draws an actor's blob shadow: a square of half the actor's bounding radius a side,
 * turned with the actor and lying 0.2 above its position, in the `circle` texture of bitmap slot 53, black and
 * opaque, as two immediate-mode triangles. Gives up (the original returns 0 there, 1 when it draws, which the
 * header's void hides and its callers ignore) when the actor is farther from the camera than the far plane
 * (across the floor), when its flags have 0x60000, or when the texture can't be loaded (verified from the words). */
#include "shadow.h"
#include "bitmap.h"
#include "camera.h"
#include "camera_scene.h"
#include "attach.h"
#include "sound.h"
#include "system.h"

/* The same 64 bytes as a RwMatrix, 8-aligned, so a copy is ld/sd pairs as in the original. */
typedef struct BlobMatrix {
    long align8[0];
    RwMatrix matrix;
} BlobMatrix;

void shadow_draw_blob(Actor *actor)
{
    RwV3d target;        /* sp+0x00 the actor's target position, copied */
    RwV3d eye;           /* sp+0x10 the camera's eye */
    RwV3d delta;         /* sp+0x20 eye - target */
    RwV3d position;      /* sp+0x30 the target position, copied again */
    RwV3d centre;        /* sp+0x40 (position.x, position.y + 0.2, position.z) */
    BlobMatrix matrix;   /* sp+0x50 the actor's (or its attachment's) matrix */
    RwV3d *point;
    BlobMatrix *source;
    struct { short unknown_00; unsigned char bytes[4]; } colour;   /* sp+0x90 black with a 255 alpha byte */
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
        return;
    if (actor->flags & 0x60000)
        return;
    if (bitmap_slots[53] == 0) {
        bitmap_slot_load_default("circle.bmp", "circle.bmp", 53);
        if (bitmap_slots[53] == 0)
            return;
    }
    if (shadow_blob.texture != bitmap_slots[53]) {
        shadow_blob.texture = bitmap_slots[53];
        shadow_blob.texture_first = *(void **)bitmap_slots[53];
    }
    point = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    position.x = point->x;
    position.y = point->y;
    position.z = point->z;
    source = actor->attach ? (BlobMatrix *)path_point_position(actor->attach) : (BlobMatrix *)&actor->right;
    matrix = *source;
    radius = actor->bounding_radius;
    ax = matrix.matrix.right.x * radius;
    bz = matrix.matrix.right.z * radius;
    centre.x = position.x;
    centre.y = position.y + 0.2f;
    centre.z = position.z;
    x0 = (centre.x - bz) - ax;
    z0 = (centre.z + ax) - bz;
    x1 = (centre.x + bz) - ax;
    z1 = (centre.z - ax) - bz;
    x2 = (centre.x - bz) + ax;
    z2 = (centre.z + ax) + bz;
    x3 = (centre.x + bz) + ax;
    z3 = (centre.z - ax) + bz;
    memset(colour.bytes, 0, 4);
    colour.bytes[3] = 255;
    shadow_im2d_vertex_set(&shadow_blob.vertices[0], *(unsigned int *)colour.bytes, 0.0f, 0.0f, x0, centre.y, z0);
    shadow_im2d_vertex_set(&shadow_blob.vertices[1], *(unsigned int *)colour.bytes, 1.0f, 0.0f, x1, centre.y, z1);
    shadow_im2d_vertex_set(&shadow_blob.vertices[2], *(unsigned int *)colour.bytes, 0.0f, 1.0f, x2, centre.y, z2);
    shadow_im2d_vertex_set(&shadow_blob.vertices[3], *(unsigned int *)colour.bytes, 1.0f, 0.0f, x1, centre.y, z1);
    shadow_im2d_vertex_set(&shadow_blob.vertices[4], *(unsigned int *)colour.bytes, 1.0f, 1.0f, x3, centre.y, z3);
    shadow_im2d_vertex_set(&shadow_blob.vertices[5], *(unsigned int *)colour.bytes, 0.0f, 1.0f, x2, centre.y, z2);
    RwRenderStateSet(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 1);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, *(void **)bitmap_slots[53]);
    if (rw_im3d_transform(shadow_blob.vertices, 6, 0, 1)) {
        RwIm3DRenderPrimitive(3);
        RwIm3DEnd();
    }
    shadow_count_reset++;
}
