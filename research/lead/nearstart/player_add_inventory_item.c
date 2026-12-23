
typedef struct 
{
  float x;
  float y;
  float z;
} RwV3d;
typedef struct RwMatrix
{
  RwV3d right;
  unsigned int flags;
  RwV3d up;
  unsigned int pad1;
  RwV3d at;
  unsigned int pad2;
  RwV3d pos;
  unsigned int pad3;
} RwMatrix;
extern float sin_table[2048];
extern float cos_table[2048];
extern float tan_table[2048];
extern RwMatrix matrix_turn_scratch;
inline static float vu0_sqrt(float x)
{
  float r;
  asm __volatile__("mfc1 $8, %1\n\tqmtc2 $8, $vf1\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "f"(x) : "$8");
  return r;
}

inline static float vu0_distance(RwV3d *a, RwV3d *b)
{
  float va[4] __attribute__((aligned(16)));
  float vb[4] __attribute__((aligned(16)));
  float r;
  va[0] = a->x;
  va[1] = a->y;
  va[2] = a->z;
  vb[0] = b->x;
  vb[1] = b->y;
  vb[2] = b->z;
  asm __volatile__("lqc2 $vf4, %1\n\tlqc2 $vf5, %2\n\tvsub.xyz $vf5, $vf5, $vf4\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvsqrt Q, $vf4x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "m"(*va), "m"(*vb) : "$8");
  return r;
}

inline static float vu0_vec3_length(RwV3d *v)
{
  float t[4] __attribute__((aligned(16)));
  float r;
  t[0] = v->x;
  t[1] = v->y;
  t[2] = v->z;
  t[3] = 0.0f;
  asm __volatile__("lqc2 $vf5, %1\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvsqrt Q, $vf4x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "m"(*t) : "$8");
  return r;
}

float vec3_angle_between(RwV3d *a, RwV3d *b);
void random_cross_axes(RwV3d *dir, RwV3d *a, RwV3d *b);
void vec3_lerp(RwV3d *out, RwV3d *a, RwV3d *b, float t);
void vec3_normalize_unguarded(RwV3d *v);
float vec3_normalize(RwV3d *v);
void matrix_identity(RwMatrix *m);
void matrix_rotation_x(RwMatrix *m, int angle);
void matrix_rotation_y(RwMatrix *m, int angle);
void matrix_multiply(RwMatrix *out, RwMatrix *a, RwMatrix *b);
int matrix_look_at(RwMatrix *out, RwV3d *eye, RwV3d *target, RwV3d *up);
void vec3_mul_matrix(RwV3d *out, RwMatrix *m, RwV3d *v);
void matrix_from_direction(RwMatrix *out, RwV3d *direction);
float plane_distance(RwV3d *normal, RwV3d *point, float offset);
void vec3_mul_matrix_transposed(RwV3d *v, RwMatrix *m, RwV3d *out);
void vec3_components_mul_matrix_transposed(float *x, float *y, float *z, RwMatrix *m);
void matrix_copy(void *to, void *from);
void quat_to_matrix(RwMatrix *out, float *quat);
void matrix_to_quat(RwMatrix *m, float *quat);
void quat_slerp(float *a, float *b, float *out, float t);
void matrix_from_axes(RwMatrix *out, RwV3d *x_axis, RwV3d *y_axis, RwV3d *z_axis);
void matrix_turn_x(RwMatrix *out, RwMatrix *in, int angle);
void matrix_turn_y(RwMatrix *out, RwMatrix *in, int angle);
void matrix_translate(RwMatrix *out, RwMatrix *in, float x, float y, float z);
void vec3_transform_many(RwMatrix *m, float *out, float *in, unsigned int count);
void vec3_reflect(RwV3d *out, RwV3d *v, RwV3d *n);
extern int quat_next_axis[3];
int segment_cross_2d(RwV3d *a0, RwV3d *a1, RwV3d *b0, RwV3d *b1, float *out);
RwV3d *vec3_bounce_off_plane(RwV3d *out, RwV3d *normal, RwV3d *v, float k);
float vec3_distance(RwV3d *a, RwV3d *b);
void vec_rotate_y_table(RwV3d *v, float angle);
void maths_tables_init(void);
void maths_init_nothing(void);
void trig_tables_init(void);
void vu0_vif0_reset_and_load_defaults(void);
void matrix_rotate_x(RwMatrix *out, RwMatrix *in, float angle);
void matrix_rotate_y(RwMatrix *out, RwMatrix *in, float angle);
void matrix_scale(RwMatrix *out, RwMatrix *in, float factor);
typedef struct AnimState
{
  int group;
  void *clump;
  void *instance;
  void *interp;
  int clip;
  int playing;
  unsigned int mode;
  unsigned int frame;
  struct ClipRecord *record;
  void *root_frame;
  char unknown_28[0x08];
  RwV3d root_pos;
  char unknown_3c[0x04];
  float blend_weight;
  int blend_arg;
  float rate;
  float root_scale;
  int upper_clip;
  int upper_playing;
  unsigned int upper_mode;
  unsigned int upper_frame;
  void *upper_record;
  int state;
  int fire_mode;
  float upper_weight;
  int has_model_flag;
  char unknown_74[0x0c];
} AnimState;
typedef struct ClipRecord
{
  char unknown_00[0x20];
  unsigned int loop_frame;
  char unknown_24[0x10];
  unsigned int event_frame;
  void *track;
} ClipRecord;
typedef struct ClipEntry
{
  void *animation;
  int key;
  int size;
  void *memory;
  void *record;
} ClipEntry;
extern ClipEntry anim_clip_registry[512];
typedef struct ModelRecord
{
  char name[0x20];
  RwV3d size;
  char unknown_2c[0x04];
  RwV3d centre;
  char unknown_3c[0x04];
  void *clump;
  int frame_anims;
  int interp;
  char unknown_4c[0x08];
  int root_motion;
  char unknown_58[0x04];
  int user_count;
  char unknown_60[0x04];
  float scale;
  char unknown_68[0x0c];
  void *start_record;
  char unknown_78[0x08];
  float frame[4][4];
} ModelRecord;
extern ModelRecord model_records[];
typedef struct ModelGroup
{
  void *clump;
  int frame_anims;
  int interp;
  char unknown_0c[0x08];
  int root_motion;
  char unknown_18[0x04];
  int user_count;
  char unknown_20[0x04];
  float scale;
  char unknown_28[0x0c];
  void *start_record;
  char unknown_38[0x08];
  float frame[3][4];
  char unknown_70[0x50];
} ModelGroup;
extern ModelGroup model_groups[];
typedef struct ModelBox
{
  RwV3d size;
  char unknown_0c[0x04];
  RwV3d centre;
  char unknown_1c[0x04];
  char unknown_20[0x14];
  int use_frame_ltm;
  char unknown_38[0x0c];
  float scale;
  char unknown_48[0x18];
  float joint_matrix[16];
  char unknown_a0[0x20];
} ModelBox;
extern ModelBox model_boxes[];
extern void *anim_bind_instance;
extern char frameanim_take_first[];
extern int clip_table_last;
int model_group_anim_set(int group);
void anim_clip_statics_init(void);
void *anim_compress_keys(void *animation);
extern AnimState anim_pool[];
extern int anim_pool_count;
extern const char *anim_name_clip_104;
extern const char *anim_name_clip_1;
extern const char *anim_name_default;
const char *anim_clip_special_rate(int clip);
extern int anim_hierarchy_records[128][5];
void *anim_clip_find(int group, int clip, ClipRecord **record);
AnimState *anim_pool_alloc(void);
float anim_clip_length(AnimState *anim);
void model_instance_free(AnimState *anim);
void *anim_model_instance(AnimState *anim, int model, unsigned int class_flags);
void anim_init_record(AnimState *anim, RwV3d *start);
void *model_instance_bounds(AnimState *anim, void *out, void *clump, unsigned int class_flags);
void anim_set_root_matrix(AnimState *anim, RwMatrix *m);
void anim_set_clip(AnimState *anim, int clip, int mode);
void anim_advance(AnimState *anim, int a1, float dt, float upper_dt);
void anim_bind_clip_hierarchy(AnimState *anim);
void anim_clip_start(AnimState *anim, const char *name);
void anim_crossfade_bind(AnimState *anim);
void anim_crossfade_start(AnimState *anim);
void anim_crossfade_weight(AnimState *anim);
void *anim_find_skin_cb(void *atomic, void **out);
void *anim_find_upper_cb(void *atomic, void **out);
void anim_free_hierarchy(AnimState *anim);
void anim_key_quat_read(float *out, char *anim, int index);
void anim_key_quat_write(float *in, char *anim, int index);
int anim_locomotion_rates(AnimState *anim);
void anim_rebind_if_pending(AnimState *anim);
int anim_setup_callbacks(AnimState *anim);
void anim_update(AnimState *anim, RwV3d *moved, unsigned char *report);
void anim_upper_bind(AnimState *anim);
void *anim_upper_end_cb(void *obj, void *frame, AnimState *anim, float time);
void anim_upper_reset(AnimState *anim);
void anim_upper_start(AnimState *anim);
void anim_upper_update(AnimState *anim);
void anim_upper_weight(AnimState *anim);
void clip_table_clear(void);
void clip_table_trim(void);
void clip_table_free_group(int group);
struct Actor;
int actor_clip_frame(struct Actor *actor);
int actor_upper_clip_frame(struct Actor *actor);
int actor_clip_on_event_frame(struct Actor *actor);
int anim_clip_lookup(int clip, int group);
void *anim_find_frame_by_id(AnimState *anim, int id);
void frame_world_position(void *frame, RwV3d *out);
void anim_reset_skins(void *clump);
void *anim_reset_skin_cb(void *atomic, void *data);
typedef struct ActorList
{
  int count;
  struct Actor *first;
  struct Actor *last;
  int link_offset;
} ActorList;
struct ActorKindRecord;
typedef struct Actor
{
  int unknown_00;
  int turn_mode;
  unsigned int flags;
  unsigned int flags2;
  unsigned int tint;
  float model_scale;
  float tone_a;
  float tone_b;
  int kind;
  int type;
  int serial;
  int field_2c;
  char unknown_30[0x04];
  struct Actor *next_of_kind;
  char unknown_38[0x0c];
  struct Actor *next_child;
  struct Actor *grid_next;
  int grid_cell;
  float speed;
  int fx_mode;
  char unknown_58[0x08];
  RwV3d right;
  char unknown_6c[0x04];
  RwV3d up;
  char unknown_7c[0x04];
  RwV3d forward;
  char unknown_8c[0x04];
  RwV3d pos;
  char unknown_9c[0x04];
  struct Actor *owner;
  void *attach;
  int children_head;
  struct Actor *first_child;
  char unknown_b0[0x08];
  void (*pre_update)(struct Actor *);
  void (*update)(struct Actor *);
  int (*message)(struct Actor *, struct Actor *, int, int, void *);
  int field_c4;
  void (*free_hook)(struct Actor *);
  void (*destroy)(struct Actor *);
  AnimState *anim;
  int model;
  char unknown_d8[0x08];
  RwV3d last_pos;
  char unknown_ec[0x04];
  RwV3d velocity;
  char unknown_fc[0x04];
  unsigned int field_100;
  unsigned int class_flags;
  char unknown_108[0x08];
  int field_110;
  char unknown_114[0x0c];
  float box_centre_x;
  float field_124;
  float box_centre_z;
  char unknown_12c[0x04];
  float bounding_radius;
  char unknown_134[0x0c];
  float box_size_x;
  float height;
  float box_size_z;
  char unknown_14c[0x04];
  RwV3d wall_point;
  char unknown_15c[0x04];
  void *body;
  struct ActorKindRecord *kind_record;
} Actor;
typedef struct ActorKindRecord
{
  char unknown_00[0x14];
  int model;
  void (*init)(struct Actor *actor);
  void (*update)(struct Actor *);
  int (*message)(struct Actor *, struct Actor *, int, int, void *);
  int field_24;
  void (*free_hook)(struct Actor *);
  void (*destroy)(struct Actor *);
  int (*serialize)(struct Actor *actor, int mode, char *buffer);
  unsigned int flags;
  unsigned int field_38;
  unsigned int class_flags;
  int field_40;
  char unknown_44[0x04];
  struct ActorArmor *armor;
} ActorKindRecord;
typedef struct KindList
{
  int count;
  struct Actor *first;
  struct Actor *last;
  char unknown_0c[0x04];
} KindList;
extern KindList kind_lists[];
typedef struct ActorArmor
{
  short max_health;
  short armor;
  float field_04;
  float field_08;
  char unknown_0c[0x04];
  float field_10;
  unsigned int field_14;
  int field_18;
  unsigned int field_1c;
  float field_20;
  unsigned short field_24;
  char unknown_26[0x02];
  float field_28;
  unsigned short field_2c;
  char unknown_2e[0x02];
  float field_30;
} ActorArmor;
typedef struct ActorQuery
{
  Actor *viewer;
  Actor *current;
  char unknown_08[0x08];
  RwV3d centre;
  float unknown_1c;
  int kind;
  int kind_excluded;
  int type;
  int type_excluded;
  unsigned int class_any;
  unsigned int class_none;
  float radius;
  float cone;
  unsigned int options;
  Actor *skip;
  char grid_state[0x18];
} ActorQuery;
void actor_query_init(ActorQuery *query, int a1, RwV3d *centre, float radius, float cone);
void actor_query_set_options(ActorQuery *query, unsigned int options);
ActorQuery *actor_query_init_ret(ActorQuery *query, int a1, RwV3d *centre, float radius, float cone);
void actor_query_set_field_28(ActorQuery *query, int type);
void actor_query_set_field_44(ActorQuery *query, Actor *skip);
void actor_query_set_filter(ActorQuery *query, int filter);
Actor *actor_query_iterate(ActorQuery *query);
Actor *actor_by_decl_index(int index);
void actor_free(Actor *actor);
int actor_target_index(Actor *actor);
void actor_size_from_model(Actor *actor);
void actor_bounding_radius(Actor *actor);
void actor_body_shape(Actor *actor);
void actor_start_clip(Actor *actor, int clip, int mode);
void actor_clip_events(Actor *actor, int upper);
int actor_damage_share_per_update(int amount);
float actor_distance(Actor *a, Actor *b);
void actor_place_in_region(Actor *actor, int region, float height);
void actor_set_controlled(Actor *actor);
void actor_set_owner(Actor *actor, Actor *owner);
Actor *actor_spawn_attached(Actor *parent, void *record);
void actor_spawn_gib_burst(float scale, Actor *actor, RwV3d *position, int count);
void actor_spin_x(Actor *actor, int angle);
int actor_take_damage(Actor *actor, Actor *source, int amount, int type, int armour);
int actor_clip_done(Actor *actor);
int actor_close_in_on_target(Actor *actor, Actor *target, float radius, float reach, int mode);
int actor_joint_world_position(Actor *actor, int joint, RwV3d *out);
int actor_keep_away(Actor *actor, RwV3d *point, float distance);
int actor_route_to_node(Actor *actor, int index);
void actor_rotate_z(Actor *actor, int angle);
void actor_start_idle(Actor *actor);
void actor_step_run_clip(Actor *actor, int clip, float speed);
int actor_turn_toward_point(Actor *actor, RwV3d *point, int a2);
int actor_upper_done(Actor *actor);
int actor_walk_until_distance(Actor *actor, RwV3d *point, float distance);
int actor_turn_at_rate(Actor *actor, RwV3d *point, int away, float degrees);
RwV3d *actor_target_position(void *target);
void actor_delete(Actor *actor);
Actor *actor_spawn_item_at(Actor *item);
int actor_play_and_turn_in_place(Actor *actor, int clip, float rate);
int actor_play_and_turn_in_place_reverse(Actor *actor, int clip, float rate);
void actor_step_walk_clip(Actor *actor, int clip, float speed);
void actor_step_toward_point(Actor *actor, RwV3d *point, float speed);
int actor_send_message(Actor *target, Actor *sender, int message, int data, void *reply);
extern unsigned char trigger_flags[256];
struct Actor;
typedef struct Trigger
{
  RwV3d pos;
  char unknown_0c[0x04];
  RwV3d search_centre;
  char unknown_1c[0x04];
  float search_radius;
  char unknown_24[0x0c];
  int type;
  char unknown_34[0x04];
  int flag_set;
  int flag_set2;
  int output;
  int entry_clear;
  int flag_clear;
  int mode;
  float radius;
  int path_point;
  float facing;
  int dest_state;
  int fresh_start;
  int region;
  float teleport_height;
  int actor_type;
  int actor;
  int each_actor;
  int message_actor;
  int message;
  char message_data[4];
  float delay;
  int zone_actor;
  int item;
  int rearm;
  int fire_request;
  int inside;
  int delay_counter;
  int pulse;
  int action_count;
  char actions[1];
} Trigger;
typedef struct TriggerList
{
  unsigned int count;
  Trigger *items[1];
} TriggerList;
extern TriggerList *trigger_list;
extern struct Actor *trigger_zone_actor;
int trigger_get(int n);
void trigger_set(int n, int value);
void trigger_update(Trigger *trigger);
void trigger_init(Trigger *trigger);
int trigger_test(Trigger *trigger, struct Actor *actor, RwV3d *at);
int trigger_tick(Trigger *trigger, struct Actor *actor);
void trigger_fire(Trigger *trigger, struct Actor *actor);
void trigger_actor_edge(Trigger *trigger, struct Actor *actor);
void trigger_use(Trigger *trigger, struct Actor *sender, int message, int data, void *reply);
void triggers_update_all(void);
int item_use_on_world(struct Actor *item);
void actions_mention_line(void *actions, int count, Actor *sender, int message, int data);
int actor_play_sound(int sound, Actor *actor, int a2, float f12, float f13, int a3);
void actor_sound_move(int handle, RwV3d *to);
void actor_sound_stop(int handle, float fade);
typedef struct SoundActorData
{
  char unknown_00[0x14];
  int near_trigger_a;
  int near_trigger_b;
  int start_trigger;
  int stop_trigger;
  char unknown_24[0x04];
  float play_arg_b;
  int play_arg;
  int region;
  int range_mode;
  int range_mode2;
  int sound;
  float play_arg_a;
  float fade;
  char unknown_48[0x04];
  int multi;
  float gap_min;
  float gap_max;
  int stop_on_repeat;
  int slots[9];
  int playing;
  float timer;
  int handle;
  int handle2;
  int slot;
  int repeat;
  int was_near_actor;
  int was_near_camera;
  int active_result;
} SoundActorData;
int sound_actor_active(Actor *actor);
typedef struct PropData
{
  int model_now;
  char unknown_04[0x10];
  float message_74_value;
  char unknown_18[0x0c];
  int clear_body_flag;
  int alt_clip;
  char unknown_2c[0x0c];
  int active_trigger;
  int spline;
  float spline_speed;
  char unknown_44[0x04];
  int swap_model;
  int swap_trigger;
  int has_sound;
  float beam_width;
  unsigned char beam_colour[4];
  int beam_sparks;
  int beam_damage;
  int beam_second_hit;
  int beam_second_amount;
  int toggle_sound;
  char unknown_70[0x08];
  int beam_end_sound;
  int beam_hit_sound;
  int handle_a;
  int handle_b;
  int clip_a;
  int clip_b;
  float spline_pos;
  int turning;
  int sound_on;
  int beam_handle;
  float turn_target;
  float turn_rate;
  float turn_angle;
} PropData;
extern Actor *controlled_actor;
void actor_change_model(Actor *actor, int model);
int scriptent_use_message(Actor *actor, int a1, int message, void *data, void *data2);
int armor_charger_serialize(Actor *actor, int mode, char *buffer);
void model_apply_growth(void *clump, void *parameters, void *texture);
typedef struct RangeTarget
{
  Actor *actor;
  int unknown_04;
} RangeTarget;
extern RangeTarget range_targets[];
int range_raise_random(Actor *range);
void range_reward(Actor *range);
extern struct ContainerItem range_receipt[6];
typedef struct NpcClipEntry
{
  int clip;
  char unknown_04[0x08];
  int flag;
} NpcClipEntry;
typedef struct NpcClipRow
{
  int type;
  NpcClipEntry *entries;
  int count;
} NpcClipRow;
extern NpcClipRow npc_clip_table[];
extern int npc_talk_clips[4];
NpcClipEntry *npc_pick_idle_variant(Actor *actor, int type, NpcClipRow *table, int group);
void prop_change_state(Actor *actor, void *data);
int serialize_actor_base(Actor *actor, char *buffer, int mode);
int serialize_u32(void *field, char *buffer, int mode);
void holo_target_lower(Actor *actor, int hit);
void prop_start_turn(Actor *actor, float a, float b);
void prop_beam_update(Actor *actor);
float beam_segment_param(RwV3d *a, RwV3d *b, RwV3d *p);
extern int prop_beam_ready;
extern unsigned char prop_beam_decal_colour[4];
extern RwV3d prop_beam_last_decal;
void prop_release(Actor *actor);
void prop_init(Actor *actor);
void gizmo_update(Actor *actor);
void world_add_sway(Actor *actor);
int beam_trace_hit(Actor *ignore, RwV3d *from, RwV3d *to, Actor **hit_actor, RwV3d *hit_point, RwV3d *hit_normal);
typedef struct ShootingRangeData
{
  char unknown_00[0x14];
  float duration;
  float delay_start_min;
  float delay_start_max;
  float delay_end_min;
  float delay_end_max;
  float pass_ratio;
  char unknown_2c[0x0c];
  float time_left;
  float raise_timer;
  int raised;
  int hits;
} ShootingRangeData;
typedef struct HoloTargetData
{
  char unknown_00[0x14];
  int hits;
  float time;
  char unknown_1c[0x10];
  int hits_left;
  float timer;
} HoloTargetData;
void automap_marker_init(Actor *actor);
void automap_marker_fire(Actor *actor);
void automap_marker_update(Actor *actor);
int automap_marker_message(Actor *actor, Actor *sender, int message, void *data, void *reply);
int automap_marker_serialize(Actor *actor, int mode, char *buffer);
void particle_container_init(Actor *actor);
void hive_release_swarm(Actor *hive, float a, float b, int c, int d, int e);
int hive_send_attacker(Actor *hive, Actor *target);
void hive_init(Actor *actor);
void hive_update(Actor *actor);
int hive_message(Actor *actor, Actor *sender, int message, void *data, void *reply);
void holo_target_init(Actor *actor);
void shooting_range_init(Actor *actor);
int shield_type_counts(int type);
int shield_recharge_serialize(Actor *actor, int mode, char *buffer);
void shield_recharge_init(Actor *actor);
void shield_recharge_update(Actor *actor);
int shield_recharge_message(Actor *actor, Actor *sender, int message, void *data, void *reply);
void shield_init(Actor *actor);
void shield_update(Actor *actor);
int shield_message(Actor *actor, Actor *sender, int message, void *data, void *reply);
void biogrowth_init(Actor *actor);
void biogrowth_release(Actor *actor);
void armor_charger_init(Actor *actor);
typedef struct AmmoRecord
{
  int shape;
  int word1;
  int word2;
  int type;
  char unknown_10[0x0c];
  int w1c;
  int w20;
  int w24;
  int w28;
  float f2c;
  float f30;
  int w34;
  int range;
  float speed;
  char unknown_40[0x04];
  unsigned int flags;
  unsigned int tint;
  float f4c;
  float f50;
  float f54;
  float f58;
  float f5c;
  int spawn_sound;
  int w64;
  int life_frames;
  int word6c;
  RwV3d velocity;
  int w7c;
  int trail;
  int trail2;
  int word88;
  int beam;
  char unknown_90[0x04];
  Actor *homing_target;
  int w98;
  char unknown_9c[0x04];
  int wa0;
  int wa4;
  int wa8;
  int wac;
  int sound_loop;
  int wb4;
  int wb8;
  float fbc;
  int fx_a;
  int fx_b;
  float fx_scale;
} AmmoRecord;
typedef struct Ammo
{
  Actor actor;
  AmmoRecord r;
} Ammo;
extern unsigned char ammo_colour_type127_a[4];
extern unsigned char ammo_colour_type127_b[4];
extern unsigned char ammo_colour_type119_a[4];
extern unsigned char ammo_colour_type119_b[4];
extern unsigned char ammo_smoke_colour_a[4];
extern unsigned char ammo_smoke_colour_b[4];
void ammo_defaults(AmmoRecord *record);
Actor *ammo_create(int type, RwV3d *position, void *matrix);
void ammo_init(Ammo *ammo);
void ammo_release(Actor *actor);
void ammo_update(Actor *actor);
void ammo_detonate(Actor *actor, AmmoRecord *record);
void ammo_move_straight(Actor *actor);
void ammo_move_ballistic(Actor *actor);
void weapon_projectile_first_update(Actor *actor);
extern unsigned int ammo_last_tint;
int anim_copy_pose(void *from, void *to);
void ammo_contact(Actor *ammo, Actor *other);
void weapon_nearest_target(Actor *ammo);
int tangent_points_to_circle_xz(RwV3d *from, RwV3d *centre, RwV3d *out_a, RwV3d *out_b, float radius);
void actor_fx_pipeline_set(void *model, float amount, unsigned int colour);
extern unsigned char ammo_blast_colour_a[4];
extern unsigned char ammo_blast_colour_b[4];
extern unsigned char ammo_blast24_colour_a[4];
extern unsigned char ammo_blast24_colour_b[4];
void weapon_detonation_effects(Actor *ammo);
extern unsigned char ammo_colour_impact[4];
extern unsigned char ammo_colour_default_a[4];
extern unsigned char ammo_colour_default_b[4];
void particle_set_colour_range(unsigned char *a, unsigned char *b);
extern float particle_colour_range_a[4];
extern float particle_colour_range_b[4];
int smoke_trail_alloc(int a0, float f12, float f13, unsigned char *a, unsigned char *b);
void particle_trail_emit(int handle, RwV3d *position, RwV3d *velocity, RwV3d *accel, int count, float f12, float f13, float f14);
void smoke_trail_emit(int handle, RwV3d *position, int count, float f12, float f13, float f14);
int particle_missile_exhaust(RwV3d *position, RwV3d *direction, int count, int handle, float cone, float life, float size, float size_rate);
RwV3d *ammo_homing_move(RwV3d *out, Actor *ammo);
RwV3d *ammo_steer_to_target(RwV3d *out, Actor *ammo);
void weapon_orient_to_direction(Actor *actor, RwV3d *direction);
void shot_smoke_streak(float size, float life, float delay, float growth, float alpha_rate, float u, float v, RwV3d *position, RwV3d *direction, unsigned char *colour, int drift_address);
int weapon_any_actor_near(RwV3d *position, int owner_is_kind7, float radius);
Actor *special_fx_spawn(float duration, int fx_b, int fx_a, RwV3d *position, RwV3d *matrix, Actor *source);
typedef struct CartridgeRecord
{
  char unknown_00[0x14];
  RwV3d velocity;
  char unknown_20[0x04];
  float spin;
  float floor_height;
  int bounces;
  int sound;
} CartridgeRecord;
typedef struct Cartridge
{
  Actor actor;
  CartridgeRecord r;
} Cartridge;
void ammo_cartridge_update(Cartridge *cartridge);
void ammo_lob_at_target(Actor *actor, Actor *target);
int particle_trail_alloc(int count, float life, float size_rate);
void impact_spray(float degrees, RwV3d *position, RwV3d *dir, int count);
typedef struct DetonationMarkData
{
  char unknown_00[0x1c];
  int word_1c;
  char unknown_20[0x04];
  float radius;
  char unknown_28[0x04];
  int life;
  int word_30;
  float word_34;
  char unknown_38[0x08];
  int word_40;
  char unknown_44[0x04];
  float word_48;
  char unknown_4c[0x10];
} DetonationMarkData;
float ammo_ballistic_speed(float max_speed, float range, float angle, float height);
typedef struct Weapon
{
  Actor actor;
  char unknown_pad[0x168 - (sizeof(Actor))];
  int model;
  char unknown_16c[0x08];
  int kind;
  char unknown_178[0x04];
  int stack_count;
  float pickup_size;
  unsigned int mode_flags;
  unsigned int tint;
  int ammo;
  int cost;
  int damage;
  int hit_kind;
  float lock_range;
  float field_1a0;
  float field_1a4;
  float fire_rate;
  int capacity;
  int burst_limit;
  float fire_range;
  int shell_kind;
  char unknown_1bc[0x04];
  int alt_cost;
  int alt_damage;
  int alt_hit_kind;
  float alt_lock_range;
  float alt_field_1d0;
  float alt_field_1d4;
  float alt_fire_rate;
  char unknown_1dc[0x04];
  int alt_burst_limit;
  float alt_fire_range;
  int shell_kind_alt;
  char unknown_1ec[0x04];
  float field_1f0;
  int max_damage;
  int max_capacity;
  int max_burst_limit;
  int fire_effect;
  int alt_fire_effect;
  int fire_sound;
  int alt_fire_sound;
  int reload_sound;
  int hit_sound;
  int alt_hit_sound;
  int field_21c;
  int field_220;
  int field_224;
  float lock_duration;
  char unknown_22c[0x04];
  float wait;
  float alt_wait;
  int field_238;
  int alt_counter;
  Actor *effect_actor;
  float effect_timer;
  int effect_handle;
  unsigned char slot;
  char unknown_24d[0x03];
  int beam;
  int shots_fired;
  Actor *last_hit;
  float lock_timer;
  int reload_pending;
  unsigned int state_flags;
  char unknown_268[0x14];
  Actor *lock_target;
} Weapon;
typedef struct WeaponRow
{
  int aim_clip;
  int fire_clip;
  int reload_clip;
  int draw_clip;
  int attach_frame;
  int hide_frame;
  int pending_reload;
  int unknown_1c;
} WeaponRow;
extern WeaponRow weapon_rows[20];
extern Weapon *weapon_slots[20];
extern int ammo_reserve[20];
extern int weapon_class_slots[3];
Weapon *inventory_take_into_slot(Weapon *item, int slot);
int weapon_hitscan(Weapon *weapon, RwV3d *from, RwV3d *direction, Actor *target, int a4);
int attach_to_joint(Actor *owner, Actor *item, int joint);
typedef struct MuzzleLightRecord
{
  int word0;
  int word1;
  char unknown_08[0x04];
  int kind;
  char unknown_10[0x04];
  int word5;
  int word6;
  int word7;
  int word8;
  char unknown_24[0x04];
  float word10;
  char unknown_2c[0x04];
  float word12;
  int word13;
  int word14;
  char unknown_3c[0x04];
  int word16;
  int word17;
  int word18;
  int word19;
  int word20;
  char unknown_54[0x54];
  int word42;
  int word43;
  int word44;
  int word45;
  char unknown_b8[0x04];
  int word47;
  int word48;
  char unknown_c4[0x0c];
} MuzzleLightRecord;
void muzzle_light_template(int word8, float word10, float word12);
extern MuzzleLightRecord muzzle_light_record;
extern float rumble_strength_scale;
extern float rumble_duration_base;
extern float rumble_duration_cap;
extern float rumble_duration_scale;
extern int weapon_loop_sound;
extern int scope_view_active;
extern unsigned char impact_colour_a[4];
extern unsigned char impact_colour_b[4];
extern Weapon *reticle_weapon;
extern Actor *reticle_target;
extern unsigned int reticle_tick;
extern RwV3d hud_reticle_position;
void hud_reticle_set(float closed, float f13, RwV3d *position);
int weapon_muzzle_position(Weapon *weapon, RwV3d *out);
int weapon_trace(Actor *shooter, RwV3d *from, RwV3d *to, int *actor_hit, RwV3d *actor_point, RwV3d *point, int flag, int flag2);
void weapon_play_impact(RwV3d *position, int sound);
void weapon_play_impact_variant(Actor *actor, int sound);
void weapon_recharge(void *data);
void rumble_large(int pad, int strength, float seconds, float f13);
typedef struct WaveRow
{
  RwV3d v;
  float pad;
} WaveRow;
extern WaveRow wave_rows[3];
void weapon_aim_trace(void *data);
typedef struct AimRecord
{
  RwV3d from;
  char unknown_0c[0x04];
  RwV3d direction;
  char unknown_1c[0x14];
  RwV3d point;
  char unknown_3c[0x04];
  RwV3d normal;
  char unknown_4c[0x04];
  float distance;
  Actor *target;
} AimRecord;
int aim_trace_find_actor(void *camera, int a1, int a2, Actor **actor_out, RwV3d *point, int a5);
void weapon_alert_noise(Weapon *weapon, float radius);
void weapon_area_fire(Weapon *weapon, int alt, Actor *holder);
void weapon_eject_shell(Weapon *weapon);
void weapon_contact(void);
void weapon_empty_click(Weapon *weapon);
void weapon_fire_feedback(Weapon *weapon, int rumble, int alt);
void weapon_fire_shot(Weapon *weapon, void *a1, void *a2, void *a3, int a4);
void weapon_lock_on(Weapon *weapon, Actor *hit, int a2, RwV3d *point, int a4);
void weapon_lock_reticle(Weapon *weapon);
void weapon_muzzle_fx(Weapon *weapon, int alt);
void weapon_play_reload_sound(Weapon *weapon);
int weapon_ready(Weapon *weapon);
void weapon_shot_trail(Weapon *weapon, RwV3d *normal, RwV3d *from, RwV3d *point);
void weapon_spend_rounds(Weapon *weapon);
Actor *weapon_throw(Weapon *weapon);
void weapon_world_impact(Weapon *weapon, RwV3d *position, RwV3d *normal, int kind);
void weapon_draw_hook(Weapon *weapon);
int actor_is_weapon(void *actor);
Actor *weapon_spawn_projectile(Weapon *w, Actor *target, RwV3d *position, RwV3d *dir, AmmoRecord *tmpl);
typedef struct MuzzleFlashRecord
{
  char unknown_00[0x14];
  Weapon *weapon;
  Actor *linked;
  float timer;
} MuzzleFlashRecord;
void muzzle_flash_update(Actor *actor);
void lock_marker_set(Actor *actor, unsigned char *colour, int add, float radius, float turn);
typedef struct Attach
{
  unsigned int flags;
  int joint;
  int depth;
  Actor *child;
  Actor *parent;
  char unknown_14[0x0c];
  RwMatrix world;
  RwMatrix parent_matrix;
  int in_use;
} Attach;
Attach *attach_pool_alloc(void);
void actor_list_push(ActorList *list, Actor *actor);
void actor_list_unlink(ActorList *list, Actor *actor);
int actor_joint_world_matrix(Actor *actor, int joint, RwMatrix *out);
int anim_has_joint(AnimState *anim, int joint);
void attach_matrix(Attach *attach);
void attach_world_matrix(Attach *attach);
void attach_world_position(Attach *attach);
RwMatrix *path_point_position(void *attach);
void attach_create(Actor *parent, Actor *child, int mode, int joint);
void attach_release(Actor *parent, Actor *child);
inline static void attach_transform(RwV3d *out, RwV3d *c, RwMatrix *p, int point)
{
  out->x = ((c->x * p->right.x) + (c->y * p->up.x)) + (c->z * p->at.x);
  out->y = ((c->x * p->right.y) + (c->y * p->up.y)) + (c->z * p->at.y);
  out->z = ((c->x * p->right.z) + (c->y * p->up.z)) + (c->z * p->at.z);
  if (point)
  {
    out->x = out->x + p->pos.x;
    out->y = out->y + p->pos.y;
    out->z = out->z + p->pos.z;
  }
}

typedef struct CameraWords
{
  char unknown_00[0x04];
  int forced_section;
  char unknown_08[0x04];
  int class_id;
  char unknown_10[0x04];
  int flag_a;
  int flag_b;
  int flag_out;
  int state;
  float far_distance;
  float view_window;
  int spline;
  float distance;
  float eye_height;
  float look_height;
  unsigned int fog_colour;
  float fog_far;
  float fog_near;
  float activate_range;
  int target_decl;
  int lock_decl;
  float blend;
  int has_start;
  int shake_enabled;
  int cinematic;
  int look_mode;
  int follow_mode;
  int stick_decl;
  int stick_spline;
  int joint;
  float joint_offset_y;
  float joint_offset_x;
  int hud_flag;
  int word33;
  int fog_zone;
  float fog_zone_far;
  float fog_zone_near;
  float fog_end_far;
  float fog_end_near;
  unsigned int fog_end_colour;
  float free_look_factor;
  int word41;
  float word42;
  float walk_time;
  int word44;
  float blend_used;
  RwV3d start_pos;
  float spline_angle;
} CameraWords;
typedef struct CameraActor
{
  Actor actor;
  char unknown_pad[0x168 - (sizeof(Actor))];
  CameraWords words;
} CameraActor;
extern CameraActor *scene_camera_current;
extern CameraActor *scene_camera_release;
extern float camera_follow_eased;
extern int camera_free_look_state;
extern int pad_analog_mode;
extern unsigned int pad_buttons;
extern float pad_right_stick[2];
void camera_setup(CameraActor *camera);
void camera_update(CameraActor *camera);
void camera_activate(CameraActor *camera);
void camera_track(CameraActor *camera);
void camera_apply(CameraActor *camera, RwV3d *look, RwMatrix *matrix, int lag);
void camera_reselect(void);
int camera_set_focus_actor(Actor *actor);
int camera_follow_probe(RwV3d *look, RwV3d *eye, RwV3d *out, RwV3d *clear);
Actor *camera_follow_target(void);
Actor *actor_segment_query(float limit, Actor *ignore, RwV3d *p0, RwV3d *p1, RwV3d *out, unsigned int mode);
int actor_matrix_look_along(RwMatrix *m, RwV3d *forward, RwV3d *up);
inline static void camera_vu0_normalize(RwV3d *v)
{
  float t[4] __attribute__((aligned(16)));
  t[0] = v->x;
  t[1] = v->y;
  t[2] = v->z;
  t[3] = 0.0f;
  asm __volatile__("lqc2 $vf5, %0\n\tvmul.xyz $vf4, $vf5, $vf5\n\tvaddy.x $vf4, $vf4, $vf4\n\tvaddz.x $vf4, $vf4, $vf4\n\tvrsqrt Q, $vf0w, $vf4x\n\tvwaitq\n\tvmulq.xyz $vf5, $vf5, Q\n\tvnop\n\tsqc2 $vf5, %0\n\t" : "+m"(t));
  v->x = t[0];
  v->y = t[1];
  v->z = t[2];
}

float actor_distance_xz(Actor *a, Actor *b);
void actor_point_ahead(RwV3d *out, Actor *actor, float distance);
void camera_jitter(float scale, int range);
extern CameraActor *camera_queued_current;
extern CameraActor *camera_queued_release;
extern int camera_swap_pending;
extern CameraActor *camera_swap_target;
extern int camera_jitter_frames;
void cinematic_mode_set(int mode);
int cinematic_mode_get(void);
int line_of_sight(Actor *from, Actor *to, int a2, int a3);
int actor_can_target(float max_distance, Actor *self, Actor *target, float *distance, unsigned int flags);
int actor_point_in_facing_cone(float angle, Actor *viewer, RwV3d *point, int *behind);
Actor *actor_find_target(Actor *self, int cls, Actor *prefer, int flag, float angle, float range);
int actor_in_view_cone(float angle, Actor *viewer, Actor *target, int *behind);
typedef struct Camera
{
  RwV3d eye;
  char unknown_0c[0x04];
  RwV3d target;
  char unknown_1c[0x10];
  float eye_offset_distance;
  float word_30;
  float fov;
  int word_38;
  char unknown_3c[0x44];
  float view[4][4];
  int section;
  char unknown_c4[0x04];
  int placed;
  char unknown_cc[0x04];
  float shake_amplitude;
  float shake_period;
  float shake_decay;
  float shake_duration;
  float shake_step;
  int shake_enabled;
} Camera;
extern void *game_view;
extern Camera game_camera;
void camera_create_view(Camera *camera);
void camera_update_eye_offset(Camera *camera);
Camera *camera_reset_menu(Camera *camera);
void camera_set_view_rows(Camera *camera, RwMatrix *m);
int camera_place_at(Camera *camera, float x, float y, float z);
int camera_place_at_point(Camera *camera, RwV3d *point);
void camera_look_at(Camera *camera, RwV3d *target);
int camera_section(Camera *camera);
float camera_fov(Camera *camera);
RwV3d *camera_position(RwV3d *out, Camera *camera);
extern float game_near_plane;
extern float game_far_plane;
RwV3d *camera_forward_vector(RwV3d *out, Camera *camera);
RwV3d *camera_up_vector(RwV3d *out, Camera *camera);
void world_section_at(Camera *camera);
void camera_set_section(Camera *camera, int section);
void camera_shake(Camera *camera, float amplitude, float period, float decay, float duration);
void camera_shake_apply(Camera *camera);
typedef struct WindowRect
{
  int x;
  int y;
  int width;
  int height;
} WindowRect;
void camera_set_view_window(Camera *camera, WindowRect *rect, float fov_x, float fov_y, float aspect);
Camera *view_copy(Camera *dst, Camera *src);
void camera_store_follow_target(Actor *actor);
void camera_reset(Camera *camera);
void game_camera_static_init(void);
void camera_update_view_matrix(Camera *camera);
void view_begin_update(void);
void view_end_update(void);
void view_clear_depth(void);
int camera_sphere_visible(Camera *camera, RwV3d *centre, int scale, float radius);
extern int name_plugin_offset;
extern int fx_material_plugin_offset;
typedef struct FxMaterialData
{
  int word;
  unsigned char colour[4];
} FxMaterialData;
void *fx_material_plugin_data(void *material);
void *fx_material_plugin_ctor(void *material);
int fx_material_plugin_register(void);
void *fx_pipeline_create(void);
int RpAtomicRegisterPlugin(int size, int plugin_id, void *constructor, void *destructor, void *copy);
void *fx_material_plugin_dtor(void *material);
void *fx_pipeline_build(void *locked);
extern void *fx_material_node_pipeline;
extern void *fx_built_pipeline;
extern void *fx_vu_code_array[32];
int fx_mat_bridge(void *instance);
typedef struct RxPipelineHeader
{
  char unknown_00[0x2c];
  int flags_a;
  int flags_b;
} RxPipelineHeader;
extern void *fx_skinned_vu_code_array[32];
extern void *fx_static_vu_code_array[32];
struct ModelInstance;
int fx_pipeline_node_instance(struct ModelInstance *instance, RwMatrix **matrix_out);
int fx_pipeline_node_fill_vertices_and_weights(struct ModelInstance *instance, RwMatrix **matrix_out);
int fx_pipeline_node_render(void *instance);
int RpSkinGetNumBones(void *skin);
float *rw_skin_compute_bone_matrices(void *atomic, void *skin);
void *RwMatrixOrthoNormalize(RwMatrix *dst, RwMatrix *src);
void rwsky_dma_register_buffer(void *buffer);
extern int draw_state_a;
extern int draw_alpha_flag;
extern unsigned long long draw_state_bits;
extern unsigned int draw_gs_quad[4];
extern unsigned long long draw_regs_a;
extern unsigned long long draw_regs_b;
extern unsigned long long draw_regs_c;
extern int draw_dma_ref;
extern void *draw_last_raster;
extern unsigned long long draw_frame_word;
extern unsigned long long draw_zbuf_word;
extern unsigned long long draw_offset_word;
extern int draw_colour_flag;
extern unsigned long long draw_colour_word_a;
extern unsigned long long draw_colour_word_b;
void *fx_skinned_render_node_create(void);
void *fx_skinned_instance_node_create(void *inner);
void *fx_skinned_pipeline_build(void);
int fx_pipelines_create(void);
int fx_pipelines_destroy(void);
void *fx_material_attach_pipeline(void *material, FxMaterialData *data);
void *fx_material_attach_skinned_pipeline(void *material, FxMaterialData *data);
void fx_material_set_alpha_value(void *material, float alpha);
void fx_material_set_colour(void *material, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha);
typedef struct RwBBox
{
  RwV3d sup;
  RwV3d inf;
} RwBBox;
typedef struct RpGeometry
{
  char unknown_00[0x08];
  unsigned int flags;
  unsigned short lock_flags;
  char unknown_0e[0x0a];
  int morph_count;
  char unknown_1c[0x04];
  unsigned char ***materials;
  char unknown_24[0x3c];
  struct MeshHeader *mesh;
} RpGeometry;
typedef struct RpAtomic
{
  unsigned char type;
  unsigned char sub_type;
  unsigned char flags;
  unsigned char private_flags;
  void *frame;
  char unknown_08[0x04];
  void *unpacked_vertices;
  char unknown_10[0x08];
  RpGeometry *geometry;
  char unknown_1c[0x2c];
  void (*render)(void *atomic);
  unsigned int instance_flags;
  short instance_a;
  short instance_b;
  char unknown_54[0x04];
  float scale_a;
  float scale_b;
  char unknown_60[0x0c];
  void *pipeline;
} RpAtomic;
typedef struct MeshHeader
{
  unsigned int flags;
  unsigned short count;
  unsigned short word6;
  char unknown_08[0x04];
  int record_offset;
} MeshHeader;
typedef struct FrameAnim
{
  char unknown_00[0x04];
  float duration;
  float time;
} FrameAnim;
typedef struct RwVideoMode
{
  int width;
  int height;
  int depth;
  int flags;
  int refresh_rate;
  int format;
} RwVideoMode;
typedef struct RwRaster
{
  char unknown_00[0x0c];
  int width;
  int height;
} RwRaster;
typedef struct RwV2d
{
  float x;
  float y;
} RwV2d;
typedef struct RwSphere
{
  RwV3d center;
  float radius;
} RwSphere;
RwMatrix *RwFrameGetLTM(void *frame);
RwMatrix *RwMatrixUpdate(RwMatrix *m);
void *RwFrameTransform(void *frame, RwMatrix *m, int combine);
void *RwFrameLoadIdentity(void *frame);
void *RpGeometryLock(void *geometry, int mode);
void *RpGeometryUnlock(void *geometry);
int rw_frame_get_root_dirty_flags(void *frame);
void RpGeometryDestroy(void *geometry);
void RpMaterialDestroy(void *material);
void *RpMaterialCreate(void);
void *RpGeometryCreate(int vertex_count, int triangle_count, unsigned int flags);
void *RpGeometryTriangleSetVertexIndices(void *geometry, void *triangle, unsigned int a, unsigned int b, unsigned int c);
void *RpGeometryTriangleSetMaterial(void *geometry, void *triangle, void *material);
void *rw_vertices_bounding_sphere(void *morph_target, void *sphere);
void *RpClumpCreate(void);
void *RpAtomicCreate(void);
void RpAtomicSetFrame(void *atomic, void *frame);
void RpAtomicSetGeometry(void *atomic, void *geometry, int flags);
void *RpClumpAddAtomic(void *clump, void *atomic);
void *RpMaterialSetTexture(void *material, void *texture);
void *RpGeometryForAllMaterials(void *geometry, void *callback, void *data);
void *RwV3dTransformPoints(RwV3d *out, RwV3d *in, int count, void *matrix);
RwBBox *RwBBoxInitialize(RwBBox *box, RwV3d *point);
RwBBox *RwBBoxAddPoint(RwBBox *box, RwV3d *point);
void RpWorldForAllMaterials(void *world, void *callback, void *data);
void rw_sky2_sector_add_light_to_vu_buffer(void *light, RwMatrix *inverse, float scale, float inverse_scale, void *sphere);
void RpClumpForAllAtomics(void *clump, void *callback, void *data);
void *RpClumpStreamRead(void *stream);
void *RpClumpClone(void *clump);
void RtAnimAnimationDestroy(void *animation);
void *RtAnimAnimationCreate(int scheme, int count, int flags, float duration);
void *RpClumpDestroy(void *clump);
void *RwStreamOpen(int type, int access, void *data);
int RwStreamClose(void *stream, void *data);
int RwStreamFindChunk(void *stream, int type, int *length, int *version);
void *RtAnimAnimationStreamRead(void *stream);
void *RpWorldAddClump(void *world, void *clump);
void *RpWorldRemoveClump(void *world, void *clump);
void *RpWorldForAllClumps(void *world, void *(*callback)(void *clump, void *data), void *data);
void *RpSkinGeometryGetSkin(void *geometry);
void *rw_skin_atomic_set_pipeline_wrapper(void *atomic, int a1);
void *rw_frame_hanim_hierarchy(void *frame);
void *RpGeometryGetUserDataArray(void *frame, int index);
void RpHAnimHierarchyUpdateMatrices(void *hierarchy);
int RpUserDataArrayGetNumElements(void *array);
void RtQuatConvertFromMatrix(float *quat, void *matrix);
void RtQuatRotate(float *quat, float *axis, float angle, int combine);
int RwBBoxContainsPoint(void *box, RwV3d *point);
void RwCameraSetFarClipPlane(void *camera, float distance);
void RwCameraSetNearClipPlane(void *camera, float distance);
int RwEngineGetCurrentVideoMode(void);
void RwEngineGetVideoModeInfo(RwVideoMode *info, int mode);
void RwCameraSetViewWindow(void *camera, RwV2d *window);
void *RwFrameForAllChildren(void *frame, void *callback, void *data);
int rw_userdata_count_arrays_with_data(void *frame);
const char *rw_userdata_array_get_word(void *array, int index);
int rw_frameanim_frame_get_id(void *frame);
const char *rw_frameanim_get_name(void *frame);
const char *rw_frameanim_track_get_name(void *obj);
int rw_frameanim_start_named(void *clump, const char *name, float time, int loop, int a3);
void rw_frameanim_stop_named(void *obj, const char *name);
void rw_frameanim_update_clump(void *clump, float dt);
void rw_frameanim_for_each_animation(void *clump, void *callback, void *data);
void rw_frameanim_frame_for_each_track(void *frame, void *callback, void *data);
void rw_frameanim_attach_animation(void *target, const char *name, void *callback, void *data);
void rw_frameanim_detach_animation(void *obj, const char *name);
void *rw_frameanim_frame_find_rotation_track(void *frame, const char *name);
void *rw_frameanim_frame_find_translation_track(void *frame, const char *name);
void rw_frameanim_track_set_rotation_key(void *track, int index, void *quat);
void *rw_frameanim_track_get_rotation_key(void *track, int index);
void rw_frameanim_track_set_translation_key(void *track, int index, void *position);
void *rw_frameanim_track_get_translation_key(void *track, int index);
void RwFrameForAllObjects(void *frame, void *callback, void *data);
void RwMatrixInvert(RwMatrix *inverse, RwMatrix *matrix);
void RwMatrixMultiply(RwMatrix *dst, void *a, void *b);
void RwV3dTransformVectors(RwV3d *out, RwV3d *in, int count, RwMatrix *matrix);
typedef struct PipelineStash
{
  unsigned short count;
  char unknown_02[0x02];
  void *vertices;
  int stride;
  int unknown_0c;
  RwMatrix *matrix;
  unsigned int index_count;
  char unknown_18[0x14];
  void *pipeline;
  int primitive;
  int unknown_34;
  unsigned int count_38;
} PipelineStash;
int RwRenderStateGet(int state, void *value);
int RwRenderStateSet(int state, int value);
extern void *capture_camera;
extern void *capture_raster;
int capture_create(int a0, int a1, int a2);
void capture_destroy(void);
void capture_begin(void *camera);
void capture_end(void);
void capture_copy_framebuffer(void *raster, void *frame_raster);
typedef struct DrawGsState
{
  char unknown_00[0x60];
  unsigned long long tex_state_a;
  char unknown_68[0x18];
  unsigned short offset_x_a;
  char unknown_82[0x02];
  unsigned short offset_y_a;
  char unknown_86[0x14a];
  unsigned long long tex_state_b;
  char unknown_1d8[0x18];
  unsigned short offset_x_b;
  char unknown_1f2[0x02];
  unsigned short offset_y_b;
} DrawGsState;
extern DrawGsState draw_gs_state;
typedef struct RpWorld
{
  char unknown_00[0x50];
  RwBBox bounding_box;
} RpWorld;
void *RpWorldForAllWorldSectors(void *world, void *callback, void *data);
void *RpWorldSectorForAllMeshes(void *sector, void *callback, void *data);
void *RpWorldRender(void *world);
void *RwCameraCreate(void);
void *RwCameraDestroy(void *camera);
void *RpAtomicInstance(void *atomic);
void *RwRasterDestroy(void *raster);
typedef struct RwImage
{
  char unknown_00[0x10];
  int stride;
  unsigned char *pixels;
  unsigned char *palette;
} RwImage;
RwImage *RwImageCreate(int width, int height, int depth);
void *RwImageDestroy(RwImage *image);
void *RwRasterSetFromImage(void *raster, RwImage *image);
void *RwRasterLockPalette(void *raster, int mode);
void *RwRasterUnlockPalette(void *raster);
int capture_get_raster(void);
int RwIm2DRenderIndexedPrimitive(int primitive, void *vertices, int count, void *indices, int index_count);
typedef struct RwIm2DVertex
{
  float x;
  float y;
  float z;
  float unknown_0c;
  float u;
  float v;
  float rhw;
  float unknown_1c;
  float colour[4];
  char unknown_30[0x10];
} RwIm2DVertex;
int RwIm2DRenderPrimitive(int primitive, void *vertices, int count);
int RwIm2DRenderLine(void *vertices, int count, int first, int second);
float RwIm2DGetFarScreenZ(void);
float RwIm2DGetNearScreenZ(void);
int RwCameraBeginUpdate(void *camera);
void *RwCameraEndUpdate(void *camera);
void *RwCameraShowRaster(void *camera, void *dev, unsigned int flags);
void *RwCameraClear(void *camera, void *colour, int flags);
int RwCameraFrustumTestSphere(void *camera, RwSphere *sphere);
void *RwFrameUpdateObjects(void *frame);
void *RpClumpRender(void *clump);
RwMatrix *RwMatrixTranslate(RwMatrix *m, RwV3d *translation, int combine);
RwMatrix *RwMatrixCreate(void);
RwMatrix *RwMatrixRotate(RwMatrix *m, RwV3d *axis, float degrees, int combine);
int RwMatrixDestroy(RwMatrix *m);
PipelineStash *rw_im3d_get_stash(void);
int RxPipelineExecute(void *pipeline, void *data, int flags);
extern int true_ts_clipper;
extern int true_tl_clipper;
void rwsky_select_true_tl_clipper(int selected);
int rwsky_get_true_tl_clipper(void);
int rwsky_get_true_ts_clipper(void);
void rwsky_select_true_ts_clipper(int selected);
void *rwsky_dma_open_packet(unsigned int flags, int offset);
void rw_sky2_texcache_select_raster(void *raster, int a1);
void rw_sky2_texcache_ensure_resident(void *texture);
void rw_sky2_raster_set_tex_words(void *raster, unsigned int word_0, unsigned int word_1);
void rw_sky2_texcache_upload_image(int a0, int a1, void *image, int a3, int a4, int a5, int a6, int a7);
void rw_sky2_raster_get_tex_words(void *raster, unsigned int *word_0, unsigned int *word_1);
void rwsky_dma_reclaim_completed(void);
void rwsky_dma_wait_frame_pacing(void);
int RwFrameSyncDirty(void);
typedef struct RwFrame
{
  char unknown_00[0x10];
  RwMatrix modelling;
  RwMatrix ltm;
} RwFrame;
typedef struct RwCamera
{
  char unknown_00[0x04];
  RwFrame *frame;
  char unknown_08[0x18];
  RwMatrix view_matrix;
  void *raster;
  char unknown_64[0x04];
  float view_window_x;
  float view_window_y;
  char unknown_70[0x10];
  float near_plane;
  float far_plane;
} RwCamera;
typedef struct RwRGBAReal
{
  float red;
  float green;
  float blue;
  float alpha;
} RwRGBAReal;
typedef struct RwRGBA
{
  unsigned char red;
  unsigned char green;
  unsigned char blue;
  unsigned char alpha;
} RwRGBA;
RwRGBA colour_modulate_rgba(RwRGBA colour, RwRGBA tint);
typedef struct RwBBoxBounds
{
  RwV3d sup;
  RwV3d inf;
} RwBBoxBounds;
void *RwRasterCreate(int width, int height, int depth, int type);
void *RwRasterSubRaster(void *sub, void *raster, void *rect);
void *RwCameraSetViewOffset(void *camera, RwV2d *offset);
void *RwCameraSetProjection(void *camera, int projection);
void *RpWorldCreate(RwBBoxBounds *bounds);
void *RpWorldAddCamera(void *world, void *camera);
void *RpWorldRemoveCamera(void *world, void *camera);
int RpWorldDestroy(void *world);
void rw_sky2_texcache_lock_raster(void *raster, int a1);
void *RpGeometryForAllMeshes(void *geometry, void *callback, void *data);
typedef struct Im3DVertex
{
  RwV3d position;
  unsigned char colour[4];
  RwV3d normal;
  float u;
  float v;
} Im3DVertex;
void *rw_im3d_transform(Im3DVertex *vertices, int count, void *matrix, int flags);
int rw_im3d_render_lines(int primitive, short *indices, int count);
int RwIm3DEnd(void);
int RwIm3DRenderPrimitive(int primitive);
void *RwIm3DSetRenderPipeline(void *pipeline, int type);
void *rwsky_get_default_pipeline_for_type(int type);
typedef struct FxIm3dRaster
{
  int texture;
  char unknown_04[0x54];
  int state_58;
  int state_5c;
} FxIm3dRaster;
typedef struct FxIm3dSource
{
  FxIm3dRaster *raster;
  RwRGBA colour;
} FxIm3dSource;
extern Im3DVertex fx_im3d_vertices[] __attribute__((section(".data")));
extern int fx_im3d_vertex_count;
extern FxIm3dSource *fx_im3d_source;
void fx_im3d_flush(void);
typedef struct RwRasterInfo
{
  char unknown_00[0x0c];
  int width;
  int height;
  char unknown_14[0x04];
  int stride;
  char unknown_1c[0x07];
  unsigned char format_high;
} RwRasterInfo;
unsigned char *RwRasterLock(void *raster, int level, int mode);
void *RwRasterUnlock(void *raster);
void RxPipelineDestroy(void *pipeline);
typedef struct RxNodeDefinition
{
  const char *name;
} RxNodeDefinition;
void *RxPipelineCreate(void);
void *RxPipelineLock(void *pipeline);
RxNodeDefinition *RxNodeDefinitionGetPS2All(void);
RxNodeDefinition *rw_ps2all_get_allmat_csl_name(void);
void *RxLockedPipeAddFragment(void *locked, int position, RxNodeDefinition *definition, int end);
void *RxPipelineFindNodeByName(void *pipeline, const char *name, int a2, int a3);
void *RxLockedPipeUnlock(void *locked);
void RxPipelineNodePS2AllSetCallBack(void *node, int which, void *callback);
void rwsky_ps2_all_set_inner_pipeline(void *node, void *inner);
void rw_sky2_pipeline_node_begin_instance(void);
typedef struct Ps2ClusterDef
{
  const char *name;
  int unknown_04;
  unsigned int flags;
  void *unknown_0c;
} Ps2ClusterDef;
extern Ps2ClusterDef rw_ps2_cluster_rgba;
extern Ps2ClusterDef rw_ps2_cluster_user1;
extern Ps2ClusterDef rw_ps2_cluster_user2;
extern Ps2ClusterDef rw_ps2_cluster_user3;
extern Ps2ClusterDef rw_ps2_cluster_user4;
extern Ps2ClusterDef rw_ps2_cluster_xyz;
extern Ps2ClusterDef rw_ps2_cluster_uv;
extern Ps2ClusterDef rw_ps2_cluster_normal;
RxNodeDefinition *RxNodeDefinitionGetPS2Manager(int a0);
void rwsky_ps2_manager_set_vu1_code_array(void *node, Ps2ClusterDef *code, int slot);
void RxPipelineNodePS2ManagerSetVUBufferSizes(void *node, int a1, int a2, int a3);
void rwsky_ps2_manager_set_private_word0(void *node, int value);
void rw_sky2_pipeline_set_private_value_0x318(void *node, void *value);
void rwsky_ps2_manager_set_private_word1(void *node, void *value);
void rw_sky2_alloc_instance_data(void);
void rw_sky2_fill_mesh_vertex_packets_dispatch(void);
void rw_sky2_world_sector_cull_and_setup(void);
void rw_sky2_node_callback_2(void);
void RxPipelineNodePS2AllMatGenerateCluster(void *node, Ps2ClusterDef *cluster, int slot);
void rw_ps2all_mat_set_triangle_vu_buffer_sizes(void *node, int a1, int a2, int a3);
void *rw_ps2all_mat_set_pipeline_id(void *node, int id);
void rw_ps2all_mat_set_vu_code_array(void *node, void **code, int count);
void RxPipelineNodePS2AllMatSetCallBack(void *node, int which, void *callback);
void rw_sky2_split_mesh_begin(void);
void rw_sky2_alloc_pipeline_node_instance(void);
void rw_sky2_split_mesh_next_chunk(void);
void rw_sky2_node_callback_7(void);
RwV3d *RwV3dNormalize(RwV3d *out, RwV3d *in);
void *rw_material_list_get_material(void *list, int index);
int RwStreamRead(void *stream, void *buffer, int size);
int rw_stream_read_words_swapped(void *stream, void *buffer, int size);
int rw_stream_read_data_checked(void *stream, void *buffer, int size);
int rw_stream_read_raw_checked(void *stream, void *buffer, int size);
int rw_stream_write_words_swapped(void *stream, void *buffer, int size);
int rw_stream_write_data(void *stream, void *buffer, int size);
int rw_stream_write_raw(void *stream, void *buffer, int size);
void *RpWorldStreamRead(void *stream);
void *rw_world_calculate_bounding_box(void *world, RwBBox *box);
extern void *anim_end_callback_target;
extern int anim_end_callback_set;
extern int anim_find_done;
extern void *anim_find_current;
extern const char *anim_frame_names[16];
extern const char anim_atomic_tag[4];
extern int (*rw_string_compare)(const char *a, const char *b);
extern const char anim_upper_track_name[];
typedef struct LipSync
{
  unsigned char *levels;
  unsigned int step;
  unsigned int length;
  int handle;
  char unknown_10[0x08];
  float scale;
} LipSync;
typedef struct LipRecord
{
  unsigned char *levels;
  char unknown_04[0x04];
  int line;
  char unknown_0c[0x14];
  unsigned int length;
  char unknown_24[0x18];
} LipRecord;
extern LipRecord *lip_records;
extern int lip_record_count;
int voice_lip_data(int line, int handle, LipSync *out);
typedef struct FrameSearch
{
  int id;
} FrameSearch;
typedef struct PoseKeysInfo
{
  const char *from;
  const char *to;
  void *root_frame;
} PoseKeysInfo;
void *anim_frame_pose_to_keys_cb(void *frame, PoseKeysInfo *info);
void *anim_find_frame_cb(void *frame, FrameSearch *info);
RpAtomic *anim_find_atomic_by_tag_cb(RpAtomic *atomic, const unsigned char *tag);
void *anim_clip_end_cb(void *obj, void *frame, AnimState *anim, float time);
void *anim_frame_detach_named_cb(void *frame, void *unused, void *obj);
void *anim_set_end_callback(void *obj, AnimState *anim);
void *anim_set_end_callbacks_frame(void *frame, void *anim);
void anim_lip_sync(AnimState *anim, LipSync *lip);
void *anim_frame_stop_named_cb(void *obj, void *flag, void *target);
void anim_frames_pose_to_keys(void *clump, const char *from, const char *to, void *root_frame);
typedef struct Player
{
  Actor actor;
  char unknown_pad[0x168 - (sizeof(Actor))];
  char unknown_168[0x14];
  int saved_17c;
  unsigned int saved_180;
  unsigned int saved_184;
  char unknown_188[0x04];
  int path_state;
  int saved_190;
  unsigned int sight_near;
  unsigned int sight_far;
  unsigned int hit_colour;
  char unknown_1a0[0x04];
  float field_1a4;
  char unknown_1a8[0x0c];
  void *script;
  int script_count;
  int script_cursor;
  unsigned int script_flags;
  char unknown_1c4[0x04];
  float drain_gauge;
  char unknown_1cc[0x04];
  float step_radius;
  int weapon_type;
  Actor *follow_actor;
  Weapon *weapon;
  Actor *listener;
  Actor *item;
  float ladder_timer;
  int wait_trigger;
  unsigned int wait_flags;
  int saved_1f4;
  int last_hit_type;
  char unknown_1fc[0x08];
  int voice_over;
  int armed;
  int upper_request;
  int field_210;
  char unknown_214[0x10];
  int saved_224;
  unsigned int saved_228;
  char unknown_22c[0x04];
  int armour_sound;
  char unknown_234[0x34];
  unsigned short *stats;
  short health;
  char unknown_26e[0x02];
  int state;
  int state_return;
  char unknown_278[0x04];
  Actor *target;
  char unknown_280[0x10];
  void *path_node_prev;
  int path_node;
} Player;
typedef struct WeaponEnableRow
{
  int primary;
  int alternate;
  int unknown_08;
} WeaponEnableRow;
extern WeaponEnableRow weapon_enabled[20];
extern LipSync talk_lip;
extern float talk_scale;
extern Actor *talk_owner;
extern Actor *talk_next;
extern int talk_next_tick;
extern int player_last_heal;
extern int player_last_ammo;
extern int player_switch_lock;
extern int player_run_disabled;
extern int player_alt_fire;
extern int player_down_flag;
extern int player_down_clips[2];
extern int player_dodge_timer;
extern int player_hit_side_clips[4];
extern int player_talk_clips[6];
extern char player_grip_table[];
float player_stick_magnitude(void);
float player_move_speed(Player *p);
int player_clip_armed(Player *p, int clip, int armed_clip);
int player_walk_clip(Player *p);
int player_walk_back_clip(Player *p);
int player_run_clip(Player *p);
int player_pose_clip(Player *p);
int player_start_weapon_draw_or_stow(Player *p, int state, int check_pistol);
void player_weapon_hold(Player *p);
int player_posed_state_clip(int state);
void player_end_state(Player *p, int state);
void player_upper_update(Player *p);
int player_reload(Player *p);
int player_reload_pending(Player *p);
void player_weapon_attach(Player *p, Weapon *weapon);
int player_cycle_weapon(Player *p, int backwards, int type);
Weapon *player_add_inventory_item(Player *p, Weapon *item);
int player_hit_clip(Player *p, Actor *from, int *side, int *flag);
int player_start_clip_unless_playing(Player *p, int a1, int a2);
int player_pick_talk_clip(Player *p);
int player_serialize(Player *p, int mode, char *buffer);
void player_start_aim_clip(Player *p);
int player_try_fire(Player *p, int alt_fire);
void player_weapon_grip_fallback(Weapon *weapon, void *a1, void *a2);
int actor_upper_event(Actor *actor);
int hit_side(RwV3d *pos, RwV3d *a, RwV3d *b, RwV3d *other_pos, int arg);
void matrix_copy_rows(void *frame, float *out);
extern float dodge_vector[3];
extern float lockon_move_vector[3];
extern float scope_forward[3];
extern int player_scope_pending_end;
extern int player_scope_view_flag;
extern int guided_projectile;
extern int player_aim_flag_730;
extern int player_aim_flag_774;
extern int player_fire_held;
extern int player_fire_held2;
extern int player_fine_move_enabled;
extern float lock_grace;
extern Actor *lock_last_target;
extern float lock_clear_clock;
extern int scope_camera_restored;
extern float default_view_window;
extern RwV3d scope_saved_eye;
extern float scope_saved_view[4][4];
void actor_place_oriented(Actor *actor, RwV3d *pos, RwV3d *forward, RwV3d *up);
void light_clear_shot_flag(void);
void actor_enable_gravity(Actor *actor);
void player_equip_weapon(Player *p, Weapon *weapon);
void actor_set_body_position(Actor *actor, RwV3d *to);
int player_scope_camera(float fov, int zoom, int a1);
int player_fire_shot(Player *p, int a1, RwV3d *segment, float range);
int player_lockon_move(Player *p, int flags);
int actor_turn(Player *p, int flags);
void actor_rotate_y(Actor *actor, int steps);
void player_fine_move(Player *p, int flags);
Actor *player_find_lock_target(Player *p, Actor *prefer, int mode, int flag);
int player_fire_button_state(void);
void player_scope_camera_end(void);
float heading_step_down(float from, float to, float rate);
float heading_step_up(float from, float to, float rate);
float fmodf(float x, float y);
float atan2f(float y, float x);
extern int player_dodge_direction;
typedef struct PlayerIdleVariant
{
  int clip;
  float chance;
  float gap;
  float last_start;
  int from_a;
  int from_b;
} PlayerIdleVariant;
extern PlayerIdleVariant player_idle_unarmed[1];
extern PlayerIdleVariant player_idle_armed[3];
extern PlayerIdleVariant player_idle_aiming[1];
extern int player_idle_frozen;
void player_choose_idle_clip(Player *p);
extern float player_cooldown;
extern float player_timer_764;
extern float player_stun_timer;
extern int talk_active __attribute__((section(".data")));
extern int talk_voice;
extern int breath_on __attribute__((section(".data")));
extern int breath_interval;
extern int breath_jitter;
extern int breath_next;
extern int sidestep_direction;
void player_ladder_step(Player *p);
void player_run_pending_actions(Player *p);
void player_state_machine(Player *p);
int player_quick_turn_clip(Player *p);
int player_turn_0d_clip(Player *p);
int player_turn_0e_clip(Player *p);
void actor_detach_stub(Actor *item);
void player_sidestep(Player *p, int direction, float speed);
int collision_player_probe(Player *p, float distance);
extern int player_fire_cycle_done;
extern int player_fire_started;
extern char weapon_disabled_texts[];
typedef struct PlayerCommand
{
  char unknown_00[0x0c];
  int state;
  int weapon_type;
  int actor_index;
  float radius;
  unsigned int count;
} PlayerCommand;
void player_change_state(Player *p, PlayerCommand *command);
extern float player_turn_heading;
void stick_set(int port, float x, float y);
extern int player_fire_flags;
extern int player_arm_toggle;
Actor *inventory_pick_health(void);
void player_dodge_step(Player *p);
int player_fire(Player *p, int flags);
void player_aim_input(Player *p, int flags);
extern float armour_flash_a;
extern float armour_flash_b;
extern float armour_flash_c;
extern float hit_rumble_scale;
extern float hit_rumble_seconds;
void player_on_hit(Player *p, Actor *attacker, int *hit, int *side);
void player_aim_and_fire(Player *p, int flags);
typedef struct GripRow
{
  RwV3d angles;
  float unknown_0c;
  RwV3d offset;
  float unknown_1c;
} GripRow;
void weapon_grip_table_init(void);
extern RwV3d scope_start_velocity;
extern RwMatrix scope_base_view;
RwV3d *camera_right_vector(RwV3d *out, Camera *camera);
void light_set_shot_flag(void);
void player_init_tuning_tables(void);
void player_init(Player *p);
void player_delete(Player *p);
void player_free(void);
void player_orient_to_direction(Actor *actor, RwV3d *direction, RwV3d *up);
extern RwV3d missile_start_velocity;
extern Weapon *item_table[40];
struct ItemAndWeaponTables
{
  Weapon *items[40];
  Weapon *weapons[20];
  int ammo_reserve[20];
};
extern char *item_templates;
extern unsigned short item_template_count;
Weapon *inventory_take(Weapon *item);
void inventory_clear(void);
Weapon *inventory_add_item(Weapon *item);
void inventory_remove(Weapon *item);
int inventory_is_storable(Actor *actor);
int item_class_for_type(int type);
Actor *item_spawn(int type);
void inventory_free_all(void);
int inventory_count(void);
int inventory_weapon_count(void);
Weapon *inventory_item_at(int slot);
Weapon *inventory_weapon_by_order(int order);
int inventory_item_slot(Weapon *item);
unsigned char inventory_index_of(Weapon *item);
void inventory_replace(Weapon *old_item, Weapon *new_item);
int inventory_load_item(Weapon **slot, char *buffer, int mode);
int inventory_load(char *buffer, int mode);
void inventory_release_anims(void);
void inventory_relink(void);
Weapon *inventory_find_item(int type);
Weapon *inventory_find_weapon(int type);
int inventory_find(int item);
int inventory_combines_with(Weapon *item, Weapon *weapon);
int inventory_recipe_matches(Weapon *first, Weapon *second);
extern Actor *decl_actors[];
typedef struct ActorFadeData
{
  char unknown_00[0x60];
  float fade_in;
  float cooldown;
} ActorFadeData;
void actor_integrate(Actor *actor);
void actor_tick_timers(Actor *actor);
void actor_tick(Actor *actor);
void actors_update_kind(int kind);
void actors_update_all(void);
void actor_anim_tick(Actor *actor);
void anim_tick(void);
void actor_query_state(Actor *actor, int *question);
int actor_attacked_by_type(Actor *actor, int type);
int persist_slot_query(Actor *actor, int kind);
ActorQuery *actor_query_around(ActorQuery *query, Actor *actor, float radius, float cone);
void actor_query_set_kind(ActorQuery *query, int kind);
void actor_query_set_field_24(ActorQuery *query, int value);
void triggers_send(Actor *sender, int message, int data, void *reply);
void nodes_mention_line(Actor *sender, int message, int data, void *reply);
int send_in_radius(Actor *source, int message, int data, int cone_units, void *reply, float radius);
int actor_send_in_radius(Actor *source, int message, int data, void *reply, float radius);
int use_broadcast(Actor *source, int message);
int send_to_kind(Actor *source, int message, int data, int kind, void *reply);
int send_to_kind_in_radius(Actor *source, int message, int data, int kind, void *reply, float radius);
int actor_send_to_nearby(Actor *source, int message, int data, int type, void *reply, float radius);
typedef struct SoundRecord
{
  char unknown_00[0x08];
  int id;
  char unknown_0c[0x14];
  unsigned short loop_frame;
  char unknown_22[0x12];
  unsigned int last_frame;
  void *track;
} SoundRecord;
typedef struct SoundTrack
{
  SoundRecord *record;
  void *owner;
  char unknown_08[0x08];
  RwV3d pos;
  char unknown_1c[0x04];
  int sound;
  unsigned short slot;
  unsigned short frame;
  float volume_change;
  float volume;
  unsigned int flags;
  char unknown_34[0x0c];
} SoundTrack;
extern SoundTrack sound_tracks[];
extern int sound_track_count;
extern int oneshot_handles[8];
void oneshot_prefetch(int id, int volume, int slot);
extern SoundRecord *sound_records;
extern int sound_record_count;
int voice_over_is_playing(int handle);
int sound_handle_status(int handle);
int sound_handle_stop(int handle);
int sound_handle_start(int handle);
int sound_descriptor_volume(void *descriptor, int user);
void sound_track_frame(void *owner, RwV3d *pos, int sound, void *track, int frame, int flag, float volume);
extern int script_skip_switch;
int world_surface_under_segment(RwV3d *from, RwV3d *to);
void clip_event_sound(int sound, int id, float volume);
int sound_slot_count(int slot);
void sound_duck_release(int slot);
extern int sound_serial;
int sound_descriptor_priority(void *track);
void sound_duck_apply(int slot);
void sound_stop_matching(int owner, int category, float seconds);
void sound_move_actor_voices(int handle, RwV3d *to);
int sound_actor_playing(int sound);
void voice_over_tick(void);
void sound_reap_finished(void);
typedef struct SoundListener
{
  RwV3d eye;
  float eye_w;
  RwV3d row0;
  unsigned int row0_w;
  RwV3d row1;
  unsigned int row1_w;
  RwV3d row2_negated;
  unsigned int row2_w;
} SoundListener;
void sound_listener_from_camera(void *camera, SoundListener *out);
void camera_rotation(void *camera, RwMatrix *out);
void camera_eye_position(RwV3d *out, void *camera);
int sound_owner_present(void *owner);
int level_sound_occluded(RwV3d *listener, RwV3d *source, float *volume);
struct Actor;
void actor_copy_position(struct Actor *actor, RwV3d *out);
typedef struct SoundVoice
{
  short pan_target[4];
  char unknown_08[0x08];
  short param_10;
  short param_12;
  short param_14;
  short param_16;
  float volume;
  float ramp_value;
  float ramp_to;
  float ramp_from;
  float occlusion_gain;
  float occlusion_to;
  float occlusion_from;
  unsigned short occlusion_total;
  short occlusion_left;
  short ramp_total;
  short ramp_left;
  short pitch;
  short pitch_base;
  float doppler_prev;
  float doppler_distance;
  signed char voice;
  signed char voice2;
  char unknown_4a[0x06];
  RwV3d position;
  float position_w;
  int user;
  unsigned short state;
  unsigned short flags;
  int saved_state;
  struct SoundVoice *next;
  struct SoundVoice *prev;
  int active;
  int stream;
  int unknown_7c_key;
  unsigned int bits_80;
  unsigned int bits_84;
  unsigned int bits_88;
  float pan;
  float pan_spread;
  float attenuation;
  int serial;
  unsigned int update_count;
  int surround_side;
  float surround_angle;
  char unknown_a8[0x08];
} SoundVoice;
typedef struct SoundSystem
{
  unsigned int flags;
  int soft_voices_free;
  int soft_voices_active;
  unsigned int master_fade_total;
  int master_fade_left;
  float master_fade_from;
  float master_volume;
  float master_fade_to;
  float volume_limit;
  char unknown_24[0x08];
  unsigned int stream_count;
  unsigned int occlusion_interval;
  unsigned short occlusion_fade;
  char unknown_36[0x02];
  unsigned int tick;
  int output_mode;
  char unknown_40[0x04];
  float doppler_scale;
  unsigned int default_range;
  unsigned int voice_count;
  char unknown_50[0x08];
  unsigned int stream_buffer_size;
  char unknown_5c[0x10];
  int iop_status;
} SoundSystem;
extern SoundSystem sound_system __attribute__((section(".data")));
extern int sound_iop_status;
extern SoundVoice *sound_voices;
typedef struct SoundStream
{
  char unknown_00[0x12];
  unsigned char byte_12;
  char unknown_13[0x0d];
  unsigned int flags;
  int channel;
  int channel2;
  unsigned int buffer_base;
  char unknown_30[0x08];
} SoundStream;
extern SoundStream *sound_streams;
inline static SoundVoice *sound_voice_of_handle(int handle)
{
  unsigned int index = handle & 0xffff;
  SoundVoice *v;
  if ((sound_system.voice_count * 176) < index)
    return 0;
  v = sound_voices + index;
  if (v == 0)
    return 0;
  if (v->serial != ((int) (((unsigned int) handle) >> 16)))
    return 0;
  return (v->active) ? (v) : (0);
}

int sound_handle_lip_data(int handle);
int sound_handle_lip_frame(int handle);
int sound_handle_set_volume(int handle, int db, int ramp);
int sound_handle_set_param(int handle, int param, void *value);
int sound_handle_state(int handle);
int voice_fx_on(int handle);
int voice_fx_off(int handle);
void sound_voice_set_pitch(SoundVoice *v);
void sound_voice_play(SoundVoice *v);
void sound_voice_stop(SoundVoice *v);
void sound_voice_mute(SoundVoice *v);
void sound_voice_restore_pitch(SoundVoice *v);
float sound_gain(int db, int column);
void soft_voice_set_volume(SoundVoice *v, float gain, int ramp);
int sound_fx_off(int voice);
int sound_fx_on(int voice);
int sndcmd_voice_play(int a, int voice, int b, int c, int pitch, int d, int e);
int sndcmd_voice_stop(int channel);
int sndcmd_voice_key_off(int voice);
int sndcmd_voice_set_pitch(int voice, int pitch);
void sndcmd_set_bank_spu_address(unsigned int address);
int sndcmd_stream_key_on(int channel);
typedef struct ActiveSound
{
  int handle;
  int owner;
  char unknown_08[0x02];
  unsigned short category;
  int group;
  struct ActiveSound *next;
  struct ActiveSound *prev;
  char unknown_18[0x08];
} ActiveSound;
typedef struct SoundGroup
{
  ActiveSound *head;
  int count;
  int duck;
} SoundGroup;
extern SoundGroup sound_groups[32];
typedef struct SoundGroupRule
{
  unsigned int duck_mask;
  unsigned short volume_offset;
  short duck_amount;
  short duck_limit;
  char unknown_0a;
  unsigned char max_playing;
  unsigned char chance;
  unsigned char duck_ramp;
  unsigned char release_ramp;
  char unknown_0f[0x21];
} SoundGroupRule;
typedef struct SoundBank
{
  char unknown_00[0x38];
  SoundGroupRule *rules;
} SoundBank;
extern unsigned short sound_pitch_table[];
extern unsigned short sound_voice_serial;
extern SoundBank *sound_bank;
typedef struct SoundDescriptor
{
  int unknown_00;
  int key;
  unsigned short word_08;
  unsigned short word_0a;
  short sound;
  short volume;
  short pitch_index;
  short pitch_random;
  unsigned int flags;
  signed char group;
  unsigned char delay_random;
  unsigned char range;
  unsigned char pan;
  signed char pan_spread;
  signed char pan_random;
  char unknown_1e[2];
} SoundDescriptor;
int sound_play_descriptor(SoundDescriptor *descriptor, int a1, RwV3d *position, int owner);
void sound_slot_link(ActiveSound *s, int group);
int sound_play(void *descriptor, int a1);
extern ActiveSound *active_sounds[];
extern int active_sound_count;
extern int voice_over_handle;
void voice_over_stop(int handle);
int voice_over_play(int id, RwV3d *position, struct Actor *actor);
void sound_slot_unlink(ActiveSound *s);
int sound_handle_mute(int handle, int ms);
extern SoundVoice *sound_voice_list;
void sound_pause_except_ambience(int wait);
int sound_lip_data(int handle);
int sound_lip_frame(int handle);
int sound_lip_finished(int handle);
void sound_surround_pan(int flip, float *out_a, float *out_b, float angle);
extern float sound_pan_table[360][2];
extern int sndcmd_id;
extern int sndcmd_arg_count;
extern int sndcmd_pos;
extern unsigned short sndcmd_args[];
extern unsigned short sndcmd_buffer[];
void sndcmd_begin(int id);
void sndcmd_send(void);
void sndcmd_arg(short value);
void sndcmd_arg_u32(unsigned int value);
void sndcmd_arg_string(const char *text);
extern int sound_rpc_client[];
extern char sound_rpc_receive[];
void sound_rpc_done(void *arg);
void sceSifInitRpc(int mode);
int sceSifBindRpc(void *client, int rpc_number, int mode);
extern int sound_rpc_pending __attribute__((section(".data")));
int sceSifCallRpc(void *client, unsigned int function, unsigned int mode, void *send, int send_size, void *receive, int receive_size, void (*end_func)(void *), void *end_param);
int sound_rpc_call_async(int function, void *send, int mode);
extern unsigned char sndcmd_voice_state[];
extern unsigned char sndcmd_voice_stream[];
extern unsigned char sndcmd_channel_state[];
extern unsigned char sndcmd_channel_flags[];
extern int sndcmd_stream_limit;
extern signed char sndcmd_ack_sent;
extern int sndcmd_ack_channel;
extern int sndcmd_ack_pending;
extern unsigned char iop_cd_error;
extern unsigned char iop_stream_stall;
extern unsigned char iop_cd_valid;
extern int iop_cd_error_seen;
extern int iop_stall_seen;
int sound_stream_channel_find_free(void);
int sound_voice_get_channel(int stream);
int sndcmd_check_disc_ready(void);
void sndcmd_cd_error_retry(void);
int sceSifCheckStatRpc(void *client);
int sound_stream_channel_start(int a0, int channel, int voice, int voice2, int a4, int a5, int a6, int a7, unsigned int mode, int a9, int a10, unsigned int a11);
int sndcmd_voice_set_pan(int voice, int left, int right);
int sndcmd_stream_ack(int channel, int value);
void sndcmd_freeze_all_voices(void);
void sndcmd_restore_all_voice_pitches(void);
int spu_voice_alloc_range(unsigned int first, unsigned int last);
int sound_rpc_flush_commands(int mode);
void sndcmd_fx_off(int a);
void sndcmd_set_file_window(int file, unsigned int offset, unsigned int length);
void sndcmd_cmd43_send(int channel, int a, unsigned int b);
void sndcmd_cmd44_send(unsigned int channel, unsigned int parent, unsigned int spu, int a, int b, int c, unsigned int d);
int sndcmd_stream_request_start(unsigned int channel);
int sound_check_iop_error_state(void);
void sndcmd_stream_set_volumes(int channel, int left, int right, int third);
void sndcmd_set_master(int a, int b);
int stream_channel_alloc(int prefer_kind2);
int spu_voice_alloc(void);
typedef struct SfxSample
{
  char unknown_00[0x10];
  short id;
  unsigned short pitch_rate;
  unsigned int length;
  unsigned int position;
  char unknown_1c[0x04];
} SfxSample;
typedef struct SfxBank
{
  char unknown_00[0x14];
  unsigned int data_base;
  unsigned int count;
  char unknown_1c[0x04];
  SfxSample *samples;
} SfxBank;
extern SfxBank sfx_bank;
SfxSample *sfx_sample_by_id(int id);
extern SoundVoice *soft_voice_free_list;
extern int soft_voice_free_count;
extern int soft_voice_active_count;
int soft_voice_release(SoundVoice *v);
void sound_master_fade_step(void);
void sound_pan_step(SoundVoice *v);
void sound_voice_start(SoundVoice *v);
void soft_voice_mute(SoundVoice *v, int ramp);
void soft_voice_update_effects(SoundVoice *v);
int sound_out_of_range(SoundVoice *v);
void soft_voice_volume_ramp_step(SoundVoice *v);
void sound_occlusion_update(SoundVoice *v);
int sound_occluded(SoundVoice *v);
void sound_iop_sync_step(void);
void sound_positional_falloff(SoundVoice *v);
void sound_update(void);
void sound_wait_for_sync_flag(void);
void sndcmd_fx_on(int voice);
extern int (*sound_occlusion_test)(RwV3d *listener, RwV3d *source, float *gain);
extern RwV3d sound_listener_position;
extern SoundListener sound_listener;
extern void (*sound_user_position_cb)(int user, RwV3d *out);
extern long (*sound_user_present_cb)(int user);
extern void *sound_stream_source;
extern void (*sound_free_hook)(void *memory);
extern void (*sound_error_callback)(void);
extern void (*sound_listener_cb)(int arg, RwV3d *listener);
extern int sound_listener_cb_arg;
extern unsigned short sound_pan_speed;
extern unsigned int sound_frame_serial;
extern unsigned int sound_frame_serial_sent;
extern int sound_sync_pending;
extern int sound_stop_wait_frames;
extern float sound_gain_table[][10];
void soft_voice_init(SoundVoice *v);
SoundVoice *soft_voice_alloc(void);
void soft_voice_pool_destroy(void);
void soft_voice_pool_create(int count);
void sound_volume_table_init(void);
void sound_pitch_table_init(void);
int sound_reset(void);
int sound_master_fade(int ticks, float target);
int sound_set_master_db(int db);
int sound_set_master(float volume);
int sound_register_listener_callbacks(void (*position)(int user, RwV3d *out), long (*present)(int user));
int sound_register_allocator(void *(*allocate)(unsigned int size), void (*release)(void *memory));
int sound_register_occlusion_test(int (*test)(RwV3d *listener, RwV3d *source, float *gain), unsigned int interval, int fade);
int sound_register_error_callback(void (*callback)(void));
int sound_enable_error_trap(void);
int sound_get_error_class(void);
int sound_load_bank(const char *name, SfxBank *bank);
int sound_load_level_bank(const char *name);
int sound_unload_level_bank(void);
int sound_set_listener_camera(int arg, void (*callback)(int arg, RwV3d *listener));
int sound_set_stream_source(void *source);
void sound_free(void *memory);
typedef struct SoundVoiceStatus
{
  int first_word;
  char unknown_04[0x0d];
  unsigned char busy;
  char unknown_12[0x0e];
} SoundVoiceStatus;
extern SoundVoiceStatus sound_voice_status __attribute__((section(".data")));
int sound_voice_query_status(int channel, SoundVoiceStatus *out);
void sndcmd_set_stream_spu_address(unsigned int spu_address, int sectors);
void sndcmd_unregister_file(int file);
void sndcmd_register_file_by_sector(int file, unsigned int sector, unsigned int bytes, int a3, int a4);
int sound_stream_open(unsigned int sector, int sectors, unsigned int spu_address);
int sound_stream_wait(int stream);
typedef struct SoundSetup
{
  unsigned int flags;
  char unknown_04[0x1c];
  float volume_limit;
  unsigned int stream_memory_left;
  unsigned int iop_status_word;
  unsigned int stream_count;
  char unknown_30[0x08];
  unsigned int tick;
  unsigned int output_mode;
  int media_mode;
  float doppler_scale;
  unsigned int default_range;
  unsigned int voice_count;
  unsigned short half_50;
  unsigned short half_52;
  unsigned int group_a_count;
  unsigned int group_a_buffer;
  unsigned int group_b_count;
  unsigned int group_b_buffer;
  unsigned int group_c_count;
  unsigned int group_c_buffer;
} SoundSetup;
int sound_rpc_init(void);
void sndcmd_spu_reset(void);
void sndcmd_set_media_mode(int mode);
void sndcmd_streamer_init(int a0, unsigned int stream_count, int a2);
void *sound_malloc(unsigned int size);
void sndcmd_stream_channel_buffers(int channel, unsigned int address, unsigned int size);
int sound_set_max_stream_limit(unsigned int limit);
void sndcmd_query_iop_free_memory(void);
int sound_init(SoundSetup *config);
typedef struct SoundFileInfo
{
  int word[4];
} SoundFileInfo;
void sound_get_last_file_info(SoundFileInfo *out);
void sound_status_error_callback(const char *message);
void sndcmd_free_sound_table(void);
void sndcmd_alloc_sound_table(unsigned int count);
void sndcmd_free_file_table(void);
void sndcmd_alloc_file_table(unsigned int count);
void sndcmd_register_file_by_path(int file, const char *path, int a2);
void sndcmd_register_sound_spu_address(int sound, unsigned int address);
typedef struct SoundChannelStatus
{
  int word_00;
  unsigned char cd_error;
  unsigned char cd_valid;
  unsigned char stream_stall;
  unsigned char byte_07;
  unsigned char ack_pending;
  unsigned char byte_09;
  char unknown_0a[2];
  int word_0c;
  unsigned char byte_10;
  unsigned char busy;
  unsigned char flags;
  unsigned char byte_13;
  unsigned char byte_14;
  char unknown_15;
  unsigned short half_16;
  int word_18;
  int word_1c;
} SoundChannelStatus;
extern int sndcmd_status_word;
extern int sndcmd_status_b7;
extern int sndcmd_status_b9;
extern int sndcmd_channel_w0[];
extern unsigned char sndcmd_channel_b0[];
extern unsigned char sndcmd_channel_b2[];
extern unsigned char sndcmd_channel_b3[];
extern unsigned short sndcmd_channel_h0[];
extern int sndcmd_channel_w1[];
extern int sndcmd_channel_w2[];
int sound_voice_get_state(int voice);
extern char sound_slot_pool[75][24];
void sound_slots_reset(void);
int voice_line_alive(int handle);
void sound_init_hook(void);
void sound_iop_report_handler(void);
void sound_reap_finished_voices(void);
extern int sndcmd_status_d;
extern int sndcmd_status_e;
extern int sndcmd_status_f;
extern int sndcmd_status_k;
extern int sndcmd_status_l;
extern int sndcmd_report_array_a[10];
extern int sndcmd_report_array_b[10];
extern int sndcmd_report_array_c[10];
extern int sndcmd_report_array_d[10];
typedef struct TimerData
{
  char unknown_00[0x14];
  int trigger_a;
  int trigger_b;
  char unknown_1c[0x04];
  int trigger_c;
  char unknown_24[0x14];
  int trigger_out;
  int movie;
  char unknown_40[0x04];
  int actor_decl;
  int voice_over[3];
  int sound[3];
  int duration;
  int repeat_count;
  int rumble;
  float rumble_seconds;
  float rumble_arg;
  int wait_cinematic;
  int count_left;
  int timer;
  int state;
} TimerData;
extern const char *movie_names[];
int file_exists(const char *name);
void movie_finish_trigger(int trigger);
void timer_expire(Actor *actor);
void timer_restart(Actor *actor);
void timer_count(Actor *actor);
void timer_on_trigger(Actor *actor);
int effect_start(Actor *actor, int id, float scale, RwV3d *position, int follow, int joint);
typedef struct SpecialItemData
{
  char unknown_00[0x1c];
  int amount;
  int start_sound;
  int stop_sound;
  int sound_handle;
  int on;
  int effect_handle;
} SpecialItemData;
typedef struct EffectContainer
{
  char unknown_00[0x188];
  int effect;
  char unknown_18c[0x24];
  int breath_effect;
  int hit_effect;
  int blood_effect;
} EffectContainer;
extern EffectContainer *effect_container;
extern void *effect_container_data;
extern int *item_screen_record;
extern char item_screen_records[];
int item_message(Actor *actor, Actor *sender, int message, int data, void *reply);
int item_init(Actor *actor);
int item_use(Actor *item);
void attach_to_actor(Actor *item, Actor *parent);
void item_highlight(Actor *item);
void item_unhighlight(Actor *item);
void item_draw_viewer(float scale, Actor *item, RwV3d *position, int a3);
int item_serialize(Actor *actor, int mode, char *buffer);
int health_item_message(Actor *actor, Actor *sender, int message, int data, void *reply);
void health_item_update(Actor *actor);
void health_item_init(Actor *actor);
Actor *item_template_find(int type);
typedef struct MergeItemData
{
  char unknown_00[0x0c];
  int identity;
  char unknown_10[0x0c];
  int partner_a;
  int result_a;
  int partner_b;
  int result_b;
  int weapon_type;
  int upgrade_value;
} MergeItemData;
void item_update(Actor *actor);
int merge_items(Actor *actor, Actor *sender);
int merge_upgrade_weapon(Actor *actor, Actor *sender);
Weapon *player_add_inventory_item(Player *p, Weapon *item)
{
  int new_var;
  new_var = 80;
  if (actor_is_weapon(item))
  {
    int idx = item->actor.type - 0x11f;
    Weapon *have = ((struct ItemAndWeaponTables *) item_table)->weapons[idx];
    char *d = ((char *) item) + 0x168;
    int i;
    if ((have != 0) && (have != item))
    {
      if (((((unsigned int) (have->actor.type - 0x120)) >= 2) && (!((*((int *) (d + 188))) > 0))) && (have->actor.type != 0x126))
      {
        ((struct ItemAndWeaponTables *) item_table)->ammo_reserve[idx] += *((int *) (d + 36));
      }
      actor_send_message(&item->actor, 0, 0x12, 0, 0);
      return ((struct ItemAndWeaponTables *) item_table)->weapons[idx];
    }
    *((unsigned char *) (d + 228)) = inventory_weapon_count();
    item = inventory_take_into_slot(item, idx);
    if (item->actor.type == 0x120)
    {
      ((struct ItemAndWeaponTables *) item_table)->ammo_reserve[idx] = item_template_find(0x120)->type;
    }
    if (item->actor.type == 0x121)
    {
      ((struct ItemAndWeaponTables *) item_table)->ammo_reserve[idx] = item_template_find(0x121)->type;
    }
    for (i = 0; i < 3; i++)
    {
      if (((int *) item_table)[new_var + i] == (-1))
      {
        ((int *) item_table)[new_var + i] = inventory_item_slot(item);
        i = 3;
      }
    }

  }
  else
  {
    unsigned int ammo = item->actor.type - 0x135;
    if (ammo < 0x13)
    {
      ((struct ItemAndWeaponTables *) item_table)->ammo_reserve[ammo] += item->mode_flags;
      actor_send_message(&item->actor, 0, 0x12, 0, 0);
      return 0;
    }
    if (((unsigned int) (item->actor.type - 0x118)) < 5)
    {
      actor_send_message(&item->actor, controlled_actor, 6, 0, 0);
      return 0;
    }
    item = inventory_add_item(item);
  }
  if (item)
  {
    item->actor.flags |= 0x8;
    player_weapon_attach(p, item);
  }
  return item;
}
