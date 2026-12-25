/* shadow_register 0x153088: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Called as a level loads: clears the shadow table (100 slots, 1600 bytes) and its count, which sits right after
 * the table (0x2db480; verified from the `1600(base)` address), then walks the actor list and registers every
 * actor of kind 5 to 7 that is the player (kind 5, shadow byte 3) or whose shadow word is 3 or 1 (the byte is
 * kept) (verified from the words; the meaning of the values is open). */
#include "shadow.h"
#include "actor_kind.h"
#include "save.h"
#include "system.h"

typedef struct ShadowTable {   /* shadow_slots and the word after it, as the original reaches them (one base register) */
    ShadowSlot slots[SHADOW_SLOTS];
    int count;                   /* +0x640 (0x2db480) */
} ShadowTable;
#define shadow_table ((ShadowTable *)shadow_slots)

typedef struct ShadowExtra {   /* the record at Actor +0x168; only the shadow word at +0x38 (actor +0x1a0) is read */
    char unknown_00[0x38];       /* +0x00 the kind's data words 0-13; only +0x38 is read (verified) */
    int shadow;                  /* +0x38 (verified) */
} ShadowExtra;

void shadow_register(void)
{
    int i;
    int count;
    Actor *actor;
    ShadowExtra *extra;

    count = *actor_list_count;
    shadow_table->count = 0;   /* before the memset (harmless): the original's store sits in the call's delay slot */
    memset(shadow_table->slots, 0, 1600);
    for (i = 0; i < count; i++) {
        actor = actor_list_at(&actor_list_pool, i);
        if ((unsigned int)(actor->kind - KIND_PLAYER) <= 2) {
            extra = (ShadowExtra *)(ACTOR_DATA(actor));
            if (actor->kind == KIND_PLAYER || extra->shadow == 3 || extra->shadow == 1) {
                shadow_table->slots[shadow_table->count].actor = actor;
                if (actor->kind == KIND_PLAYER)
                    shadow_table->slots[shadow_table->count].shadow = 3;
                else
                    shadow_table->slots[shadow_table->count].shadow = (unsigned char)extra->shadow;
                shadow_table->count++;
            }
        }
    }
}
