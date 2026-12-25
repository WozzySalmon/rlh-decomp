/* container.h: the container (actor kind 33: a chest or locker holding
 * items the player takes) and the examine object (kind 36). Data blocks
 * start at actor +0x168; offsets here are from there. Verified from the
 * disassembly unless marked; roles inferred. */
#ifndef CONTAINER_H
#define CONTAINER_H
#include "rlh.h"
#include "strings.h"
#include "sound.h"
#include "screen.h"
#include "gameplay.h"
#include "inventory.h"
#include "player.h"
#include "cone.h"
#include "path.h"
#include "scriptent.h"

#define CONTAINER_IDLE    0   /* closed, can be used (inferred) */
#define CONTAINER_OPENING 1   /* its opening clip plays (inferred) */
#define CONTAINER_OPEN    2   /* items taken (inferred) */
#define CONTAINER_EMPTY   3   /* nothing left to take, in the one-at-a-time mode (inferred) */

typedef struct ContainerItem {
    int type;                    /* item type; 0 none */
    int count;                   /* how many */
} ContainerItem;

typedef struct ContainerData {
    int model;                   /* +0x00 the model group container_init changes the actor to when it differs
                                  * (verified: container_init's first-word read) */
    char unknown_04[0x10];       /* +0x04..+0x13 words 1 to 4 of the common block head; nothing reads them through this
                                  * view (verified: no use) */
    int flag_a;                  /* +0x14 trigger that must be set (verified) */
    int flag_b;                  /* +0x18 second trigger that must be set (verified) */
    int output_set;              /* +0x1c trigger set when opened */
    int flag_blocked;            /* +0x20 trigger that must be clear */
    int output_clear;            /* +0x24 trigger cleared when opened */
    float range;                 /* +0x28 reach; 0 none */
    int point;                   /* +0x2c index of the path point the use cone is tested toward; negative: the container itself (message 0x2c; inferred role) */
    char unknown_30[0x04];       /* +0x30 word 12: nothing reads it (verified: no use in container_*.c) */
    int user_type;               /* +0x34 type of the actor that may use it */
    int use_message;             /* +0x38 nonzero: a use sends the player this message instead of opening (inferred) */
    int receiver_decl;           /* +0x3c declaration index of the actor told (message 0x42) when opened / while the player is near */
    int pending_decl;            /* +0x40 declaration index of the actor sent with it; -1 once sent */
    int open_sound;              /* +0x44 sound played when it starts to open (verified) */
    int locked;                  /* +0x48 nonzero: needs the key item in the inventory first; cleared when it has it */
    int key_item;                /* +0x4c the item type that unlocks it */
    int exclusive;               /* +0x50 nonzero: refuses to open if the player already holds any of its items or the extra one */
    int extra_item;              /* +0x54 an extra item type checked with exclusive */
    int one_at_a_time;           /* +0x58 nonzero: the player takes one of each item per use */
    ContainerItem items[6];      /* +0x5c what it holds */
    char unknown_8c[0x08];       /* +0x8c..+0x93 after the six items: nothing reads it (verified: no use) */
    Actor *giver;                /* +0x94 who opened it; container_take gives to the controlled actor (inferred) */
    int near_told;               /* +0x98 container_update's last state of the nearness told to the receiver */
} ContainerData;

#define CONTAINER_DATA(a) ((ContainerData *)ACTOR_DATA(a))

/* The examine object's data block. */
typedef struct ExamineData {
    char unknown_00[0x14];       /* +0x00..+0x13 the block's first five words (model, world section, draw flags, type,
                                  * spawner in the kinds that use them); nothing reads them through this view
                                  * (verified) */
    int flag_a;                  /* +0x14 trigger that must be set; cleared when it fires (verified) */
    int flag_b;                  /* +0x18 second trigger that must be set (verified) */
    int output_set;              /* +0x1c trigger set when the common update fires (verified: ScriptEntData.output_set) */
    int flag_blocked;            /* +0x20 trigger that must be clear */
    int output_clear;            /* +0x24 trigger cleared when it fires (verified: ScriptEntData.output_clear) */
    float range;                 /* +0x28 reach; 0 none */
    int fires_message;           /* +0x2c nonzero: examine_fire also tells the receiver (see +0x48) */
    int user_type;               /* +0x30 actor type that may use it (verified: ScriptEntData.user_type) */
    unsigned int cone;           /* +0x34 use view cone, degrees (verified: ScriptEntData.cone) */
    int voice[3];                /* +0x38 the voice-over ids (first play, then two choices) */
    int speaker_decl;            /* +0x44 declaration index of the actor playing the sound */
    int near_decl;               /* +0x48 declaration index of the actor told about nearness (message 0x42) */
    int sent_decl;               /* +0x4c declaration index of the actor sent with it; -1 once sent */
    int region;                  /* +0x50 region index; positive: a flash is drawn while the player is in it */
    int flash_colour;            /* +0x54 packed colour of the flash (7 bits of red at 17, green at 9, blue at 1) */
    int played;                  /* +0x58 first play done */
    int near_told;               /* +0x5c nearness last told */
    int armed;                   /* +0x60 set by message 1, cleared by 2 */
} ExamineData;

#define EXAMINE_DATA(a) ((ExamineData *)ACTOR_DATA(a))

/* The receipt shown after taking (6 items) and the text buffer of the empty-container message. */
extern ContainerItem container_receipt[6] AT(0x411500);
extern char container_text[0x40] AT(0x411530);
extern char *item_names[] AT(0x3bd158);       /* the table string_lookup reads item names from (open) */

void container_take(Actor *container, Actor *taker);       /* 0x100778 */
void container_give(Actor *container, Actor *user);        /* 0x1009f8 */
void container_update(Actor *actor);                       /* 0x100c50 */
int container_message(Actor *actor, Actor *sender, int message, int data, int *reply);   /* 0x100f08 */
int container_serialize(Actor *actor, int mode, char *buffer);   /* 0x101288 */
void examine_init(Actor *actor);                           /* 0x101e68 */
void examine_fire(Actor *actor);                           /* 0x101968 */
int examine_message(Actor *actor, Actor *sender, int message, int *data, int *reply);   /* 0x101a98 */
void examine_update(Actor *actor);                         /* 0x101b48 */
int examine_serialize(Actor *actor, int mode, char *buffer);    /* 0x101e78 */

/* strings_res (the string table) is declared in screen.h, included above. */

void container_init(Actor *actor);                         /* 0x100ec0 */
#endif
