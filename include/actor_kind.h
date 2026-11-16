/* actor_kind.h: the actor kinds, the class-table index an actor is made with
 * (actor_create's first argument) and tested by (Actor.kind at +0x20).
 * The class table at 0x2b7710 holds one record pointer a kind, the last at
 * 0x50; each record starts with the class's own name string. Every number
 * and every comment below is that table (verified: the table's bytes, and
 * docs/research/function-map.md section 3 of the port), unless marked.
 * KIND_ALL and KIND_TRIGGER_LIST are not classes: they are the two special
 * values send_to_kind takes (verified: send_to_kind's tests). */
#ifndef ACTOR_KIND_H
#define ACTOR_KIND_H

#define KIND_BOGUSACTOR         0x00   /* bogusactor: the empty class; kinds 0x04, 0x2b and 0x4b share its record */
#define KIND_ACTOR_SPAWN        0x01   /* actor spawn */
#define KIND_SPAWNER            0x02   /* Spawner */
#define KIND_SCOUT_SPAWNER      0x03   /* Scout Spawner */
#define KIND_BOGUSACTOR_04      0x04   /* bogusactor, the record at 0x2b5eb0 again */
#define KIND_PLAYER             0x05   /* Player Character: the player Nick */
#define KIND_NPC                0x06   /* Non-Player Char */
#define KIND_CREATURE           0x07   /* Creature */
#define KIND_VERMIN             0x08   /* Vermin */
#define KIND_DOOR               0x09   /* Door */
#define KIND_AREA               0x0a   /* Area: a data-only declaration */
#define KIND_CAMERA             0x0b   /* Camera */
#define KIND_WEAPON             0x0c   /* Weapon */
#define KIND_SHUTTLE            0x0d   /* Shuttle */
#define KIND_SOUND              0x0e   /* Sound */
#define KIND_DUMMY              0x0f   /* Dummy: a data-only declaration */
#define KIND_EMITTER            0x10   /* emitter: a data-only declaration */
#define KIND_LIGHT              0x11   /* Light */
#define KIND_GIZMO              0x12   /* Gizmo */
#define KIND_AMMO               0x13   /* Ammo: one projectile */
#define KIND_MACHINERY          0x14   /* Machinery */
#define KIND_PROP               0x15   /* Prop */
#define KIND_ITEM               0x16   /* Item */
#define KIND_HEALTH_ITEM        0x17   /* HealthItem */
#define KIND_WATER              0x18   /* Water */
#define KIND_FOOTPRINT_PUDDLE   0x19   /* Footprint Puddle */
#define KIND_MUZZLE_FLASH       0x1a   /* Muzzle Flash */
#define KIND_AMMO_CARTRIDGE     0x1b   /* Ammo Cartridge: a spent shell */
#define KIND_MERGE_ITEM         0x1c   /* MergeItem */
#define KIND_KEY_ITEM           0x1d   /* KeyItem */
#define KIND_THROW_ITEM         0x1e   /* ThrowItem */
#define KIND_ARMOR_ITEM         0x1f   /* ArmorItem */
#define KIND_SPECIAL_ITEM       0x20   /* SpecialItem */
#define KIND_CONTAINER          0x21   /* Container */
#define KIND_AMBIENCE           0x22   /* Ambience: a sound volume */
#define KIND_GOAL               0x23   /* Goal */
#define KIND_EXAMINE            0x24   /* Examine */
#define KIND_CCT                0x25   /* CCT: a terminal */
#define KIND_TIMER              0x26   /* Timer */
#define KIND_MOVIE_PLAYER       0x27   /* Movie Player */
#define KIND_ACTOR_MOVE         0x28   /* actor move */
#define KIND_ASSIGN_VO          0x29   /* assign vo */
#define KIND_RESET_PATROLID     0x2a   /* reset patrolid */
#define KIND_BOGUSACTOR_2B      0x2b   /* bogusactor, the record at 0x2b5eb0 again */
#define KIND_ACTOR_DELETE       0x2c   /* actor delete */
#define KIND_ONEFRAMETRIGGER    0x2d   /* oneframetrigger */
#define KIND_SET_JOURNAL_ENTRY  0x2e   /* Set Journal Entry: journal_add_entry's caller */
#define KIND_SET_JOURNAL_EMAIL  0x2f   /* also named Set Journal Entry; calls journal_add_email (inferred: its body) */
#define KIND_BIOGROWTH          0x30   /* Biogrowth */
#define KIND_CORONA             0x31   /* Corona */
#define KIND_CLIP               0x32   /* Clip: a pickup of a weapon's rounds */
#define KIND_SCENE_MGR          0x33   /* Scene Mgr */
#define KIND_GIRDER             0x34   /* Girder */
#define KIND_FIRE               0x35   /* Fire */
#define KIND_IRIS_DOOR          0x36   /* Iris Door */
#define KIND_REGENERATION_POINT 0x37   /* Regeneration Point */
#define KIND_BOSS_AMBUSH        0x38   /* Ambush Point: a boss's ambush point (boss.h's name) */
#define KIND_SHIELD             0x39   /* Shield */
#define KIND_SHIELD_RECHARGE_POINT 0x3a   /* Shield Recharge Pt */
#define KIND_SHRAPNEL           0x3b   /* Shrapnel: a gib */
#define KIND_MESSAGE_BOX        0x3c   /* Message Box */
#define KIND_EXPLOSION          0x3d   /* Explosion */
#define KIND_DOOR_SPAWN         0x3e   /* door spawn */
#define KIND_PLATFORM           0x3f   /* Platform */
#define KIND_PLATFORM_SUMMONER  0x40   /* Platform Summoner */
#define KIND_SPAWN_CLOSEST      0x41   /* spawn closest */
#define KIND_SPAWN_CLOSEST2     0x42   /* spawn closest: the second class of that name */
#define KIND_BROKEN_DOOR        0x43   /* Broken Door */
#define KIND_INVISIBLE_DOOR     0x44   /* Invisible Door */
#define KIND_AUTOMAP_MARKER     0x45   /* Automap Marker */
#define KIND_PARTICLE_CONTAINER 0x46   /* Particle container */
#define KIND_EGG_SPAWNER        0x47   /* Egg Spawner */
#define KIND_EGG_SACK           0x48   /* Egg Sack */
#define KIND_HIVE               0x49   /* Hive */
#define KIND_BFG                0x4a   /* BFG: the boss weapon */
#define KIND_BOGUSACTOR_4B      0x4b   /* bogusactor, the record at 0x2b5eb0 again: the list a homing projectile searches */
#define KIND_ARMOR_CHARGER      0x4c   /* Armor Charger */
#define KIND_SPECIAL_FX         0x4d   /* SpecialFx */
#define KIND_LIGHTNING          0x4e   /* Lightning */
#define KIND_HOLO_TARGET        0x4f   /* HoloTarget */
#define KIND_SHOOTING_RANGE     0x50   /* Shooting Range: the last kind */

#define KIND_ALL 0x51   /* send_to_kind: not a class but its "every kind" value, one above the last (verified) */
#define KIND_TRIGGER_LIST 0x0a   /* the Area class's number: at it send_to_kind sends to the triggers first (verified) */

#endif
