/* creature.h: the creature (an actor with an AI) and its attack, clip and
 * AI tables. Offsets are from the disassembly (verified) unless marked. */
#ifndef CREATURE_H
#define CREATURE_H
#include "attach.h"   /* path_point_position */
#include "rlh.h"
#include "gameplay.h"
#include "actor.h"
#include "grid.h"
#include "explosion.h"   /* explosion_spawn */
#include "effect_start.h"
#include "actor_create.h"   /* actor_create */

/* The creature record. It starts as an Actor (same offsets: use
 * `(Actor *)creature` to call actor functions); only the fields some
 * decompiled function uses are named. */
typedef struct Creature {
    int unknown_00;              /* +0x00 open (Actor.unknown_00) */
    int turn_mode;               /* +0x04 Actor.turn_mode */
    unsigned int flags;          /* +0x08 actor flags (verified) */
    unsigned int flags2;         /* +0x0c actor flags2; CREATURE2_SHAKE_QUEUED (verified) */
    unsigned int tint;           /* +0x10 the Actor's tint, a packed colour (verified: same offset) */
    float model_scale;           /* +0x14 the Actor's model_scale (verified: creature_choose_attack scales a reach by it when above 1e-6) */
    float tone_a;                /* +0x18 the Actor's tone_a: with tone_b summed and clamped to 0..1 as the blood-spray
                                  * tint of creature_on_hit (verified use; role open) */
    float tone_b;                /* +0x1c see tone_a (verified use; role open) */
    int kind;                    /* +0x20 the Actor's kind, 7 for a creature (verified: same offset) */
    int type;                    /* +0x24 creature type; keys every table below (verified) */
    int serial;                  /* +0x28 Actor.serial */
    int decl_index;              /* +0x2c Actor.decl_index */
    char prev_of_kind[0x04];     /* +0x30 Actor.prev_of_kind */
    struct Actor *next_of_kind;  /* +0x34 the next creature of the kind list */
    char unknown_38[0x08];       /* +0x38 open */
    struct Actor *prev_child;    /* +0x40 Actor.prev_child */
    struct Actor *next_child;    /* +0x44 Actor.next_child */
    struct Actor *grid_next;     /* +0x48 Actor.grid_next */
    int grid_cell;               /* +0x4c Actor.grid_cell */
    float speed;                 /* +0x50 Actor.speed */
    int fx_mode;                 /* +0x54 Actor.fx_mode */
    char unknown_58[0x08];       /* +0x58 open */
    RwV3d right;                 /* +0x60 the Actor's right row, the start of its matrix; negated it points left
                                  * (verified: creature_patrol_attack, creature_gun_shoot) */
    char unknown_6c[0x04];       /* +0x6c the right row's unused fourth word */
    RwV3d up;                    /* +0x70 Actor.up */
    char unknown_7c[0x04];       /* +0x7c unused fourth word */
    RwV3d forward;               /* +0x80 Actor.forward */
    char unknown_8c[0x04];       /* +0x8c unused fourth word */
    RwV3d pos;                   /* +0x90 (verified) */
    char unknown_9c[0x04];       /* +0x9c the position's unused fourth word */
    Actor *owner;                /* +0xa0 Actor.owner */
    void *attach;                /* +0xa4 (verified: creature_side_hit_clip) */
    int children_head;           /* +0xa8 Actor.child_count */
    struct Actor *first_child;   /* +0xac Actor.first_child */
    char unknown_b0[0x08];       /* +0xb0 open */
    void (*pre_update)(struct Actor *);   /* +0xb8 Actor.pre_update */
    void (*update)(struct Actor *);   /* +0xbc Actor.update */
    int (*message)(struct Actor *, struct Actor *, int, int, void *);   /* +0xc0 Actor.message */
    void *on_contact;            /* +0xc4 Actor.on_contact */
    void (*free_hook)(struct Actor *);   /* +0xc8 Actor.free_hook */
    void (*destroy)(struct Actor *);   /* +0xcc Actor.destroy */
    AnimState *anim;             /* +0xd0 (verified) */
    ModelGroupId model;          /* +0xd4 Actor.model */
    char unknown_d8[0x08];       /* +0xd8 open */
    RwV3d last_pos;              /* +0xe0 Actor.last_pos */
    char unknown_ec[0x04];       /* +0xec open */
    RwV3d velocity;              /* +0xf0 Actor.velocity */
    char unknown_fc[0x04];       /* +0xfc open */
    unsigned int collide_mask;   /* +0x100 Actor.collide_mask */
    unsigned int class_flags;    /* +0x104 Actor.class_flags */
    char unknown_108[0x08];      /* +0x108 open */
    int body_shape;              /* +0x110 Actor.body_shape */
    char unknown_114[0x0c];      /* +0x114 open */
    float box_centre_x;          /* +0x120 Actor.box_centre_x */
    float box_centre_y;          /* +0x124 Actor.box_centre_y */
    float box_centre_z;          /* +0x128 Actor.box_centre_z */
    char unknown_12c[0x04];      /* +0x12c open */
    float bounding_radius;       /* +0x130 Actor.bounding_radius */
    char unknown_134[0x0c];      /* +0x134 open */
    float box_size_x;            /* +0x140 Actor.box_size_x */
    float height;                /* +0x144 Actor.height */
    float box_size_z;            /* +0x148 Actor.box_size_z */
    char unknown_14c[0x04];      /* +0x14c open */
    RwV3d wall_point;            /* +0x150 Actor.wall_point */
    char unknown_15c[0x04];      /* +0x15c open */
    int *body;                   /* +0x160 the Actor's collision body, 0 none: self-destruct clears its post_cb (word
                                  * 4), death its in_contact_list (word 5) (verified: creature_self_destruct,
                                  * creature_enter_dead_state) */
    struct ActorKindRecord *kind_record;   /* +0x164 the Actor's kind record (verified: same offset) */
    int template_model;          /* +0x168 the model group, given to actor_change_model by creature_init (verified); the data block the type record is applied to starts here */
    int section;                 /* +0x16c the world section it is in, -1 none: with -1 and an armour amount over 1000
                                  * creature_on_hit ignores every hit (verified) */
    unsigned int life_flags;     /* +0x170 bit 0x10000000: creature_timeout_delete runs each update (creature_update; verified use, role inferred) */
    int template_type;           /* +0x174 the type word creature_init switches on (copy of the template's word 12; verified use, role inferred) */
    void *spawner;               /* +0x178 the spawn that made it; 0 none (verified: ch1-rules.md) */
    int spawn_health;            /* +0x17c declaration word 5: the hit points creature_apply_type_record gives it;
                                  * saved (verified) */
    unsigned int max_health;     /* +0x180 declaration word 6: the maximum hit points copied to the armour record's
                                  * first short; knockdown_health is a share of it (verified) */
    int armor_value;             /* +0x184 declaration word 7: the damage its armour takes off each hit, copied to the
                                  * armour record's armor; saved (verified) */
    float view_angle;            /* +0x188 declaration word 8: its view cone in degrees, copied to the armour record's
                                  * +0x20 (verified: actor_find_target) */
    int route_index;             /* +0x18c declaration word 9: the path node it routes to, -1 none; message 0x2b sets
                                  * it (verified) */
    int weapon_decl;             /* +0x190 declaration index of the actor it holds as its weapon; -1 none (creature_first_update_vermin, _armed_decl; verified use) */
    int near_range;              /* +0x194 declaration word 11: how far it sees, copied to the armour record's +0x14;
                                  * saved (verified) */
    int far_range;               /* +0x198 declaration word 12: the sight range scaled by the target's movement answer,
                                  * copied to the armour record's +0x1c; saved (verified) */
    unsigned int spray_colour;   /* +0x19c declaration word 13: 0x00RRGGBB of its blood spray (verified:
                                  * creature_on_hit) */
    int shadow_type;             /* +0x1a0 declaration word 14: 1 or 3 gives it a shadow; 0 for split copies (verified:
                                  * shadow_add_spawned reads it) */
    float mass;                  /* +0x1a4 declaration word 15: the body mass it answers message 0x74 with (verified:
                                  * creature_message) */
    int death_effect;            /* +0x1a8 an effect id creature_self_destruct starts instead of its explosion when nonzero (verified use; role inferred) */
    int burst_effect;            /* +0x1ac an effect id: started by a type-4 death that swaps the model, and by
                                  * creature_death_blast in place of its explosion; 0 none (verified) */
    int swap_model;              /* +0x1b0 the model group a type-4 death swaps to; 0 gibs it instead (verified use; role inferred) */
    int actions;                 /* +0x1b4 the script action list it runs, 0 none: nonzero sends it to
                                  * CREATURE_STATE_ACTIONS (verified: creature_update, creature_set_state) */
    int actions_count;           /* +0x1b8 actions in the script list at +0x1b4 (script_run_actions' count; creature_update, verified) */
    int actions_cursor;          /* +0x1bc the cursor script_run_actions advances (verified) */
    unsigned int actions_mask;   /* +0x1c0 script_run_actions' mask; bit 0 also runs the route goal's actions when the list ends (verified use) */
    int attack_cache;            /* +0x1c4 cleared by creature_start_death_clip (verified); meaning open */
    float fade_in;               /* +0x1c8 0..1 how faded in it is: 1.0 at init and on death; hit type 9 takes damage / 3000
                                  * off it while armor_value is under 60, and actor_tick_timers raises it again and turns
                                  * it into the tint and the animation rate (verified) */
    float stun_buildup;          /* +0x1cc hit type 10's damage / 100, summed: at 1.0 the creature is sent message 0x66
                                  * and it starts again at 0 (verified: creature_on_hit) */
    float move_range;            /* +0x1d0 the radius or distance the current walk, keep-away or watch state uses
                                  * (verified: creature_update; cts command 14) */
    int weapon_type;             /* +0x1d4 the held gun-fire actor's type (+0x24), set by creature_first_update_gun_alt (verified; role open) */
    Actor *watched;              /* +0x1d8 the actor a state command (14) names, 0 if none or it has no health (verified; role open) */
    Actor *weapon;               /* +0x1dc the weapon it holds; creature_delete deletes it (verified) */
    Actor *listener;             /* +0x1e0 the actor its footsteps are passed to, set by MSG_SET_LISTENER (verified:
                                  * creature_message) */
    Actor *held_item;            /* +0x1e4 the weapon/prop a pick-up state (CREATURE_STATE_USE_ITEM, _ALT, WEAPON_USE) acts on (creature_update; verified use, role inferred) */
    float trigger_wait;          /* +0x1e8 the wait of CREATURE_STATE_WAIT_TRIGGER (seconds, or negative updates) and
                                  * clip 0xd0's loop count in CREATURE_STATE_WAIT (verified: creature_update) */
    int hold_trigger;            /* +0x1ec nonzero: CREATURE_STATE_WAIT_TRIGGER also waits on this trigger (creature_update; verified use, role inferred) */
    int hold_flags;              /* +0x1f0 flags of the voice or trigger wait; bit 1: message 0x89 cannot cut it short
                                  * (verified: creature_message) */
    int route_mode;              /* +0x1f4 how CREATURE_STATE_ROUTE follows its route (path_follow_step's argument: 1
                                  * walk, 0 run); message 0x3a sets it; saved (verified) */
    int last_hit_type;           /* +0x1f8 the hit type of the latest creature_on_hit (verified) */
    char unknown_1fc[0x08];      /* +0x1fc declaration words 37 and 38: no function reads or writes them (verified by
                                  * name, cast and view) */
    int voice_handle;            /* +0x204 the voice-over CREATURE_STATE_VOICE waits on (verified use) */
    int enable_flag;             /* +0x208 trigger that must be set or the creature is held in clip 1 (creature_update; verified use) */
    float gun_damage_scale;      /* +0x20c multiplies a gun's attack damage in creature_first_update_gun_alt (verified use; role open) */
    int voice_line_0;            /* +0x210 voice line 0 it can answer with (message 0x2c), 0 none; saved (verified:
                                  * creature_message) */
    int voice_line_1;            /* +0x214 voice line 1 it can answer with (message 0x2c), 0 none; saved (verified:
                                  * creature_message) */
    int voice_line_2;            /* +0x218 voice line 2 it can answer with (message 0x2c), 0 none; saved (verified:
                                  * creature_message) */
    int regen_percent;           /* +0x21c percent of max_health: its regeneration limit and what knockdown_health
                                  * starts at; 0 never knocks it down (verified) */
    int regen_amount;            /* +0x220 added to knockdown_health every 30 updates, up to max_health x regen_percent
                                  * / 100 (verified: creature_update) */
    int down_duration;           /* +0x224 seconds a knock-down lasts at most (into down_timer); 0 no limit (verified:
                                  * creature_on_hit, creature_reaction_update) */
    int down_hit_duration;       /* +0x228 the same, started again by a further hit while down (into state_timer)
                                  * (verified: creature_on_hit) */
    int always_update;           /* +0x22c nonzero: MSG_TICK_VETO never lets its update be skipped (verified:
                                  * creature_message) */
    int formation_index;         /* +0x230 index in its formation; negative when in none (creature_delete; verified) */
    unsigned int gibbed;         /* +0x234 set when a type-4 death gibs it: creature_death_spawn then makes no copies
                                  * and its vermin die at once (verified) */
    unsigned int ai_flags;       /* +0x238 bits 0x11: creature_target_valid accepts any target (verified use; role open) */
    int *state_data;             /* +0x23c one word the current state owns: the JumpRecord of a jump, the DeadFade of a
                                  * fading corpse, or the knock-back push of a hit (verified: creature_jump_start,
                                  * creature_self_destruct, creature_on_hit) */
    int knockdown_health;        /* +0x240 a second hit-point pool: hits drain it and at 0 the creature is knocked
                                  * down; starts at max_health x regen_percent / 100 (verified) */
    float down_timer;            /* +0x244 seconds left of the knock-down, from down_duration (verified:
                                  * creature_reaction_update) */
    float state_timer;           /* +0x248 a countdown in seconds shared by the states: knock-down (from
                                  * down_hit_duration), flee, wait before attack (verified: creature_update,
                                  * creature_reaction_update) */
    struct AiRecord *ai;         /* +0x24c its type's AI record (verified: creature_choose_attack); creature_init clears it,
                                  * creature_delete runs creature_death_spawn when its flags have AI_DEATH_SPAWN */
    float cooldown;              /* +0x250 seconds counted down by 1/30 each update: the pause after a flee or dodge,
                                  * the self-destruct fuse, an ambush's wait (verified: creature_update) */
    Actor *ambush_target;        /* +0x254 creature_ambush_run stores its target here before walking (verified store; role open) */
    int boss_phase;              /* +0x258 boss 0x57's melee / gun phase state (boss57_update sets 15 on a stage change; verified use) */
    float lost_sight_timer;      /* +0x25c seconds a chase has gone without sight of the target, counted in 1/30 steps (verified use in creature_chase_check; role inferred) */
    float pause_timer;           /* +0x260 creature_sight counts it up to 1.0 while an upper clip plays;
                                  * creature_patrol_attack counts it down to its next shot (verified) */
    int charge_effect_handle;    /* +0x264 boss 0x58's charge-up effect handle; 0 none (verified use: boss58_phase_attack) */
    ActorArmor *armor;           /* +0x268 the armour / type record (verified: creature_apply_type_record, creature_serialize) */
    short health;                /* +0x26c (verified) */
    char pad_26e[0x02];          /* +0x26e alignment */
    unsigned int state;          /* +0x270 AI state, one of CREATURE_STATE_* (verified: creature_is_down); unsigned: creature_dodge matches only so (verified) */
    unsigned int prev_state;     /* +0x274 the state to return to (cts_change_actor_state; verified use, role inferred) */
    Actor *attached_child;       /* +0x278 ACTOR_ATTACHED_CHILD: the actor attach_to_joint put on it (verified macro;
                                  * role inferred) */
    Actor *target;               /* +0x27c the actor it attacks / watches; 0 none (verified: creature_attack_target) */
    RwV3d move_target;           /* +0x280 a point it walks to (creature_idle_update copies the route goal's position here; verified) */
    char pad_28c[0x04];          /* +0x28c the vector's unused fourth word */
    void *route_node;            /* +0x290 the path node it runs to; creature_idle_update clears it (verified) */
    RwV3d *route_goal;           /* +0x294 the goal node of its route (a PathNode: position first); 0 none (verified use) */
    void *route_prev;            /* +0x298 the node it left; creature_patrol_attack stores the goal node here before choosing the next one (path.h's ACTOR_ROUTE_PREV; verified use) */
    unsigned int route_flags;    /* +0x29c route flags (path.h's ACTOR_ROUTE_FLAGS); creature_ambush_run clears 0x20000000 and tests 0x40000000 (verified use; roles open) */
} Creature;

/* The values of Creature.state (+0x270) and prev_state (+0x274), and the
 * bits of the state word. The low 26 bits hold the state number and the top
 * six the class bits the code tests; the layout is inferred from the values,
 * the tests are verified. creature_set_state, the message handlers and the
 * AI's own updates set them. */
#define CREATURE_STATE_NONE 0x0                  /* no state: nothing runs, and an idle update takes a prev_state of 0 as idle (verified use) */
#define CREATURE_STATE_ALARM 0x4                 /* the alarm: creature_alert sends the neighbours message 0x14 (verified use; nothing in src sets it) */
#define CREATURE_STATE_FORMATION 0xa             /* a formation follower walks with its squad (creature_formation_step; verified use) */
#define CREATURE_STATE_HEAL 0xc                  /* waits at its route end until its hit points are full, then idles (creature_update; verified) */
#define CREATURE_STATE_IDLE 0xd                  /* idle: takes a target, follows its route or plays a fidget (creature_idle_update; verified) */
#define CREATURE_STATE_GUARD_INACTIVE 0xe        /* at its post: cts command 0x12 ends clip 176, the transition to inactive, here (verified use; role inferred) */
#define CREATURE_STATE_GUARD_READY 0xf           /* at its attack position, after clip 0xa9 (creature_update's case 0x1c; verified use) */
#define CREATURE_STATE_ACTIONS 0x11              /* runs the script action list in actions (creature_update; verified) */
#define CREATURE_STATE_ATTACK 0x13               /* the attack state: picks attacks, sights and chases its target (creature_update; verified) */
#define CREATURE_STATE_TURN 0x14                 /* turns in place by the armour's turn, positive, with clip 0x12 (message 0x73 bit 0x10; verified) */
#define CREATURE_STATE_TURN_BACK 0x15            /* the same turn negated, with clip 0x11 (message 0x73 bit 0x20; verified) */
#define CREATURE_STATE_TURN_TO_POINT 0x16        /* turns toward move_target, then idles (creature_update; verified) */
#define CREATURE_STATE_TURN_TO_TARGET 0x17       /* turns toward its target, then clip 1 and idle (message 0x3b; verified) */
#define CREATURE_STATE_WAIT_ATTACK 0x18          /* plays clip 1, waits out state_timer, then attacks (creature_update; verified) */
#define CREATURE_STATE_VOICE 0x19                /* waits for its voice-over to end, then returns to prev_state (creature_update; verified) */
#define CREATURE_STATE_WAIT 0x1a                 /* waits for its clip, counting clip 0xd0's loops, then returns to prev_state (creature_update; verified) */
#define CREATURE_STATE_WAIT_TRIGGER 0x1b         /* waits for hold_trigger or the trigger_wait timer, then returns to prev_state (creature_update; verified) */
#define CREATURE_STATE_GUARD_ENTER 0x1c          /* waits out clip 0xae, then plays 0xa9 and reaches GUARD_READY (cts command 2; verified) */
#define CREATURE_STATE_USE_ITEM 0x1d             /* plays clip 0x7b and sends message 1 to its held item (message 0x36; verified) */
#define CREATURE_STATE_USE_ITEM_ALT 0x1e         /* the same with 1 as the message's data (message 0x36; verified) */
#define CREATURE_STATE_MOVE_DIRECT 0x1f          /* moves straight to move_target within move_range, then idles (message 0x1c; verified) */
#define CREATURE_STATE_AMBUSH 0x21               /* ambush: springs as soon as the player is seen or near (creature_ambush_wait; verified) */
#define CREATURE_STATE_AMBUSH_COVER 0x22         /* ambush cover post: waits out cooldown, then rises to COVER_SHOOT (creature_ambush_wait; verified) */
#define CREATURE_STATE_AMBUSH_BEHIND 0x23        /* ambush: springs only when the player faces away (creature_ambush_wait; verified) */
#define CREATURE_STATE_LOOK_AROUND 0x29          /* creature_look_around: idle head turns; cts command 0x2e asks for it (verified use) */
#define CREATURE_STATE_LIE_DOWN 0x2a             /* lies down, with clip 19 or cts command 26's clip 0x13; no update (verified use) */

/* The walking states: the walk bit with a number. creature_alert_level
 * answers alert 1 while the bit is set (verified use). */
#define CREATURE_STATE_WALK 0x40000000           /* walks: message 0x73's direction bit 8 sets it; it is also the walk class bit */
#define CREATURE_STATE_ROUTE 0x40000001          /* follows its patrol route, walking when route_mode asks (creature_update; verified) */
#define CREATURE_STATE_SEARCH 0x40000002         /* creature_search: follows the route to an alarm's point (message 0x14; verified) */
#define CREATURE_STATE_WALK_CLIP 0x40000003      /* walks with clip 0x29 (actor_step_walk_clip; message 0x73's bit 4; verified) */
#define CREATURE_STATE_ROUTE_WALK 0x40000004     /* follows its route walking (message 0x1b; verified) */
#define CREATURE_STATE_WALK_TO_POINT 0x40000005  /* walks to move_target until within move_range (message 0x3e; verified) */
#define CREATURE_STATE_WALK_PATH 0x40000006      /* walks its path to move_target (messages 0x3d and 0x1c; verified) */

/* The action states: the combat bit with a number. A light hit starts no
 * light-hit clip in them (verified: creature_on_hit). */
#define CREATURE_STATE_MELEE 0x8000001           /* the melee attack: creature_melee_hit swings (verified) */
#define CREATURE_STATE_ALERT_CLIP 0x8000002      /* plays an alert clip, then attacks or idles (creature_play_alert_clip; verified) */
#define CREATURE_STATE_KNOCKED 0x8000008         /* knocked down: creature_reaction_update(c, 0, 1) (verified) */
#define CREATURE_STATE_LIGHT_HIT 0x8000010       /* the light hit's clip, then prev_state (creature_reaction_update; verified) */
#define CREATURE_STATE_STAGGER 0x8000026         /* staggered by a hit: creature_reaction_update(c, 1, 0) (verified) */
#define CREATURE_STATE_SIDE_HIT 0x8000027        /* felled by the side-hit clip: creature_reaction_update(c, 1, 1) (verified) */

/* Orders and reactions: the top bit of the word. creature_alert_level calls
 * these alert 2 (verified use). */
#define CREATURE_STATE_CALL_FOR_HELP 0x80000004  /* heads for help: the help point, or the helper, as its target (creature_call_for_help; verified) */
#define CREATURE_STATE_KEEP_AWAY_ATTACK 0x80000005 /* keeps 10 units away, then attacks (creature_melee_hit's type 0x37 path; verified) */
#define CREATURE_STATE_RUN_CLIP 0x80000006       /* runs with clip 0x2a (message 0x73's bit 2; verified) */
#define CREATURE_STATE_ROUTE_RUN 0x80000007      /* follows its route running (message 0x1a; verified) */
#define CREATURE_STATE_KEEP_AWAY 0x80000008      /* runs away from a point until far enough (messages 0x4d and 0x3e; verified) */
#define CREATURE_STATE_GO_TO_GOAL 0x80000009     /* runs the graph route to its route goal point, then idles (creature_idle_update; verified) */
#define CREATURE_STATE_RUN_PATH 0x8000000a       /* runs its path to move_target (messages 0x3d and 0x1c; verified) */

/* Dying, the bosses and the scripted states. */
#define CREATURE_STATE_DEAD_FADE 0x04000007      /* creature_dead_fade_step: the corpse sinks or fades away (verified) */
#define CREATURE_STATE_DEAD 0x04000028           /* dead, with no update: the death blast and the death clip end here (verified) */
#define CREATURE_STATE_FLEE 0x18000003           /* flees from its target with clip 0xe5, then attacks or alerts (creature_update; verified) */
#define CREATURE_STATE_GET_UP 0x1800000b         /* plays its get-up clip, then returns to prev_state (creature_reaction_update; verified) */
#define CREATURE_STATE_WEAPON_USE 0x18000020     /* plays clip 0x62 and attaches or fires its held weapon (messages 7 and 0x4f; verified) */
#define CREATURE_STATE_BOSS58_RETREAT 0x180001f4 /* boss 0x58's retreat (boss58_enter_retreat; verified) */
#define CREATURE_STATE_BOSS58_ATTACK 0x180001f5  /* boss 0x58's attack phase (boss58_phase_attack; verified) */
#define CREATURE_STATE_DEATH_CLIP 0x1c000009     /* the death clip: its end starts the death effect or the self-destruct (creature_enter_dead_state; verified) */
#define CREATURE_STATE_COVER_SHOOT 0x30000024    /* creature_cover_shoot: pops out of cover and fires, back to AMBUSH_COVER or ATTACK (verified) */
#define CREATURE_STATE_LEAP 0x3800000c           /* creature_leap_attack's jump at a point (verified) */
#define CREATURE_STATE_SELF_DESTRUCT 0x38000025  /* waits out its timer or a hit point, then creature_death_blast and the actor's delete (verified) */
#define CREATURE_STATE_PATROL_ATTACK 0x50000007  /* creature_patrol_attack: attacks along its patrol (message 0x6a; verified) */
#define CREATURE_STATE_AMBUSH_RUN 0x9000000b     /* creature_ambush_run: runs to its ambush point (creature_go_to_ambush; verified) */
#define CREATURE_STATE_DODGE 0x98000000          /* dodges: waits out its clip, then attacks or idles (creature_dodge; verified) */
#define CREATURE_STATE_JUMP 0xb8000001           /* creature_jump_update: a jump in flight (creature_jump_start; verified) */
#define CREATURE_STATE_JUMP_BACK 0xb8000002      /* the jump-back clip 0x8f, then WAIT_ATTACK (creature_melee_hit; verified) */
#define CREATURE_STATE_FALL 0xb8000003           /* a scripted knock-down: its clip ends it, or the death clip does (cts commands 0x15-0x19; verified) */

/* The class bits of the state word, as the tests read them. */
#define CREATURE_STATE_DYING 0x04000000          /* dead or dying: creature_update enters the death only while it is clear, creature_message drops ordinary messages and no vermin spawns (verified uses) */
#define CREATURE_STATE_COMBAT 0x08000000         /* melee or a hit reaction: a light hit starts no light-hit clip (verified: creature_on_hit) */
#define CREATURE_STATE_UNINTERRUPTIBLE 0x10000000 /* hits do not interrupt it: no knock-down, light hit, flee, dodge or turn on the hitter (verified uses) */
#define CREATURE_STATE_OWN_UPDATE 0x20000000     /* the state's update owns the creature: a lethal hit leaves the death to it, and creature_update and the bosses return early (verified uses) */
#define CREATURE_STATE_DEAD_MASK 0x24000000      /* DYING | OWN_UPDATE: a state the death and the boss checks leave alone (verified) */

#define CREATURE2_NOT_COUNTED 0x10000000   /* flags2: not in the live-creature count (inferred) */
#define CREATURE2_SHAKE_QUEUED 0x1000000   /* a queued camera shake waits (verified) */

/* A table row, 16 bytes, in the tables of creature type and model group
 * (group 0 matches any). Rows end with type 0. */
typedef struct AttackRow {
    int type;                    /* +0x00 creature type; 0 ends the table */
    int group;                   /* +0x04 model group; 0 any */
    struct AttackRecord *records;/* +0x08 */
    unsigned int count;          /* +0x0c records in the row */
} AttackRow;

/* An attack (or clip) record, 28 bytes; the first word is its clip. The
 * rest is open here. */
typedef struct AttackRecord {
    int clip;                    /* +0x00 (verified) */
    int frames;                  /* +0x04 the two frames that strike, low byte and next byte; negative: a ranged attack
                                  * (verified: creature_melee_hit) */
    float stat_08;               /* +0x08 a creature stat the tweaker sets as a float (inferred: tweaker_set_creature_stat) */
    char unknown_0c[0x08];       /* +0x0c two words no function reads (checked by name, index and cast) (verified: no
                                  * use found) */
    int hit_type;                /* +0x14 the hit type sent with the damage in message 10; 6 is a lunge that does not
                                  * miss-check and picks clip 0x401 (verified: creature_melee_hit, creature_update) */
    int damage;                  /* +0x18 the attack's damage, scaled when it makes a gun-fire actor
                                  * (verified use: the creature_first_update_gun files) */
} AttackRecord;

/* The AI table's 16-byte rows (0x2b3a40): type, group, then open. */
typedef struct AiRecord {
    int type;                    /* +0x00; 0 ends the table */
    int group;                   /* +0x04 */
    struct AiInfo *info;         /* +0x08 the type's behaviour record (verified: creature_choose_attack) */
    int mode;                    /* +0x0c the AI mode: 3 is a boss with its own behaviour; -1, negative and above 0 are
                                  * also tested (verified: creature_update, creature_sight) */
} AiRecord;
/* The record at AiRecord.info (its end is open). */
typedef struct AiInfo {
    int help_health;             /* +0x00 below this many hit points a reaction calls for help (verified:
                                  * creature_reaction_update) */
    int help_sign;               /* +0x04 message 0x55 makes it positive or negative; nothing reads it (verified store;
                                  * the port's ChangeCallForHelpState) */
    char unknown_08[0x04];       /* +0x08 open */
    unsigned int flags;          /* +0x0c bit 0 melee-ish fallback attack table, bit 1 ranged, bit 2 approach attack, bit 3 uses the 0x2b4578 table; bit 31 widens the range (verified use in creature_choose_attack; roles inferred) */
    char unknown_10[0x04];       /* +0x10 nothing uses it by name; open */
    int target_flags;            /* +0x14 the flag argument the type's searches pass to actor_find_target: 1 prefer another
                                  * target, 2 also behind, 8 short range (verified: creature_sight, creature_look_around,
                                  * creature_find_attack_target) */
} AiInfo;
#define AI_DEATH_SPAWN 0x1000000   /* AiInfo.flags: creature_delete runs creature_death_spawn (verified) */

/* Type-keyed 8-byte tables (type, value); a type of 0 ends it and its
 * value is the default. */
typedef struct TypeEntry {
    int type;
    int value;
} TypeEntry;

/* A damage-factor row (0x2b55f8): declaration word 0 and a factor; the
 * terminator (0) holds 1.0. */
typedef struct DamageFactor {
    int key;
    float factor;
} DamageFactor;

/* Shake slot, 20 bytes x 4 at 0x412310 (verified: creature_shake_slot_add). */
typedef struct ShakeSlot {
    Creature *creature;          /* 0 when free */
    float a, b, c, d;            /* camera_shake's four arguments, in order */
} ShakeSlot;

extern AiRecord creature_ai_table[] AT(0x2b3a40);
extern DamageFactor creature_damage_factors[] AT(0x2b55f8);
extern ShakeSlot creature_shake_slots[4] AT(0x412310);
extern AttackRow creature_death_clips[] AT(0x2b4f70);      /* death clips */
extern AttackRow creature_light_hit_clips[] AT(0x2b5230);  /* light-hit reactions */
extern AttackRow creature_hit_clips[] AT(0x2b5330);        /* hit reactions (creature_start_hit_clip; verified use) */
extern AttackRow creature_side_hit_clips[] AT(0x2b54a0);   /* hit reactions by side */
extern AttackRow creature_get_up_clips[] AT(0x2b5510);
/* The eight-slot burning-effect table, 52 bytes a slot (creature_burn_find; verified). */
typedef struct BurnEntry {
    Creature *creature;          /* +0x00 the burning creature (verified) */
    int count;                   /* +0x04 how many effects the entry runs (creature_ignite; verified store, use inferred) */
    int handles[10];             /* +0x08 the running effect handles, one per effect (verified stores) */
    int in_use;                  /* +0x30 cleared while free (verified) */
} BurnEntry;
extern BurnEntry creature_burn_table[8] AT(0x2b5690);
extern int creature_burn_joints[] AT(0x3f6070);   /* joint ids of the fire effects creature_ignite starts, one per effect (inferred) */
extern TypeEntry creature_type_records[] AT(0x2b36e0);   /* (type, record pointer) pairs; a type of 0 ends it (creature_type_record; verified) */
extern char creature_default_type_record[] AT(0x411ed0);   /* the record for an unlisted type (verified) */
extern AttackRow creature_gun_alt_attacks[] AT(0x2b4960);   /* attack records of the alternate gun creatures (verified: creature_first_update_gun_alt) */
extern AttackRow creature_idle_fidget_clips[] AT(0x2b4e18);   /* idle fidgets (creature_idle_update) */

/* The squad formations, 32 rows of 16 bytes at 0x2b5830 (formation_set_data,
 * formation_offsets, formation_limit_speed; verified). */
typedef struct FormationRow {
    int squad;                   /* +0x00 the squad index a script gave it (formation_set_data; verified) */
    float spacing;               /* +0x04 spacing scale / speed factor (verified; role inferred) */
    float speed;                 /* +0x08 the formation's speed factor, 1.0 when none (formation_speed; verified) */
    struct FormationNode *members;   /* +0x0c the head of its member list, ordered by rank; 0 none (creature_join_formation, formation_leave; verified) */
} FormationRow;
extern FormationRow formation_rows[32] AT(0x2b5830);

/* A formation member node, 16 bytes, 64 of them at 0x2b5a30 (formation_free_slot,
 * creature_join_formation, formation_leave; verified). A free node has creature 0. */
typedef struct FormationNode {
    struct Creature *creature;   /* +0x00 the member; 0 free */
    struct FormationNode *next;  /* +0x04 the next member in its list */
    struct FormationNode *prev;  /* +0x08 the previous member (not kept for the head of a list that was just inserted before; as the original) */
    int rank;                    /* +0x0c its place in the list: 0 for the leader, one more than its predecessor */
} FormationNode;
extern FormationNode formation_nodes[64] AT(0x2b5a30);

/* A squad's layout, 0x90 bytes, one for each squad index the table at gp-30920 (0x40f6a8; squad_load and
 * formation_slot_position read it; the global is those files' own) points at (formation_slot_position; verified). */
typedef struct SquadSlot { float x, y; } SquadSlot;   /* a member's place in the formation (verified) */
typedef struct SquadRecord {
    SquadSlot slot[16];          /* +0x00 the places by rank: rank 0 is the leader's (verified: squad_load reads 16) */
    char name[0x08];             /* +0x80 the first 8 characters of the squad's entry in squad.txt (inferred:
                                  * squad_load) */
    int unknown_88;              /* +0x88 never written or read; squad_load copies 8 name characters to +0x80
                                  * (slot[16]), so it is likely the rest of that name (inferred) */
    unsigned int slots_used;     /* +0x8c bit n set: rank n has a place (verified) */
} SquadRecord;

extern int creature_spawned_count AT(0x40f53c);   /* live spawned creatures (inferred; readers not traced) */

/* The command record cts_change_actor_state takes (a script's change-state step). */
/* The command is an enum (verified: scout_pod_create's store order depends on it; the name is ours). */
typedef enum StateCommandKind {
    STATE_COMMAND_15 = 15,               /* sent before 17 by message 0x87; cts_change_actor_state does nothing for it (verified) */
    STATE_COMMAND_LEAVE_GUARD = 17,      /* out of the inactive or ready guard (verified: cts_change_actor_state) */
    STATE_COMMAND_GUARD_INACTIVE = 18    /* into the inactive guard: what scout_pod_create tells its pod (verified) */
} StateCommandKind;

typedef struct StateCommand {
    char unknown_00[0x0c];       /* +0x00 the script action's words before the command; no function reads them
                                  * (verified: no use found) */
    StateCommandKind command;    /* +0x0c which change (2..46; verified) */
    char weapon_type[0x04];      /* +0x10 a word, the weapon type as in NpcCommand and the player's command; no
                                  * creature function reads it, message 0x87 writes 0 (verified) */
    int decl_index;              /* +0x14 command 14: the declaration index of the actor to watch, -1 none (verified) */
    float value;                 /* +0x18 command 14: copied to Creature.move_range; must be above 0 (verified) */
    unsigned int amount;         /* +0x1c command 10: stored as a float in Creature.trigger_wait (verified) */
} StateCommand;

/* The actor type names, 8 bytes each: name, id (0x3c3f48; verified: cts_change_actor_state indexes it by type). */
typedef struct ActorTypeName { const char *name; int id; } ActorTypeName;
extern ActorTypeName actor_type_names[] AT(0x3c3f48);

typedef struct CreatureTrack {
    int levels;                  /* +0x00 LipSync.levels: the line's jaw levels, 0 when there is no line to sync
                                  * (verified: voice_lip_data) */
    unsigned int step;           /* +0x04 LipSync.step */
    unsigned int length;         /* +0x08 LipSync.length */
    int handle;                  /* +0x0c LipSync.handle, the voice line's sound */
    Creature *creature;          /* +0x10 (verified) */
    int talk_flag;               /* +0x14 the voice message's fourth word (id[5]), where TalkLine has active; nothing
                                  * reads it for a creature (inferred) */
    float scale;                 /* +0x18 the line's jaw scale (LipSync; verified) */
} CreatureTrack;

extern CreatureTrack creature_track AT(0x2b36c0);

extern int creature_live_count AT(0x41118c);   /* creature_delete decrements it while above 0 (verified; role open) */
extern float creature_vermin_value[3] AT_ABS(0x2b4778);   /* the three words at 0x2b4778; a type 0x1f creature_init stores its type record's word +0x14 in the last one, 0x2b4780 (verified; the other two and the role open) */

#define CLIP_DIE 108   /* default death clip (verified: ch1-rules.md) */

AttackRecord *creature_pick_attack(int type, AttackRow *table, int group);
AttackRecord *creature_attack_by_index(int type, AttackRow *table, int group, unsigned int index);
int creature_table_clip_or_default(Creature *creature, AttackRow *table, int default_clip);
int creature_start_death_clip(Creature *creature);
void creature_enter_dead_state(Creature *creature);     /* 0x116820 */
void creature_delete(Creature *creature);               /* 0x11ec38: deletes the creature (its weapon too) */
void creature_set_clip(Creature *creature, int clip, int mode);   /* 0x1167d0 */
/* A creature's jump in flight: 32 records of 0x30 bytes at 0x4118d0, taken
 * in turn (creature_jump_next); Creature.state_data points at its record while
 * it jumps. Used by creature_jump_start, creature_leap_attack,
 * creature_jump_update and creature_jump_land. */
typedef struct JumpRecord {
    Creature *creature;          /* +0x00 the jumping creature; 0 free (verified) */
    int clip;                    /* +0x04 anim_clip_lookup's answer for clip 187 (jump start) or the pod attack's clip; 0 none (verified) */
    float start_y;               /* +0x08 its height at take-off (verified) */
    float floor_y;               /* +0x0c the floor below it (collision_floor_height_below), refreshed while it is above it (verified) */
    float roll;                  /* +0x10 a roll in degrees: 180 when it started upside down, else 0; creature_jump_update turns it back (verified use; role inferred) */
    float gravity;               /* +0x14 19.6132 = 2 x 9.8066 (verified) */
    char pad_18[0x08];           /* +0x18 pads velocity to 16 bytes (inferred) */
    RwV3d velocity;              /* +0x20 per-update move; gravity pulls its y (verified) */
    char pad_2c[0x04];           /* +0x2c the vector's unused fourth word */
} JumpRecord;
extern JumpRecord creature_jumps[32] AT(0x4118d0);
extern int creature_jump_next AT(0x40f660);   /* the next record to take, round the 32 (verified) */
void creature_jump_land(Creature *creature);            /* 0x116a10 */
void creature_jump_start(Creature *creature, RwV3d *velocity);    /* 0x116c70 (args inferred) */
void creature_release_vermin(Creature *creature);       /* 0x11e178 */
int formation_index_of(Creature *creature);              /* 0x125f58: the formation it leads, -1 none */
int formation_free_slot(Creature *creature);            /* 0x125f98: the node already holding it, else the first free one; -1 none */
void formation_leave(Creature *creature);               /* 0x126760 */
float formation_speed(Creature *creature);              /* 0x1269c0: the animation rate its formation asks of it */
void formation_offsets(int n, int *squad, float *spacing);   /* 0x126840: formation n's squad index and spacing scale; nothing for n of 32 or more */
void formation_limit_speed(Creature *creature, float speed);   /* 0x126878: lowers its formation's speed factor to speed (the first follower resets it to 1.0 or speed) */
int formation_slot_position(Creature *creature, RwV3d *out);   /* 0x1264c0: the world position of a follower's slot in its formation */
void creature_death_spawn(Creature *creature);          /* 0x11e560 */
int creature_burn_find(Creature *creature, void **entry);   /* 0x11c950: 1 and the entry, or 0 */
void creature_extinguish(void *entry);                  /* 0x11c9a0 */
char *creature_type_record(int type);                   /* 0x11e1f8 */
void creature_apply_type_record(Creature *creature, char *record, void *data);   /* 0x11e180 (args inferred) */
void creature_first_update_gun(Actor *actor);           /* 0x11d608 */
void creature_first_update_gun_alt(Actor *actor);       /* 0x11d778 */
void creature_first_update_armed_decl(Actor *actor);    /* 0x11dde8 */
void creature_first_update_vermin(Actor *actor);        /* 0x11dbb0 */
void creature_first_update_weapon(Actor *actor);        /* 0x11e048 */
void creature_first_update_held(Actor *actor);          /* 0x11dfc0 */
void creature_first_update_gun_checked(Actor *actor);   /* 0x11da20 */
void creature_gun_shoot(Actor *actor);                  /* 0x11d8e8 */
void body_disable_collision(Actor *actor);              /* 0x1a9410 */
void actor_disable_gravity(Actor *actor);               /* 0x18d0e8 */
int actor_hit_side(Actor *actor, RwV3d *from, int two_way);

/* A segment search (segment_query_init ... actor_segment_iterate): at least
 * 0x70 bytes (inferred from the offsets those use). */
typedef struct SegmentQuery {
    Actor *current;              /* +0x00 the actor under test (verified: 0x1975c8) */
    char pad_04[0x0c];           /* +0x04 pads from to 16 bytes (inferred) */
    RwV3d from;                  /* +0x10 (verified: segment_query_init) */
    char pad_1c[0x04];           /* +0x1c the vector's unused fourth word */
    RwV3d to;                    /* +0x20 (verified) */
    char pad_2c[0x04];           /* +0x2c the vector's unused fourth word */
    char kind_type_tests[0x10];  /* +0x30 four words, 0 = no test: kind it must be, kind it must not be, type it must be, type it must not be (verified: actor_segment_test; segment_query_set_field_34 writes +0x34) */
    unsigned int categories;     /* +0x40 actor categories (+0x104) it must share (verified) */
    unsigned int excluded;       /* +0x44 categories it must not share (verified; segment_query_set_field_44) */
    float fraction;              /* +0x48 where along the segment the hit is, 0..1 (inferred) */
    char pad_4c[0x04];           /* +0x4c pads hit to 16 bytes (inferred) */
    RwV3d hit;                   /* +0x50 the hit point (verified) */
    char pad_5c[0x04];           /* +0x5c the vector's unused fourth word */
    int skip_type_102;           /* +0x60 nonzero: actors of type 0x66 with a box shape are skipped (verified:
                                  * actor_segment_test); line_of_sight passes flags2 0x800 */
    Actor *ignore;               /* +0x64 (verified: segment_query_set_ignore) */
    unsigned int mode;           /* +0x68 bit 1: skip an actor whose body +0x154 is negative; bit 3: the first hit ends the walk (inferred) */
    int done;                    /* +0x6c (verified) */
    GridQuery grid_state;        /* +0x70 the actor-grid box walk's state (verified: passed to
                                  * actor_grid_query_box and actor_grid_next) */
    char pad_7c[0x04];           /* +0x7c rounds the record to 16 bytes (inferred) */
} SegmentQuery;
SegmentQuery *segment_query_init(SegmentQuery *query, RwV3d *from, RwV3d *to);
void segment_query_set_categories(SegmentQuery *query, int categories);
void segment_query_set_ignore(SegmentQuery *query, void *actor);
void *actor_segment_iterate(SegmentQuery *query);
void segment_query_reset(SegmentQuery *query);   /* 0x1974a8: clears the filters, mode and result */
void segment_query_set_field_34(SegmentQuery *query, int value);   /* 0x1974e8 */
void segment_query_set_field_60(SegmentQuery *query, int value);   /* 0x1974f8 */
float segment_closest_param_xz(RwV3d *a, RwV3d *b, RwV3d *p);   /* 0x197500: where p projects onto a -> b in x and z, 0 when a and b coincide */
int actor_segment_clear(Actor *ignore, RwV3d *from, RwV3d *to, int skip_props, int include_controlled, int skip_characters);   /* 0x1948e8: 1 when an actor blocks the segment (see its file) */
int actor_segment_test(SegmentQuery *query);   /* 0x1975c8: whether the current actor meets the segment */

void creature_choose_attack(Creature *creature, Actor *target);  /* 0x116368 (args inferred; returns nothing, verified by its match) */
int creature_attack_target(Creature *creature, Actor *target);   /* 0x117558 */
int creature_find_attack_target(Creature *creature);             /* 0x1176a0 */
int creature_dodge_space(Creature *creature, RwV3d *base, float distance);   /* 0x1172c8 */
int creature_dodge(Creature *creature, Actor *attacker);         /* 0x117430 */
void creature_idle_update(Creature *creature);                   /* 0x117768 */
int formation_is_leader(Creature *creature);                     /* 0x126450 */
int actor_follow_route_to_point(Actor *actor, RwV3d *point);     /* 0x193e48 (args inferred) */
int creature_pick_idle_fidget(Creature *creature, AttackRow *table);   /* 0x116128 */
void cts_change_actor_state(Creature *creature, StateCommand *command);   /* 0x121298 */
/* The record creature_dead_fade_step advances: Creature.state_data (verified use). */
typedef struct DeadFade {
    float progress;              /* +0x00 0 to 1 (verified) */
    float base_y;                /* +0x04 the Y it sinks from (verified use; set elsewhere) */
    float rate;                  /* +0x08 added to progress each step (verified) */
    int active;                  /* +0x0c cleared at the end (verified) */
    float depth;                 /* +0x10 how far down progress 1.0 sinks it (verified) */
    struct Actor *actor;         /* +0x14 the blood puddle (KIND_FOOTPRINT_PUDDLE) creature_self_destruct makes under
                                  * the corpse (verified: creature_self_destruct) */
    int sound;                   /* +0x18 sound handle stopped at the end; 0 none (verified) */
} DeadFade;
void creature_dead_fade_step(Creature *creature);   /* 0x11d040 */

/* The creation data for a gun-fire actor (kind 12, 256 bytes zeroed first;
 * creature_first_update_gun_alt). Unlisted words stay 0. */
typedef struct GunFireData {
    int model;                   /* +0x00 the weapon's model, 0: none drawn (verified: Weapon.model) */
    int section;                 /* +0x04 the world section, -1 none (inferred: data word 1 is ACTOR_WORLD_SECTION) */
    char unknown_08[0x04];       /* +0x08 data word 2, left 0 (verified: no use found) */
    int kind;                    /* +0x0c the weapon type, 306 (verified: Weapon.kind) */
    char unknown_10[0x0c];       /* +0x10 data words 4 to 6, left 0 (verified: no use found) */
    int mode_flags;              /* +0x1c Weapon.mode_flags, 32 (verified) */
    int tint;                    /* +0x20 Weapon.tint: the shot and muzzle colour (verified) */
    int ammo;                    /* +0x24 Weapon.ammo, rounds loaded (verified) */
    int cost;                    /* +0x28 Weapon.cost, rounds one shot spends; left 0, so it never runs dry (verified:
                                  * memset; inferred role) */
    int damage;                  /* +0x2c attack damage x the creature's scale x the type's damage factor (verified) */
    int hit_kind;                /* +0x30 Weapon.hit_kind: 0 keeps the projectile's own (verified:
                                  * weapon_spawn_projectile) */
    float lock_range;            /* +0x34 Weapon.lock_range, 100.0 (verified) */
    float inner_radius;          /* +0x38 Weapon.inner_radius: the shot's inner blast radius (verified:
                                  * weapon_spawn_projectile to AmmoRecord.blast_inner, ammo_detonate) */
    float falloff;               /* +0x3c Weapon.falloff: damage lost per unit past the inner radius (verified: to
                                  * AmmoRecord.falloff, ammo_detonate) */
    float fire_rate;             /* +0x40 Weapon.fire_rate, shots a second (verified) */
    int capacity;                /* +0x44 Weapon.capacity (verified) */
    int burst_limit;             /* +0x48 Weapon.burst_limit (verified) */
    float fire_range;            /* +0x4c Weapon.fire_range; left 0, which means 30 (verified: memset) */
    int projectile_type;         /* +0x50 the gun's projectile type, Weapon +0x1b8 (verified: weapon_spawn_projectile) */
    char unknown_54[0x4c];       /* +0x54 the alternate fire's words (Weapon +0x1bc to +0x207), all left 0 by every
                                  * maker (verified: no use found) */
    int fire_sound;              /* +0xa0 Weapon.fire_sound (verified) */
    int alt_fire_sound;          /* +0xa4 Weapon.alt_fire_sound; left 0 */
    int reload_sound;            /* +0xa8 Weapon.reload_sound; left 0 */
    int hit_sound;               /* +0xac Weapon.hit_sound, the world-hit sound (verified) */
    int alt_hit_sound;           /* +0xb0 Weapon.alt_hit_sound; left 0 */
    int creature_hit_sound;      /* +0xb4 Weapon.creature_hit_sound: the sound of a hit on a character (verified:
                                  * weapon_spawn_projectile to AmmoRecord.creature_hit_sound, ammo_update) */
    char unknown_b8[0x48];       /* +0xb8 Weapon +0x220 to +0x267, all left 0 (verified: no use found) */
} GunFireData;
RwV3d *creature_clip_travel_offset(RwV3d *out, AnimState *anim, int clip);   /* 0x1c1660: the displacement of the clip's tracked bone across it, into out (args verified from boss57_update; return open) */
float creature_clip_travel_length(AnimState *anim, int clip);   /* 0x1c1428: the length of the tracked bone's displacement across the clip (the port's notes: inferred) */
/* The tints of the blasts creature_death_blast spawns: 4 bytes each (verified: it copies them as words into explosion_spawn's colour arguments). */
extern RwRGBA creature_blast_colour_a AT_ABS(0x40f688);   /* the big blast of types 41, 56, 57 */
extern RwRGBA creature_blast_colour_b AT_ABS(0x40f690);
extern RwRGBA creature_blast_colour_c AT_ABS(0x40f698);   /* the small blast of types 28, 35 */
extern RwRGBA creature_blast_colour_d AT_ABS(0x40f6a0);
void creature_update(Actor *actor);                 /* 0x123938 */
float creature_damage_factor(int key);
int creature_look_around(Creature *creature);       /* 0x11a110 */
int actor_look_at_actor(Actor *actor, Actor *other, float tolerance);   /* 0x19a518 (args inferred) */
int creature_muzzle_position(Creature *creature, int alt, RwV3d *out);   /* 0x1195e8 */
float creature_weapon_lob_range(Actor *weapon, int slot);   /* 0x14fad0 (args inferred) */
void creature_fire(Creature *creature, int primary, int secondary);   /* 0x119798 */
int creature_target_valid(Creature *creature, Actor *target);   /* 0x117a88 */
float creature_alert_level(Creature *creature);   /* 0x1179e0 */
int creature_fully_alert(Creature *creature);     /* 0x117a40 */

AiRecord *creature_ai_record(int type, int group);   /* 0x115ee0 */
extern AttackRow creature_attacks_upper_body[] AT(0x2b45f8);   /* chosen when the target answers message 0x49 in view (inferred) */
float jump_speed_for_distance(float y0, float y1, float speed);   /* 0x1168e8 */   /* (args inferred from creature_sight) */
extern AttackRow creature_attacks_low_health[] AT(0x2b4900);   /* target health under 2 (inferred) */
extern AttackRow creature_attacks_msg71[] AT(0x2b49d0);        /* the target answered message 0x71 (inferred) */
extern AttackRow creature_attacks_ranged[] AT(0x2b47b8);       /* flag bit 1 (inferred) */
extern AttackRow creature_attacks_far[] AT(0x2b4578);          /* flag bit 3 and the creature flag 0x40000 (inferred) */
extern AttackRow creature_attacks_approach[] AT(0x2b3e30);     /* flag bit 2 (inferred) */
extern AttackRow creature_attacks_fallback[] AT(0x2b43e8);     /* flag bit 0 (inferred) */


/* creature_melee_hit support (0x119b80). */
extern TypeEntry creature_melee_sounds[] AT(0x2b55c8);   /* (type, sound) table for a melee swing that missed (verified use; sound ids open) */
extern int creature_melee_cleared AT(0x40f664);   /* gp-0x790c: creature_melee_hit clears it when a swing ends; no reader found (open) */
int creature_sight(Creature *creature);   /* 0x118228 */
int creature_chase_check(Creature *creature);   /* 0x117c88 */
int creature_type_table_find(Creature *creature, TypeEntry *table);   /* 0x116328 */
void actor_closest_body_points(Actor *a, RwV3d *out_a, Actor *b, RwV3d *out_b);   /* 0x194400 */
int creature_melee_hit(Creature *creature);   /* 0x119b80 */


/* creature_self_destruct 0x11cba0. The 16-slot table of DeadFade records
 * (28 bytes each, 0x412360) and the next slot (gp-0x78f4). */
extern DeadFade creature_blast_slots[16] AT(0x412360);
extern int creature_blast_next AT(0x40f67c);
void creature_self_destruct(Creature *creature);   /* 0x11cba0 */
extern Actor *boss_bar_actor AT(0x40fd94);   /* the boss whose health bar is drawn; 0 none (verified: boss_health_bar_set) */
extern int boss_bar_max AT(0x40fd98);   /* the bar's full value (stored by boss_health_bar_set_max; role inferred) */
void boss_health_bar_set(Actor *boss);               /* 0x16fc78: stores a0 in the boss-bar actor global; 0 clears it (verified: disassembly) */
void boss_health_bar_set_max(int max);               /* 0x16fc80 */
void anim_pose_bounds(AnimState *anim, RwV3d *min, RwV3d *max);   /* 0x19dc90 */
/* The creation data for the blood puddle (kind 0x19, KIND_FOOTPRINT_PUDDLE, 52 bytes zeroed first;
 * creature_self_destruct). Unlisted words stay 0. */
typedef struct PuddleData {
    int model;                   /* +0x00 data word 0, the model slot: 0 (inferred) */
    int section;                 /* +0x04 the creature's world section (verified) */
    char unknown_08[0x04];       /* +0x08 data word 2, left 0 (verified: no use found) */
    int template_type;           /* +0x0c the declaration's type word, 99 (verified: as ExplosionData.template_type) */
    char unknown_10[0x04];       /* +0x10 data word 4, left 0 (verified: no use found) */
    int colour;                  /* +0x14 the puddle's colour bytes red, green, blue: 0x34, 0x12, 0x13 (verified:
                                  * footprint.h PUDDLE_COLOUR_R/G/B) */
    int alpha;                   /* +0x18 the colour's alpha, 255 (verified: PUDDLE_COLOUR_A) */
    float print_fade;            /* +0x1c what each footprint loses per update, 0: they stay (verified: copied to
                                  * FootprintTrail.fade_rate) */
    float step_wetness;          /* +0x20 the wetness one footstep uses up, 0.1 (verified: copied to
                                  * FootprintTrail.step) */
    int region;                  /* +0x24 a region that wets whoever is inside it, 0 none (verified: PUDDLE_REGION) */
    float range;                 /* +0x28 reach around the puddle that wets creatures; creature_self_destruct then sets
                                  * the actor's copy to the creature's radius (verified: PUDDLE_RANGE) */
    float decay;                 /* +0x2c wetness lost each update, 1/600 (verified: PUDDLE_DECAY) */
    float wetness;               /* +0x30 wetness left, 1.0 at start (verified: PUDDLE_WETNESS) */
} PuddleData;

RwV3d *actor_body_point_at_height(RwV3d *out, Actor *actor, RwV3d *point);   /* 0x194350 */
int actor_move_to_side_of_target(Actor *actor, Actor *target, RwV3d *side, int mode, float radius);   /* 0x199eb8 */
int body_collides(Actor *actor);   /* 0x1a94f0 */
int actor_follow_route_to_actor(Actor *actor, Actor *target);   /* 0x193da0 */


/* creature_death_spawn 0x11e560. */
void creature_leap_attack(Actor *creature, RwV3d *to);   /* 0x116e90 (args from the one call; role inferred) */
void actor_scale_to_size(Actor *actor, int a2, float scale);   /* 0x1912d0 (the scale last: verified, creature_death_spawn matches only so; args from the one call here; roles inferred) */
extern AiRecord creature_split_ai_record AT(0x2b3d60);   /* the AI record a creature split off a dying one gets (verified: creature_death_spawn) */

/* The record creature_on_hit is called with (a message 10 payload). */
typedef struct CreatureHit {
    int damage;                  /* +0x00 (verified) */
    int type;                    /* +0x04 the kind of hit: 1 bullet-like, 4/7/8 knock, 9, 10, 0xb, 0xc, 0xd, 0xf have their own rules (verified use) */
    int joint;                   /* +0x08 the joint struck; 0 means 0x447 (verified) */
} CreatureHit;
void creature_on_hit(Creature *creature, Actor *source, CreatureHit *hit);   /* 0x11f6a8 */

void creature_set_state(Creature *creature, int state);   /* 0x122e78 */
int creature_get_up_clip(Creature *creature);             /* 0x116300 */
void creature_call_for_help(Creature *creature, Actor *blame);   /* 0x11ee28 (args inferred) */
void creature_reaction_update(Creature *creature, int knocked, int get_up);   /* 0x122f50 */

extern int boss_stage AT(0x411188);   /* the boss fight's stage, set by creature message 0x8c and passed as the phase to the boss behaviours (verified: the port's gaps.md) */

/* Stand-in AI rows message 0x54 / 0x56 point Creature.ai at (creature_message; contents open). */
extern AiRecord creature_ai_alt_a AT(0x2b3d40);
extern AiRecord creature_ai_alt_b AT(0x2b3d50);
extern AiRecord creature_default_ai_record AT(0x2b3d70);   /* also the one a creature has before it is first updated (verified: creature_update compares with it) */
/* An ambush point (kind 0x38): its data from +0x168 (creature_ambush_pose, creature_go_to_ambush). */
typedef struct AmbushPointData {
    char unknown_00[0x14];       /* +0x00 declaration words 0 to 4; no function reads them (verified: no use found) */
    int pose;                    /* +0x14 which pose the creature takes: 1 CREATURE_STATE_AMBUSH_COVER, 2 CREATURE_STATE_AMBUSH, 3 CREATURE_STATE_AMBUSH_BEHIND, 0 one of them at random (verified) */
    float wait_min;              /* +0x18 low end of the random pause creature_cover_shoot takes between volleys (verified use; role inferred) */
    float wait_max;              /* +0x1c high end of the pause (verified use) */
    float sight_range;           /* +0x20 creature_ambush_wait: a creature in an ambush attacks when the target is nearer than this (verified use; role inferred) */
    int node_index;              /* +0x24 the path node it sends the creature to, -1 for the nearest one (verified) */
    char unknown_28[0x04];       /* +0x28 declaration word 10; no function reads it (verified: no use found) */
    RwV3d *spot;                 /* +0x2c the path node (position first) the creature walks to; set by creature_go_to_ambush (verified) */
} AmbushPointData;
#define AMBUSH_POINT_DATA(actor) ((AmbushPointData *)((char *)(actor) + 0x168))
int creature_go_to_ambush(Creature *creature, Actor *point);   /* 0x11a4b8: 0 when none was found, else 1; point 0 looks for the nearest by route */
int creature_ambush_pose(Creature *creature, Actor *point);    /* 0x11a2c8: int because creature_ambush_run returns its result (its call is a jal, not a tail jump; 2026-11-21); what it leaves in v0 is open */
void creature_ignite(Creature *creature, int a1, int a2, float f12);   /* 0x11ca18 (args from the one call) */
int creature_is_down(Creature *creature);   /* 0x116790 */
int creature_light_hit_clip(Creature *creature);   /* 0x1161c8 */
void creature_message_turn(Creature *creature, int direction);   /* 0x11ed38 */
void creature_shake_slot_add(Creature *creature, float a, float b, float c, float d);   /* 0x115a10 */
int creature_side_hit_clip(Creature *creature, Actor *attacker);   /* 0x116218 */
int creature_start_hit_clip(Creature *creature);   /* 0x1161f0 */
int boss_message_hook(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply);   /* 0x10f178 */
int boss_hit_message(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply);   /* 0x10c5d0 */
Actor *weapon_lob_for_creature(float f12, float f13, float f14, Creature *creature, RwV3d *direction, int a2, int a3, int t0);   /* 0x14b888: returns the shot (verified) */

Creature *formation_leader(Creature *creature);          /* 0x126490: the head of the member list of its formation (index at +0x230) */
void creature_reset_counter(void);                       /* 0x11e558 */
void creature_jumps_clear(void);                         /* 0x1169f8 */
void creature_slots_clear(void);                         /* 0x11cb88 */
void creature_shake_slots_clear(void);                   /* 0x1159f8 */
void creature_burns_clear(void);                         /* 0x11c988 */
void formation_free(void);                               /* 0x126258: frees the squad table loaded by squad_load */
void creature_weapon_statics_init(void);   /* 0x14fbd8: empty (verified) */
void creature_weapon_offset(Actor *creature, int unused, RwV3d *pos, RwV3d *rot);   /* 0x11d148: the held weapon's position and rotation offsets (verified) */
extern float creature_weapon_offset_z AT_ABS(0x40f680);   /* type 48's weapon position z (read by creature_weapon_offset; verified use) */


/* A creature type record, 0x40 bytes, 17 of them from creature_default_type_record (0x411ed0) on, written by
 * creature_type_records_init (verified from the words; roles from the port's gaps.md and from the code that reads
 * them through the actor's armour record, inferred). */
typedef struct CreatureTypeRecord {
    short max_hit_points;        /* +0x00 (the declaration's word 6 overrides it at creature init) */
    short armour;                /* +0x02 */
    float walk;                  /* +0x04 walk speed per update */
    float run;                   /* +0x08 run speed per update */
    float walk_alt;              /* +0x0c the walk speed, or the alternate speed when one is given (the constructor's last float argument) */
    float turn;                  /* +0x10 turn, degrees per update */
    int near_range;              /* +0x14 ActorArmor's near range; not copied (declaration word 11 is used), but
                                  * creature_init reads it for type 0x1f (inferred name: same layout) */
    int alarm_radius;            /* +0x18 */
    int far_range;               /* +0x1c ActorArmor's far range; not copied, declaration word 12 is used (inferred:
                                  * same layout) */
    float view_angle;            /* +0x20 ActorArmor's view cone in degrees, 60 to 120; not copied, declaration word 8
                                  * is used (inferred: same layout) */
    short reaction_rate_frames;  /* +0x24 frames of the hit-reaction clip that play at reaction_rate; then rate 1.0 (verified use: creature_reaction_update) */
    short pad_26;
    float reaction_rate;         /* +0x28 the hit-reaction clip's playback rate a knock-down starts it at (verified: creature_on_hit, as anim->rate) */
    short reaction_slide_frames; /* +0x2c the hit-reaction clip's frame limit: the slide along the push runs while the frame is below it (verified use: creature_reaction_update) */
    short pad_2e;
    float knockback_scale;       /* +0x30 multiplies the knock-back push of a hit (verified use: creature_on_hit, creature_message) */
    int pad_34;
    float walk_arc;              /* +0x38 walk * 360 / turn: the distance covered while turning a full circle (inferred) */
    float run_arc;               /* +0x3c run * 360 / turn (inferred) */
} CreatureTypeRecord;
void creature_type_records_init(void);                   /* 0x125140: the boot constructor of the 17 type records */
/* tweaker_set_creature_stat 0x115b70 (the debug tweaker's command: sets one stat of the attack records of a creature type and model group, or a damage factor). */
/* An enum, not an int (inferred): tweaker_set_creature_stat's int stores do not alias entry->stat, so GCC keeps
 * entry->stat live in registers from the outer switch into the inner switch instead of reloading it per record. */
typedef enum TweakerStat {
    TWEAKER_STAT_SKIP = -1,          /* any negative value: the entry is skipped (verified) */
    TWEAKER_STAT_DAMAGE = 0,         /* the attack record's word +0x18, an int (verified) */
    TWEAKER_STAT_FLOAT_08 = 1,       /* the attack record's word +0x08, a float (verified; its role open) */
    TWEAKER_STAT_KIND = 2,           /* the attack record's word +0x14, an int (verified) */
    TWEAKER_STAT_DAMAGE_FACTOR = 3   /* a creature_damage_factors entry, a float (verified) */
} TweakerStat;
typedef struct TweakerEntry {   /* 32 bytes, from command +0x10 */
    TweakerStat stat;            /* +0x00 0 clip's word +0x18 (int), 1 word +0x08 (float), 2 word +0x14 (int),
                                  * 3 a damage factor (float); negative: skipped (verified) */
    int key;                     /* +0x04 the clip of the attack record to change, or for a damage factor the new factor's bits (verified) */
    int table;                   /* +0x08 index into creature_attack_tables, 0..7 (verified) */
    int value;                   /* +0x0c the new value, an int or a float's bits (verified) */
    int value2;                  /* +0x10 only in a special-effect command, whose entry holds the effect's parameters from
                                  * +0x04 on (SpecialFxPayload): a displacement map's colour or a transform's fourth
                                  * float (verified: tweaker_process_script) */
    char unknown_14[0x0c];       /* +0x14 the parameters' last three words; the script never sets them (verified) */
} TweakerEntry;
/* The tweaker's template types, as its name table 2 lists them ("Template Type"; the names and values are open).
 * An enum, not an int (inferred): tweaker_set_creature_stat's int stores do not stop GCC hoisting the load of
 * TweakerCommand.type out of its row loop, as the original's code shows, so the field has its own alias set. */
typedef enum TweakerTemplateType { TWEAKER_TEMPLATE_TYPE_0 } TweakerTemplateType;

typedef struct TweakerCommand {
    int kind;                    /* +0x00 which command: 0 creature stats, 1 special effect table (verified:
                                  * tweaker_dispatch_command) */
    TweakerTemplateType type;    /* +0x04 creature type to change (verified) */
    int group;                   /* +0x08 model group (verified) */
    int count;                   /* +0x0c entries (verified) */
    TweakerEntry entries[1];     /* +0x10 (verified) */
} TweakerCommand;
extern AttackRow *creature_attack_tables[9] AT(0x2b5668);   /* the attack tables the tweaker can address by index: 0x2b3e30.. in the order of the pointers; 0 ends (verified) */
const char *tweaker_name_for_value(int table, int value);   /* 0x1e0c90: the text of a value in one of the tweaker's name tables (args inferred) */
int tweaker_set_creature_stat(TweakerCommand *command);   /* 0x115b70: 0, or 1 when the table index is unknown (verified) */

int tweaker_dispatch_command(TweakerCommand *command);   /* 0x1e0c38: runs a tweaker command by its kind (word at +0x00): 0 tweaker_set_creature_stat, 1 special_fx_table_load; returns their result, else 0 (verified) */
/* The tweaker's name tables (tweaker_name_for_value 0x1e0c90, tweaker_value_for_name 0x1e0e40): the table argument 0 to 7 picks
 * one; counts verified from the loops, the kinds of names inferred from the first entries. Table 2 is actor_type_names. */
typedef struct TweakerName { const char *name; int value; } TweakerName;
extern TweakerName tweaker_anim_names[284] AT(0x3c3668);       /* table 0: ANIM_NONE, ANIM_IDLE, ... */
extern TweakerName tweaker_model_names[668] AT(0x3c2188);      /* table 1: MDL_NONE, MDL_MISSING_MODEL_PLACEHOLDER, ... */
extern const char *tweaker_attack_type_names[9] AT(0x3c49b0);  /* table 3: AT_NORMAL, AT_CHASE, ... (the value is the index) */
extern TweakerName tweaker_damage_names[15] AT(0x3c4830);      /* table 4: DAMAGE_HIDDEN, DAMAGE_PIERCE, ... */
extern TweakerName tweaker_set_names[9] AT(0x3c48a8);          /* table 5: SET_DAMAGE, SET_ATTACK_RANGE, ... */
extern TweakerName tweaker_creature_names[2] AT(0x3c49a0);     /* table 6: CREATURE, MODELFX */
extern TweakerName tweaker_attack_names[22] AT(0x3c48f0);      /* table 7: first name unknown, then ATTACK_TYPE, ... (open) */
int tweaker_value_for_name(int table, const char *name);   /* 0x1e0e40: the value of the first entry whose name equals `name` (case-insensitive) in name table 0 to 7 (attack types: its index); -1 when none or table above 7 (verified) */
#endif
