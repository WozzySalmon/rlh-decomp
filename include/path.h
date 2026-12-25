/* path.h: the camera follow state, level regions, camera splines and the
 * path graph creatures route along (src/camera_*, region_*, path_*,
 * actor_*route*). Offsets are from the disassembly (verified) unless
 * marked; meanings from the port's docs/research/ (sound-camera-rules.md,
 * script-format.md, prologue-rules.md). */
#ifndef PATH_H
#define PATH_H
#include "rlh.h"
#include "maths.h"
#include "actor.h"
#include "body.h"
#include "spline.h"
#include "gameplay.h"
#include "creature.h"

/* A field of an actor or record at a byte offset (open record layouts). */
#define OFS(record, type, offset) (*(type *)((char *)(record) + (offset)))

/* Actor fields these functions use that actor.h does not name yet. */
#define ACTOR_KIND(a)        OFS(a, int, 0x20)         /* +0x20 the actor's kind (9 door, 0x18 water, 0x36, 0x44 ...; inferred) */
#define ACTOR_SUBTYPE(a)     OFS(a, int, 0x24)         /* +0x24 type: 0x43 for the camera follow rules (inferred) */
#define ACTOR_MATRIX(a)      ((RwMatrix *)((char *)(a) + 0x60))   /* +0x60 its world matrix, position at +0x90 (verified) */
#define ACTOR_BOX_CENTRE(a)  OFS(a, RwV3d, 0x120)      /* +0x120 centre of the model box (verified: actor_model_center) */
#define ACTOR_REACH(a)       OFS(a, float, 0x130)      /* +0x130 radius for reaching a path node (inferred) */
#define ACTOR_SECTION(a)     OFS(a, int, 0x16c)        /* +0x16c the world section it is in (inferred: actor_set_body_position) */
#define ACTOR_MOVE_TARGET(a) OFS(a, RwV3d, 0x280)      /* +0x280 point a script told it to move to (verified) */
#define ACTOR_ROUTE_NODE(a)  OFS(a, PathNode *, 0x290) /* +0x290 the path node it is running to */
#define ACTOR_ROUTE_GOAL(a)  OFS(a, PathNode *, 0x294) /* +0x294 the goal node of its route; 0 none */
#define ACTOR_ROUTE_PREV(a)  OFS(a, PathNode *, 0x298) /* +0x298 the node it left (inferred) */
#define ACTOR_ROUTE_FLAGS(a) OFS(a, unsigned int, 0x29c) /* +0x29c route flags: a node is usable when its flags are a subset of the low 16 bits */

/* A path-graph node: the position first, the rest open. */
typedef struct PathNode {
    RwV3d pos;                   /* +0x00 (verified) */
    char pad_0c[0x04];           /* +0x0c the vector's unused fourth word */
    float scale;                 /* +0x10 1.0 in the level data; path_node_run_actions2 compares a distance with it (verified read; meaning open) */
    int action_count;            /* +0x14 number of script actions at +0x30 (verified) */
    char unknown_18[0x02];       /* +0x18 two bytes of the level's data before group; no function reads them (verified:
                                  * no use found) */
    short group;                 /* +0x1a routes stay within one group (verified: path_find_route) */
    unsigned short index;        /* +0x1c the node's own number in the level's path table (inferred: npc_set_target
                                  * copies it into an NPC's route goal, itself an index into path_nodes) */
    unsigned short flags;        /* +0x1e bit 0 is set on a node while path_find_route is on it (visited); the rest must be a subset of the walker's route flags (verified) */
    short links[8];              /* +0x20 neighbour node indices, -1 none (verified) */
    char actions[0x10];          /* +0x30 the node's script actions, action_count of 0x84 bytes (the record is longer than this struct) */
} PathNode;

/* The level's path nodes (0x410594, a pointer): a count, then that many
 * node pointers (verified: path_node_by_index, path_actions_serialize). */
typedef struct PathNodeTable {
    unsigned int count;
    PathNode *nodes[1];
} PathNodeTable;
extern PathNodeTable *path_nodes AT(0x410594);
extern float path_distance_far[2] AT_ABS(0x4105a4);   /* the "no route yet" distance path_find_route starts from (open: its value); path_nearest_of reads the second float, a fresh search's start distance (verified) */

/* path_nearest_of's search state (gp-relative words; verified from its loads and stores): the nearest candidate found so far
 * and its distance; `first` resets them to nothing and path_nearest_of_start_distance. */
extern PathNode *path_nearest_node AT(0x4112c0);
extern float path_nearest_distance AT(0x4112bc);
PathNode *path_first_link(PathNode *node, PathNode *excluded);                  /* 0x1cb6f8 */
PathNode *path_find_route(Actor *owner, PathNode *from, PathNode *to, unsigned int flags, int want_distance, float *distance);   /* 0x1cb1d8 */
int path_actions_serialize(int mode, char *buffer);                             /* 0x1cbd30 */
void triangle_normal(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2);             /* 0x1b73b8 */

RwV3d *path_farthest_clear_point(RwV3d *from, int group);   /* 0x1cbf98: a path point of the group that is clear and farthest from `from`, 0 if none (inferred from boss_far_point_from_target) */
int path_nearest_of(Actor *actor, PathNode *from, int count, PathNode **candidates, int *index, float *distance, int first, float limit);   /* 0x1cb8b8: searches outward along node links for the nearest of `candidates`; the index goes to *index (args verified from path_nearest_of_wrapper; roles inferred) */
int path_nearest_of_wrapper(Actor *actor, PathNode *from, int count, PathNode **candidates, float *distance);   /* 0x1cbce8: the index path_nearest_of found among the `count` candidates, `count` if none (verified) */
PathNode *path_node_by_index(int index);                                        /* 0x1cb6e0 */
PathNode *actor_nearest_path_node_toward(Actor *from, Actor *to);               /* 0x196638 */
#define ROUTE_CANDIDATES 16   /* inferred: the two tables are 0x40 bytes each and the original does not bound the count */
extern PathNode *route_candidate_nodes[ROUTE_CANDIDATES] AT(0x41f500);   /* actor_find_by_route: each candidate's nearest path node (verified) */
extern Actor *route_candidate_actors[ROUTE_CANDIDATES] AT(0x41f540);     /* the candidates (verified) */
Actor *actor_find_by_route(Actor *actor, int kind, int type, float *distance);  /* 0x197ce8: the actor of that kind (and type unless negative) nearest by route, or 0; the route length goes to distance unless it is 0 (inferred) */
int path_node_run_actions(Actor *actor, PathNode *target);   /* 0x1c7598: steps along the route toward `target` (0: none); 1 when the actor may carry on, 0 when it was just given a node (verified: its definition). Callers holding the node as an int cast it */
PathNode *path_node_run_actions2(RwV3d *from, RwV3d *to, int group, float radius);   /* 0x1caef8: the node to walk to from a point toward another (group -2 creatures, -1 any) */
int path_node_actions_finished(Actor *actor, PathNode *node, int mode);   /* 0x1c7688: runs the node's actions (mode 1 arriving, 2 leaving); 1 when the actor may carry on */
int path_step_run(Actor *actor, PathNode *node, float radius);                   /* 0x1991f8 */
PathNode *path_route(Actor *actor, PathNode *from, PathNode *to, unsigned int flags, int a4);   /* 0x1cb520 */
PathNode *path_choose_successor(Actor *actor, PathNode *from, PathNode *at, unsigned int flags, float chance);   /* 0x1cb558 */
extern char *path_points AT(0x4109f8);   /* the level's path points, 0x30 bytes each; the position first (verified: path_point_by_index) */
RwV3d *path_point_by_index(int index);                                          /* 0x1eb3d0 */

/* A script action naming a path point (+0x0c). */
typedef struct PathAction {
    char unknown_00[0x0c];       /* +0x00 the script action's words before the point index; not read through this view
                                  * (verified: no use found) */
    int point;                   /* +0x0c index into the level's path points (verified) */
} PathAction;

/* The camera: the actor it follows (0x410130; actor_give_control sets
 * it), the actor it focuses and the one before. */
extern Actor *camera_follow_actor AT(0x410130);
extern Actor *camera_focus_actor AT(0x410128);
extern Actor *camera_focus_previous AT(0x41012c);
extern int chase_stick_steering AT(0x410134);   /* read by the chase run (inferred) */
void camera_focus_reset(int hold_pending);       /* 0x194cb0 */

/* Level change request: the number (up to 100) and the pending flag. */
extern unsigned int level_requested AT(0x41048c);
extern int level_request_pending AT(0x410494);

/* The level's declared actors (0x410150 of them). */
extern unsigned int actor_decl_count AT(0x410150);

/* Region volumes: a table of 512 slots (0x410990; script-format.md). */
typedef struct Region {
    short min_y;                 /* +0x00 (verified) */
    short max_y;                 /* +0x02 (verified) */
    char unknown_04[0x04];       /* +0x04 a word of the level's data no function reads (verified: no use found) */
    int point_count;             /* +0x08 polygon points (verified) */
    float *points;               /* +0x0c (x, z) pairs (verified) */
} Region;
extern Region *region_table AT(0x410990);
int region_point_in_polygon(float *points, int count, float x, float z);   /* 0x1b9588 */
int region_contains_point(RwV3d *point, float height, int index);   /* 0x193348: the body at `point` (feet) of `height` is inside region `index` (verified: its definition; the point comes before the height (verified 2026-11-21: with the height first, sound_actor_active and trigger_test set the height before the point where the original sets it in the call's delay slot, 2 words off each; the float goes in f12 either way)) */

/* Camera splines: 512 of Spline (0x410a14); points of 0x20 bytes. */
typedef struct SplinePoint {
    RwV3d pos;                   /* +0x00 */
    float one;                   /* +0x0c 1.0 */
    int type;                    /* +0x10 0 none, 1 curve, 2 straight */
    float seconds;               /* +0x14 from this point to the next */
    char pad_18[0x08];           /* +0x18 no function reads it; rounds a point to 0x20 bytes (inferred) */
} SplinePoint;
extern Spline *camera_spline_table AT(0x410a14);   /* the export names it */
void catmull_rom_point(RwV3d *out, SplinePoint *p0, SplinePoint *p1, SplinePoint *p2, SplinePoint *p3, float t);   /* 0x1d8cf0 */
void path_spline_segment_points(Spline *spline, int i, SplinePoint **prev, SplinePoint **cur, SplinePoint **next, SplinePoint **after);

int world_section_at_fn(RwV3d *point, int hint);   /* 0x1e9188 */
#include "grid.h"   /* actor_grid and actor_grid_move */
void matrix_translate_local(RwMatrix *out, RwMatrix *in, float x, float y, float z);   /* 0x1b9238 */
void matrix_turn_z(RwMatrix *out, RwMatrix *in, int angle);   /* 0x1b8d08 */
void actor_model_center(Actor *actor, RwV3d *out);   /* 0x194a18 */
void segment_query_set_field_44(SegmentQuery *query, unsigned int excluded);   /* 0x1974f0 */
void path_spline_nearest_on_segment(SplineWalker *w);   /* 0x1937e0 */
int path_follow_step(Actor *actor, int node);   /* 0x198dd8 */
int path_step_walk(Actor *actor, RwV3d *point, float radius);   /* 0x199500 */
void path_statics_init(void);   /* 0x198f68: the counting loop of an 8-object array constructor whose body is empty (inferred) */

#endif
