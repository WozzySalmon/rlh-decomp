/* fx_assign_nearest_lights_to_bounds 0x188cb0: byte for byte the original's (match_check.py: MATCH, 2026-11-18,
 * the clear loop's counter is reserved s2 by a register-reserving asm after the length call, so the reach address
 * fills the call's delay slot).
 * Fills the four shared light slots for the world's bounding box: it
 * searches the Light actors (kind 17) around the box's centre within half its diagonal, keeps the four nearest ones
 * that are on, light models (word 7 bit 0) and do not skip the room ambient (the skip list's word 37 not 0x30), then
 * clears each slot's four RenderWare lights and sets the slot up from the light it kept. The scoring, the skip tests
 * and the slot walk are verified from the words; the union of the search's vector with the clearing colour is the
 * original's (both live at sp+0xa0). */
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
    register RwObject *obj asm("$3"); /* nudge: flags pointer in v1, no call here */
    Actor *cand;
    float score;
    float dx, dy, dz;
    int i, next;
    register float supx asm("$f6"); /* nudge: box sup components keep their registers */
    register float supy asm("$f5");
    float supz;
    int j;
    int clear_n;
    short lit;
    int on;
    register int near_off asm("$19"); /* nudge: the near offset is s3 */
    register Actor **nearp asm("$2"); /* nudge: near pointer in v0 */

    asm volatile("");   /* nudge: keep the prologue's saves in the original order */

    {
        register float infx asm("$f2"); /* nudge: inf components */
        register float infy asm("$f1");
        register float infz asm("$f3");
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

        asm volatile("");   /* nudge: the original's 0.5f is made after the three sums */
        centre.x = sx * 0.5f;
        centre.y = sy * 0.5f;
        centre.z = sz * 0.5f;
    }
    asm volatile("");   /* nudge: the original stores the centre before the reach sums */
    reach.x = supx - centre.x;
    {
        float ry = supy - centre.y;
        asm volatile(""); /* nudge: the y store waits for the z subtraction */
        reach.y = ry;
    }
    reach.z = supz - centre.z;
    asm volatile("");   /* nudge: the call's address is made after the reach stores */
    radius = RwV3dLength(&reach);
    clear_n = 3;
    /* nudge: reserve every caller-saved register and s0/s1, so the clear counter is allocated s2 and is issued
     * after the call, leaving the reach address for the call's delay slot (emits no instruction) */
    asm volatile("" ::: "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$16", "$17");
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
    asm("" : "=&r"(cand) : "0"(cand)); /* nudge: keep the last candidate live until the slot store */
        {
            register int off asm("$2"); /* nudge: the 24, then the product, in v0 */
            void **slotp;
            off = 24;
            off = i * off;
            asm("" : "=&r"(off) : "0"(off)); /* nudge: product in v0 */
            slotp = (void **)((char *)actor_light_slots + off);
            asm("" : "=&r"(near_off) : "0"(near_off), "r"(slotp)); /* nudge: near pointer after the slot pointer */
            nearp = (Actor **)((char *)near + near_off);
            asm("" : "=&r"(slotp) : "0"(slotp), "r"(nearp)); /* nudge: hold the store past the near pointer */
            *slotp = 0;
        }
        asm volatile("" : : "r"(i)); /* nudge: hold i for the setup call's argument */
        if (*nearp != 0)
            actor_light_slot_setup(i, *nearp, 0xffffffff);
    }
}
