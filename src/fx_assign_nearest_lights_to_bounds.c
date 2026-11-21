/* fx_assign_nearest_lights_to_bounds 0x188cb0: UNCHECKED (match_check.py: NO MATCH, 58 words differ, ours 194
 * words, original 194; without the clobber and pins the prologue's saves, the box's float components and the clear
 * counter take other places, and the schedule follows them; 2026-11-20: was a forced match, its nine register pins
 * and eleven empty asms dropped by the owner's rule of 2026-11-19). The forced match's notes: the clear loop's
 * counter is reserved s2 by a register-reserving asm after the length call, so the reach address fills the call's
 * delay slot.
 * Fills the four shared light slots for the world's bounding box: it
 * searches the Light actors (kind 17) around the box's centre within half its diagonal, keeps the four nearest ones
 * that are on, light models (word 7 bit 0) and do not skip the room ambient (the skip list's word 37 not 0x30), then
 * clears each slot's four RenderWare lights and sets the slot up from the light it kept. The scoring, the skip tests
 * and the slot walk are verified from the words; the union of the search's vector with the clearing colour is the
 * original's (both live at sp+0xa0).
 * 2026-11-21: 60 -> 58 from the callees' real return types (gs_reg_set, DIntr/EIntr, RpLightSetColor, RwMatrixInvert).
 */
#include "light.h"
#include "actor_kind.h"
#include "attach.h"
#include "renderware.h"
#include "actor_update.h"
#include "water.h"
#include "system.h"

/* One of the four lights kept: the Light actor and its score (the squared distance from the box's centre), lower
 * first (verified: the comparison, the insert and the memmove below). */
typedef struct LitNear {
    Actor *light;                /* +0x00 the Light actor */
    float score;                 /* +0x04 its squared distance from the box's centre */
} LitNear;

/* The Light actor's four skip kinds, the words from its data block +0x88: the actor kinds it does not light. The
 * fourth (word 37, +0x94) at 0x30 also skips the room ambient's multiply (verified: actor_select_lights' list and
 * the test below). */
typedef struct LitSkip {
    int kinds[4];                /* +0x00 the four skip kinds, -1... (see actor_select_lights) */
} LitSkip;

/* The original's one 16-byte scratch slot at sp+0xa0: the vector to the light while the lights are scored, then
 * the colour the slots are cleared with (verified: the stores through it and the memset). */
typedef union LitScratch {
    RwV3d offset;
    RwRGBAReal colour;
} LitScratch;

void fx_assign_nearest_lights_to_bounds(RpWorld *world)
{
    RwBBox *box = &world->bounding_box;
    float radius;
    RwV3d centre;
    RwV3d reach;
    LitNear near[4];
    ActorQuery query;
    LitScratch scratch;
    LitSkip *skip;
    LightData *data;
    LightSlot *slot;
    RwV3d *mid;
    RwV3d *from;
    void **light;
    RwObject *obj;
    Actor *cand;
    float score;
    float dx, dy, dz;
    int i, next;
    float supx;
    float supy;
    float supz;
    int j;
    int clear_n;
    short lit;
    int on;
    int near_off;
    Actor **nearp;


    {
        float infx;
        float infy;
        float infz;
        float sx, sy, sz;
        supx = box->sup.x;
        infx = box->inf.x;
        supy = box->sup.y;
        infy = box->inf.y;
        supz = box->sup.z;
        infz = box->inf.z;

        sx = supx + infx;
        sy = supy + infy;
        sz = supz + infz;

        centre.x = sx * 0.5f;
        centre.y = sy * 0.5f;
        centre.z = sz * 0.5f;
    }
    reach.x = supx - centre.x;
    {
        float ry = supy - centre.y;
        reach.y = ry;
    }
    reach.z = supz - centre.z;
    radius = RwV3dLength(&reach);
    clear_n = 3;
    {
        char *sp;
        char *lp;
        sp = (char *)&near[0].score;
        lp = (char *)&near[0].light;
        for (; clear_n >= 0; clear_n--) {
            *(Actor **)lp = 0;
            lp += sizeof(LitNear);
            *(float *)sp = 0.0f;
            sp += sizeof(LitNear);
        }
    }
    actor_query_init_ret(&query, 0, &centre, radius, 0.0f);
    actor_query_set_kind(&query, KIND_LIGHT);
    while ((cand = actor_query_iterate(&query)) != 0) {
        data = (LightData *)(ACTOR_DATA(cand));
        skip = (LitSkip *)((char *)data + (int)&((LightData *)0)->exclude_kinds[0]);
        mid = &centre;
        from = cand->attach ? actor_target_position(cand->attach) : &cand->pos;
        on = data->on;
        dx = mid->x - from->x;
        dy = mid->y - from->y;
        dz = mid->z - from->z;
        score = dx * dx + dy * dy + dz * dz;
        scratch.offset.x = dx;
        scratch.offset.y = dy;
        scratch.offset.z = dz;
        if (on == 0)
            continue;
        lit = (!(data->flags & 1));
        if (lit)
            continue;
        if (*(int *)((char *)skip + (int)&((LightData *)0)->exclude_word37 - 0x88) == KIND_BIOGROWTH)
            lit = 1;
        if (lit)
            continue;
        for (i = 0; i < 4; i++) {
            if (score < near[i].score) {
                if (i < 3)
                    memmove(&near[i + 1], &near[i], (3 - i) * sizeof(LitNear));
                near[i].light = cand;
                near[i].score = score;
                break;
            }
            /* an empty slot takes the light whatever its score (verified) */
            if (near[i].light == 0) {
                near[i].light = cand;
                near[i].score = score;
                break;
            }
        }
    }
    for (i = 0; i < 4; i = next) {
        near_off = i * 8;
        next = i + 1;
        j = 3;
        slot = &actor_light_slots[i];
        light = (void **)((char *)actor_light_slots + 4 + i * 24);
        for (; j >= 0; j--) {
            memset(&scratch, 0, sizeof(scratch));
            RpLightSetColor(*light, &scratch.offset);
            obj = (RwObject *)*light;
            obj->flags = 0;
            light++;
        }
        {
            int off;
            void **slotp;
            off = 24;
            off = i * off;
            slotp = (void **)((char *)actor_light_slots + off);
            nearp = (Actor **)((char *)near + near_off);
            *slotp = 0;
        }
        if (*nearp != 0)
            actor_light_slot_setup(i, *nearp, 0xffffffff);
    }
}
