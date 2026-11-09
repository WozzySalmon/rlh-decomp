/* weapon_throw 0x1460b8: UNCHECKED (match_check.py: NO MATCH, 64 words differ, ours 93 words, original 94; it returns the thrown actor; the original keeps the weapon's attach record in a second register (a1) so its holder test is not merged with the owner's, ours merges the two tests)
 * Throws the weapon (types 0x125 and 0x71, the thrown kinds; verified from the disassembly, roles inferred): makes a kind 19 actor at the holder's position with a 204-byte data block (word 1 = -1, word 3 = the weapon's type), owned by the weapon's holder (its attach record's parent) and oriented like the holder. Type 0x125 gets a random spin (-15 to 15, at record offset 124), model 113 and clip 104 (play once); type 0x71 model 114; any other model 113. Then it is placed at the holder's position. Returns the new actor. */
#include "weapon.h"
#include "player.h"
#include "actor_create.h"
#include "attach.h"
#include "rand.h"
#include "system.h"

/* the data block actor_create copies into the thrown actor (204 bytes) */
typedef struct ThrownData {
    char unknown_00[0x04];
    int word_04;                 /* +0x04 -1 */
    char unknown_08[0x04];
    int type;                    /* +0x0c the weapon's type */
    char unknown_10[0x6c];
    float spin;                  /* +0x7c type 0x125: random -15 to 15 */
    char unknown_80[0x4c];
} ThrownData;

Actor *weapon_throw(Weapon *weapon)
{
    char *d = (char *)weapon + 0x168;
    RwV3d pos;
    ThrownData rec;
    RwV3d *p;
    Actor *owner;
    Actor *parent;
    RwMatrix *matrix;
    Actor *thrown;
    Attach *attach;

    p = weapon->actor.attach ? actor_target_position(weapon->actor.attach) : &weapon->actor.pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    memset(&rec, 0, sizeof(rec));
    attach = (Attach *)weapon->actor.attach;
    rec.word_04 = -1;
    rec.type = *(int *)(d + 12);
    owner = weapon->actor.attach ? ((Attach *)weapon->actor.attach)->parent : 0;
    parent = attach ? attach->parent : 0;
    matrix = parent->attach ? path_point_position(parent->attach) : (RwMatrix *)&parent->right;
    thrown = actor_create(19, 0, &pos, matrix, &rec, (int)owner, 0);
    switch (*(int *)(d + 12)) {
    case 0x125:
        rec.spin = rand_float_range(-15.0f, 15.0f);
        actor_change_model(thrown, 113);
        actor_start_clip(thrown, 104, 2);
        break;
    case 0x71:
        actor_change_model(thrown, 114);
        break;
    default:
        actor_change_model(thrown, 113);
        break;
    }
    actor_set_body_position(thrown, &pos);
    return thrown;
}
