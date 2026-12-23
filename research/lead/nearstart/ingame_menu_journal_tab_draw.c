
typedef struct 
{
  float x;
  float y;
  float z;
} RwV3d;
float stick_axis_value(int raw);
typedef struct PadRecord
{
  char unknown_00[0x110];
  int port;
  int slot;
  char unknown_118[0x30];
  unsigned char small_motor;
  unsigned char large_motor;
  char unknown_14a[0x36];
} PadRecord;
extern PadRecord pad_actuators[2];
extern int pad_state __attribute__((section(".data")));
extern int pad_saved[21];
int scePadSetActDirect(int port, int slot, unsigned char *data);
void pad_set_small_motor_actuator(PadRecord *pad, int level);
void pad_set_large_motor_actuator(PadRecord *pad, int level);
void pad_update_ports(void);
void pad_state_snapshot_save(void);
void pad_state_snapshot_copy(void);
typedef struct PadPort
{
  char unknown_00[0x100];
  int buttons;
  int buttons_prev;
  int word_108;
  int word_10c;
  int word_110;
  int word_114;
  int analog[16];
  int disabled;
  int mode_id;
  char unknown_160[4];
  int connection[4];
  int phase;
  int status;
  unsigned char mode_changed;
  char unknown_17d[0x17];
  int status_hold;
  int extra[4];
  int small_on;
  unsigned char large_level;
  char unknown_1ad[3];
  float small_time;
  float large_time;
  float large_level_f;
  float large_decay;
  char unknown_1c0[4];
  int vibration_off;
  char unknown_1c8[0x38];
} PadPort;
typedef char pad_port_size_check[((sizeof(PadPort)) == 0x200) ? (1) : (-1)];
extern PadPort pad_ports[2];
typedef union PadPortsView
{
  PadPort port[2];
  int words[0x100];
} PadPortsView;
typedef struct RumbleCue
{
  int pending;
  float level;
} RumbleCue;
extern RumbleCue rumble_cues[2];
typedef struct RumbleEnvelope
{
  float profile[10];
  int state;
  int port;
  float level;
  float hold;
  float rate;
  float repeats;
  float repeat_time;
} RumbleEnvelope;
extern float pad_stick_dead_zone_width;
extern int pad_failed_reads;
extern int rumble_profile_set;
extern RumbleEnvelope *rumble_profile;
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadRead(int port, int slot, unsigned char *data);
int scePadInfoMode(int port, int slot, int term, int offs);
void pad_handle_state_change(int port, int a, int b);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadInfoAct(int port, int slot, int actuator, int term);
int scePadSetActAlign(int port, int slot, unsigned char *data);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
void pad_init_ports(void);
int pad_wait_state_settled(int port);
void pad_wait_all_ports_settled(void);
void pad_close_all_ports(void);
void pad_clear_button_state(int port);
void pad_clear_analog_state(int port);
void pad_clear_connection_state(int port);
int pad_wait_request_done(int port);
void pad_stick_dead_zone(int *out, int raw);
void pad_store_word(int *p, int value);
int pad_status(int port);
int pad_query_mode_changed(int port, int *a, int *b);
void pad_set_vibration_small(int port, int on);
void pad_set_vibration_large(int port, int level);
void rumble_small_pulse(int port, float seconds);
void cinematic_reset_pads(void);
void rumble_set_level(int port, float level);
void rumble_envelope(RumbleEnvelope *env, int state);
void pad_store_flag_byte(int *p, int flag);
int scePadPortOpen(int port, int slot, void *buffer);
int scePadPortClose(int port, int slot);
int scePadInit(int mode);
void pad_open_port(PadRecord *pad, int port, int slot, int value);
extern RumbleEnvelope pad_rumble_envelope;
extern unsigned char pad_read_buffer[32];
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
typedef struct Pool
{
  void (*refill)(int);
  int align;
  int element_size;
  int header_size;
  int stride;
  int records;
  void **items;
  int count;
  int next;
  char name[0x24];
} Pool;
extern Pool actor_pool;
extern Pool body_pool;
void *pool_take(Pool *pool);
int pool_release(Pool *pool, void *element);
void *actor_pool_take(void);
void actor_pool_release(void *actor);
void *body_pool_take(void);
void body_pool_release(void *body);
Pool *pool_construct(Pool *pool);
void pool_destroy(Pool *pool, int flags);
extern int body_pool_refs;
extern int actor_pool_refs;
void body_pool_unref(void);
void actor_pools_init(void);
int *actor_list(void);
extern Pool *pool_list[];
void pool_set_name(Pool *pool, const char *name);
void pool_set_refill_callback(Pool *pool, void (*refill)(int));
int pool_allocate_storage(Pool *pool, int element_size, int align, int count);
void pool_build_free_list(Pool *pool);
int pool_free_storage(Pool *pool);
void actor_pool_set_name(const char *name);
void actor_pools_construct_once(void);
void actor_pool_create(int count);
void body_pool_set_name(const char *name);
typedef struct WallSegment
{
  float ax;
  float az;
  float bx;
  float bz;
} WallSegment;
typedef struct WallList
{
  WallSegment seg[200];
  int count;
} WallList;
extern WallList body_walls;
extern int body_walls_ready;
typedef struct Body
{
  char unknown_00[0x04];
  Actor *actor;
  void (*init_cb)(struct Body *);
  void (*pre_cb)(struct Body *);
  void (*post_cb)(struct Body *);
  int in_contact_list;
  int sweep_enabled;
  int sweep_flag;
  void (*bounds_cb)(struct Body *);
  char unknown_24[0x0c];
  float box_half_x;
  float step;
  float box_half_z;
  char unknown_3c[0x04];
  RwV3d centre;
  char unknown_4c[0x04];
  float radius;
  char unknown_54[0x1c];
  RwV3d size;
  char unknown_7c[0x04];
  float travel_start;
  char unknown_84[0x0c];
  RwV3d offset;
  char unknown_9c[0x04];
  RwV3d local_offset;
  char unknown_ac[0x04];
  RwMatrix *frame;
  char unknown_b4[0x0c];
  RwV3d pos;
  char unknown_cc[0x04];
  RwV3d ref_pos;
  char unknown_dc[0x04];
  RwV3d start;
  char unknown_ec[0x04];
  RwV3d from_actor;
  char unknown_fc[0x04];
  RwV3d motion;
  char unknown_10c[0x04];
  float field_110;
  float travel;
  char unknown_118[0x08];
  RwV3d slide;
  char unknown_12c[0x04];
  int slide_count;
  char unknown_134[0x0c];
  RwV3d half_size;
  char unknown_14c[0x04];
  int ground_snapped;
  int wall_kind;
} Body;
void body_place_from_matrix(Body *b);
void body_enable_collision(Actor *actor);
void body_place_from_actor(Body *body);
float body_radius(Actor *actor);
typedef struct Spline
{
  unsigned short count;
  unsigned short flags;
  void *points;
} Spline;
typedef struct ControlPoint
{
  RwV3d pos;
  float pad;
} ControlPoint;
typedef struct SplineWalker
{
  Spline *spline;
  char unknown_04[0x0c];
  ControlPoint control[4];
  float t;
  int segment;
  int segments;
  int looped;
  RwV3d target;
  float pad_6c;
  float radius;
  float from;
  float radius2;
  int reached;
} SplineWalker;
void spline_walker_init(SplineWalker *w, Spline *spline, RwV3d *target, float from, float radius);
void spline_seek(SplineWalker *w, float param);
void spline_seek_wrapped(SplineWalker *w, float param);
void spline_seek_clamped(SplineWalker *w, float param);
void spline_load_segment(SplineWalker *w);
void spline_load_two_points(SplineWalker *w);
void spline_load_looped(SplineWalker *w);
void spline_load_open(SplineWalker *w);
RwV3d *spline_point(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t);
void spline_tangent(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t);
RwV3d *catmull_rom_second_derivative(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, float t);
void spline_advance(SplineWalker *w, float step);
float spline_param_gap(SplineWalker *w, float p);
float spline_param_midpoint(SplineWalker *w, float p);
void spline_newton_crossing(SplineWalker *w, float tolerance);
void spline_halley_nearest(SplineWalker *w, float tolerance);
void spline_bisect_outside(SplineWalker *w, float param, float tolerance);
float spline_polyline_nearest(SplineWalker *w);
float segment_nearest_point(SplineWalker *w, float *share);
int segment_radius_crossing(SplineWalker *w, float *share);
void spline_step_to_crossing(SplineWalker *w);
inline static void spline_walker_point(SplineWalker *w, RwV3d *out)
{
  if (w->spline->count == 2)
  {
    float u = 1.0f - w->t;
    RwV3d a;
    RwV3d b;
    a.x = u * w->control[1].pos.x;
    a.y = u * w->control[1].pos.y;
    a.z = u * w->control[1].pos.z;
    b.x = w->t * w->control[2].pos.x;
    b.y = w->t * w->control[2].pos.y;
    b.z = w->t * w->control[2].pos.z;
    out->x = a.x + b.x;
    out->y = a.y + b.y;
    out->z = a.z + b.z;
  }
  else
  {
    spline_point(out, &w->control[0].pos, &w->control[1].pos, &w->control[2].pos, &w->control[3].pos, w->t);
  }
}

inline static float fpu_abs(float x)
{
  float r;
  asm("abs.s %0, %1" : "=f"(r) : "f"(x));
  return r;
}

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
typedef struct Vec4f
{
  float v[4];
} Vec4f;
typedef struct BurstParticle
{
  RwV3d position;
  float unknown_0c;
  RwV3d velocity;
  float unknown_1c;
  Vec4f vec4;
  float unknown_30;
  float size;
  short life;
  short life_start;
  short spin_a;
  short spin_b;
} BurstParticle;
extern BurstParticle burst_particles[1024];
typedef struct ParticleBurst
{
  RwV3d accel;
  float unknown_0c;
  float size_rate;
  Vec4f colour_step;
  int count;
  int cursor;
  BurstParticle *particles;
  void *raster;
  float arg_b;
  float arg_c;
  unsigned int stamp;
  short life;
  char unknown_42[0x02];
  int per_update;
  int ticks_left;
  char unknown_4c[4];
  RwV3d spawn_position;
  float unknown_5c;
  RwV3d spawn_velocity;
  float unknown_6c;
  float spread;
  float spawn_f12;
  float unknown_78;
  float spawn_colour[4];
  char unknown_8c[4];
  float drag;
  char unknown_94;
  signed char locked;
  char unknown_96[0x0a];
} ParticleBurst;
extern ParticleBurst particle_bursts[256];
void particle_burst_move(int index, RwV3d *delta);
void particle_burst_set_colour(int index, Vec4f *colour);
extern int particle_system_ready;
extern int burst_ring_next;
extern int flash_next;
typedef struct FlashRecord
{
  void *owner;
  char unknown_04[0x0c];
  RwV3d position;
  float unknown_1c;
  unsigned char colour[4];
  unsigned int stamp;
  void *raster;
  int unknown_2c;
  int unknown_30;
  float unknown_34;
  float unknown_38;
  float strength;
  int fresh;
  char unknown_44[0x0c];
} FlashRecord;
extern FlashRecord flash_records[16];
extern void **notes_texture;
extern BurstParticle burst_alt_particles[128];
extern int burst_alt_next;
void particle_burst_reset(void);
void flashes_statics_init(void);
int particle_burst_alloc(int count, RwV3d *position, Vec4f *rates, float size_rate, float life, float arg_b, float arg_c, float arg_e);
void particle_burst_set(unsigned int index, RwV3d *position, float *size, Vec4f *rates, RwV3d *velocity, float *life);
void particle_burst_add(unsigned int index, RwV3d *position, RwV3d *velocity, float f12, Vec4f *vec4, float size_rate, float life_spread, float f15, float f16, int keep_size);
void flash_add(float strength, Actor *actor, RwV3d *at, unsigned char *colour);
void flashes_draw(void);
void particle_atlas_cell(int cell, float *u, float *v);
struct Im3DVertex;
void flash_quad_draw(struct Im3DVertex *vertices, int spin, RwV3d *position, Vec4f *colour, RwMatrix *matrix, float size, float u0, float v0, float u1, float v1);
extern Im3DVertex flash_vertices[] __attribute__((section(".data")));
typedef struct ExplosionData
{
  int word_00;
  int word_04;
  char unknown_08[0x0c];
  float time;
  float life;
  float lead;
  float ramp;
  char unknown_24[0x04];
  RwV3d drift;
  RwV3d drift2;
  Actor *flash;
  int kind;
  int burst;
  unsigned char colour_a[4];
  unsigned char colour_b[4];
  Actor *source;
  int joint;
  RwV3d follow_pos;
  char unknown_68[0x08];
} ExplosionData;
void explosion_puff_cloud_start(float size, Actor *actor, int count);
void explosion_debris_particles(Actor *actor, int count, RwV3d *direction, float size, float speed);
void explosion_smoke_puffs(Actor *actor, float size, float lead);
extern Vec4f explosion_smoke_colour;
void random_perpendicular_basis(RwV3d *dir, RwV3d *a, RwV3d *b);
void explosion_flash_setup(unsigned int colour, float size, float scale);
typedef struct ExplosionFlashRecord
{
  int word_00;
  int word_04;
  int word_08;
  int type;
  char unknown_10[0x04];
  int word_14;
  int word_18;
  int word_1c;
  unsigned int colour;
  char unknown_24[0x04];
  float size;
  char unknown_2c[0x04];
  float scale;
  int word_34;
  int word_38;
  char unknown_3c[0x04];
  int words_40[5];
  char unknown_54[0x68];
  int word_bc;
  int word_c0;
} ExplosionFlashRecord;
extern ExplosionFlashRecord explosion_flash_record;
int particle_burst_create(int a0, RwV3d *position, void *colour, int a3, int a4, int a5, float f12, float f13);
float explosion_curve_value(float x, int count, float *keys, float *values);
void explosion_update(Actor *actor);
Actor *explosion_spawn(float radius, float f13, float f14, RwV3d *pos, int a1, RwV3d *v1, RwV3d *v2, unsigned int colour_a, unsigned int colour_b, RwV3d *v3, Actor *source, int joint);
int effect_start(Actor *actor, int id, float scale, RwV3d *position, int follow, int joint);
typedef struct KindLimit
{
  int max;
  int mode;
  char unknown_08[0x08];
} KindLimit;
extern KindLimit kind_limits[];
typedef struct ArmorSlot
{
  ActorArmor armor;
  int in_use;
  char unknown_38[0x08];
} ArmorSlot;
extern ArmorSlot armor_pool[];
extern int armor_pool_count;
typedef struct AttachSlot
{
  Attach attach;
  char unknown_a4[0x0c];
} AttachSlot;
extern AttachSlot attach_pool[];
extern int attach_pool_count;
ActorArmor *actor_pool_alloc(void);
Actor *actor_create(int kind, int type, RwV3d *pos, RwMatrix *matrix, void *data, int owner, int a6);
void actor_destroy(Actor *actor, int flags);
void actor_free_model(Actor *actor);
void actor_create_body(Actor *actor);
void persist_clear_slot_flags(void);
void persist_slots_clear(void);
void actor_kind_counts_reset(void);
void level_reset_actors(void);
void actors_free_all_and_player(void);
void actors_free_all(void);
void actor_build_model_instance(Actor *actor, void *clump);
int actor_spawn_level_declarations(void);
void trigger_clear_all(void);
void camera_targets_reset(void);
struct RpAtomic *actor_atomic_preinstance_cb(struct RpAtomic *atomic);
Actor *actor_init(Actor *actor, RwV3d *pos, RwMatrix *matrix, void *data, int kind, int type);
extern ActorKindRecord *actor_kinds[];
extern int actor_next_serial;
void body_ground_probe(Body *body);
void collision_prop_bounds(Body *body);
void collision_cylinder_bounds(Body *body);
void actor_detach_from_parent(Actor *actor);
void actor_release_children(Actor *parent);
typedef struct Creature
{
  char unknown_00[0x08];
  unsigned int flags;
  unsigned int flags2;
  char unknown_10[0x04];
  float model_scale;
  float field_18;
  float field_1c;
  char unknown_20[0x04];
  int type;
  char unknown_28[0x38];
  RwV3d back_axis;
  char unknown_6c[0x24];
  RwV3d pos;
  char unknown_9c[0x08];
  void *attach;
  char unknown_a8[0x28];
  AnimState *anim;
  char unknown_d4[0x8c];
  int *held;
  char unknown_164[0x04];
  int template_model;
  int field_16c;
  unsigned int life_flags;
  int template_type;
  void *spawner;
  int field_17c;
  unsigned int field_180;
  int field_184;
  char unknown_188[0x04];
  int field_18c;
  int weapon_decl;
  int field_194;
  int field_198;
  char unknown_19c[0x0c];
  int death_effect;
  int field_1ac;
  int swap_model;
  int override_state;
  int actions_count;
  int actions_cursor;
  unsigned int actions_mask;
  int attack_cache;
  float field_1c8;
  int field_1cc;
  int field_1d0;
  int weapon_type;
  Actor *watched;
  Actor *weapon;
  char unknown_1e0[0x04];
  Actor *held_item;
  float field_1e8;
  int hold_trigger;
  char unknown_1f0[0x04];
  int field_1f4;
  int last_hit_type;
  char unknown_1fc[0x08];
  int voice_handle;
  int enable_flag;
  float gun_damage_scale;
  int field_210;
  int field_214;
  int field_218;
  int field_21c;
  int regen_amount;
  int field_224;
  int field_228;
  char unknown_22c[0x04];
  int formation_index;
  unsigned int field_234;
  unsigned int ai_flags;
  int *partner;
  int field_240;
  float field_244;
  float field_248;
  struct CreatureLink *link;
  int field_250;
  Actor *ambush_target;
  int boss_phase;
  float lost_sight_timer;
  float field_260;
  char unknown_264[0x04];
  ActorArmor *armor;
  short health;
  char unknown_26e[0x02];
  int state;
  int prev_state;
  char unknown_278[0x04];
  Actor *target;
  RwV3d move_target;
  char unknown_28c[0x04];
  void *route_node;
  RwV3d *route_goal;
  void *route_prev;
  unsigned int route_flags;
} Creature;
typedef struct CreatureLink
{
  char unknown_00[0x08];
  Actor *actor;
  int word_0c;
} CreatureLink;
typedef struct AttackRow
{
  int type;
  int group;
  struct AttackRecord *records;
  unsigned int count;
} AttackRow;
typedef struct AttackRecord
{
  int clip;
  char unknown_04[0x18];
} AttackRecord;
typedef struct AiRecord
{
  int type;
  int group;
  struct AiInfo *info;
  int word_0c;
} AiRecord;
typedef struct AiInfo
{
  char unknown_00[0x0c];
  unsigned int flags;
} AiInfo;
typedef struct TypeEntry
{
  int type;
  int value;
} TypeEntry;
typedef struct DamageFactor
{
  int key;
  float factor;
} DamageFactor;
typedef struct ShakeSlot
{
  Creature *creature;
  float a;
  float b;
  float c;
  float d;
} ShakeSlot;
extern AiRecord creature_ai_table[];
extern DamageFactor creature_damage_factors[];
extern ShakeSlot creature_shake_slots[4];
extern AttackRow creature_death_clips[];
extern AttackRow creature_light_hit_clips[];
extern AttackRow creature_hit_clips[];
extern AttackRow creature_side_hit_clips[];
extern AttackRow creature_get_up_clips[];
typedef struct BurnEntry
{
  Creature *creature;
  char unknown_04[0x30];
} BurnEntry;
extern BurnEntry creature_burn_table[8];
extern int creature_burn_joints[];
extern TypeEntry creature_type_records[];
extern char creature_default_type_record[];
extern AttackRow creature_gun_alt_attacks[];
extern AttackRow creature_idle_fidget_clips[];
typedef struct FormationRow
{
  int squad;
  float spacing;
  float speed;
  struct FormationNode *members;
} FormationRow;
extern FormationRow formation_rows[32];
typedef struct FormationNode
{
  struct Creature *creature;
  struct FormationNode *next;
  struct FormationNode *prev;
  int rank;
} FormationNode;
extern FormationNode formation_nodes[64];
typedef struct SquadSlot
{
  float x;
  float y;
} SquadSlot;
typedef struct SquadRecord
{
  SquadSlot slot[17];
  int unknown_88;
  unsigned int slots_used;
} SquadRecord;
extern int creature_spawned_count;
typedef struct StateCommand
{
  char unknown_00[0x0c];
  int command;
  char unknown_10[0x04];
  int decl_index;
  float value;
  unsigned int amount;
} StateCommand;
typedef struct ActorTypeName
{
  const char *name;
  int id;
} ActorTypeName;
extern ActorTypeName actor_type_names[];
typedef struct CreatureTrack
{
  int active;
  char unknown_04[0x0c];
  Creature *creature;
} CreatureTrack;
extern CreatureTrack creature_track;
extern int creature_live_count;
extern float creature_vermin_value;
AttackRecord *creature_pick_attack(int type, AttackRow *table, int group);
AttackRecord *creature_attack_by_index(int type, AttackRow *table, int group, unsigned int index);
int creature_table_clip_or_default(Creature *creature, AttackRow *table, int default_clip);
int creature_start_death_clip(Creature *creature);
void creature_enter_dead_state(Creature *creature);
void creature_set_clip(Creature *creature, int clip, int mode);
typedef struct JumpRecord
{
  Creature *creature;
  int clip;
  float start_y;
  float floor_y;
  float roll;
  float gravity;
  char unknown_18[0x08];
  RwV3d velocity;
  char unknown_2c[0x04];
} JumpRecord;
extern JumpRecord creature_jumps[32];
extern int creature_jump_next;
void creature_jump_land(Creature *creature);
void creature_jump_start(Creature *creature, RwV3d *velocity);
void creature_release_vermin(Creature *creature);
int formation_index_of(Creature *creature);
int formation_free_slot(Creature *creature);
void formation_leave(Creature *creature);
float formation_speed(Creature *creature);
void formation_offsets(int n, int *squad, float *spacing);
void formation_limit_speed(Creature *creature, float speed);
int formation_slot_position(Creature *creature, RwV3d *out);
void creature_death_spawn(Creature *creature);
int creature_burn_find(Creature *creature, void **entry);
void creature_extinguish(void *entry);
char *creature_type_record(int type);
void creature_apply_type_record(Creature *creature, char *record, void *data);
void creature_first_update_gun(Actor *actor);
void creature_first_update_gun_alt(Actor *actor);
void creature_first_update_armed_decl(Actor *actor);
void creature_first_update_vermin(Actor *actor);
void creature_first_update_weapon(Actor *actor);
void creature_first_update_held(Actor *actor);
void creature_first_update_gun_checked(Actor *actor);
void creature_gun_shoot(Actor *actor);
void body_disable_collision(Actor *actor);
void actor_disable_gravity(Actor *actor);
int actor_hit_side(Actor *actor, RwV3d *from, int two_way);
typedef struct SegmentQuery
{
  Actor *current;
  char unknown_04[0x0c];
  RwV3d from;
  char unknown_1c[0x04];
  RwV3d to;
  char unknown_2c[0x04];
  char unknown_30[0x10];
  unsigned int categories;
  unsigned int excluded;
  float fraction;
  char unknown_4c[0x04];
  RwV3d hit;
  char unknown_5c[0x04];
  int field_60;
  Actor *ignore;
  unsigned int mode;
  int done;
  char unknown_70[0x10];
} SegmentQuery;
void segment_query_init(SegmentQuery *query, RwV3d *from, RwV3d *to);
void segment_query_set_categories(SegmentQuery *query, int categories);
void segment_query_set_ignore(SegmentQuery *query, void *actor);
void *actor_segment_iterate(SegmentQuery *query);
void segment_query_reset(SegmentQuery *query);
void segment_query_set_field_34(SegmentQuery *query, int value);
void segment_query_set_field_60(SegmentQuery *query, int value);
float segment_closest_param_xz(RwV3d *a, RwV3d *b, RwV3d *p);
int actor_segment_clear(Actor *ignore, RwV3d *from, RwV3d *to, int skip_props, int include_controlled, int skip_characters);
int actor_segment_test(SegmentQuery *query);
int creature_choose_attack(Creature *creature, Actor *target);
int creature_attack_target(Creature *creature, Actor *target);
int creature_find_attack_target(Creature *creature);
int creature_dodge_space(Creature *creature, RwV3d *base, float distance);
int creature_dodge(Creature *creature, Actor *attacker);
void creature_idle_update(Creature *creature);
int formation_is_leader(Creature *creature);
int actor_follow_route_to_point(Actor *actor, RwV3d *point);
int creature_pick_idle_fidget(Creature *creature, AttackRow *table);
void cts_change_actor_state(Creature *creature, StateCommand *command);
typedef struct DeadFade
{
  float progress;
  float base_y;
  float rate;
  int active;
  float depth;
  struct Actor *actor;
  int sound;
} DeadFade;
void creature_dead_fade_step(Creature *creature);
typedef struct GunFireData
{
  int word_00;
  int word_04;
  char unknown_08[0x04];
  int word_0c;
  char unknown_10[0x0c];
  int word_1c;
  int word_20;
  int word_24;
  char unknown_28[0x04];
  int damage;
  int word_30;
  float word_34;
  char unknown_38[0x08];
  float word_40;
  int word_44;
  int word_48;
  char unknown_4c[0x04];
  int fire_setting;
  char unknown_54[0x4c];
  int word_a0;
  char unknown_a4[0x5c];
} GunFireData;
RwV3d *creature_clip_travel_offset(RwV3d *out, AnimState *anim, int clip);
float creature_clip_travel_length(AnimState *anim, int clip);
extern unsigned char creature_blast_colour_a[4];
extern unsigned char creature_blast_colour_b[4];
extern unsigned char creature_blast_colour_c[4];
extern unsigned char creature_blast_colour_d[4];
void creature_update(Actor *actor);
float creature_damage_factor(int key);
int creature_look_around(Creature *creature);
int actor_look_at_actor(Actor *actor, Actor *other, float tolerance);
int creature_muzzle_position(Creature *creature, int alt, RwV3d *out);
float creature_weapon_lob_range(Actor *weapon, int slot);
void creature_fire(Creature *creature, int primary, int secondary);
int creature_target_valid(Creature *creature, Actor *target);
float creature_alert_level(Creature *creature);
int creature_fully_alert(Creature *creature);
AiRecord *creature_ai_record(int type, int group);
extern AttackRow creature_attacks_upper_body[];
float jump_speed_for_distance(float y0, float y1, float speed);
extern AttackRow creature_attacks_low_health[];
extern AttackRow creature_attacks_msg71[];
extern AttackRow creature_attacks_ranged[];
extern AttackRow creature_attacks_far[];
extern AttackRow creature_attacks_approach[];
extern AttackRow creature_attacks_fallback[];
extern TypeEntry creature_melee_sounds[];
extern int creature_melee_cleared;
int creature_sight(Creature *creature);
int creature_chase_check(Creature *creature);
int creature_type_table_find(Creature *creature, TypeEntry *table);
void actor_closest_body_points(Actor *a, RwV3d *out_a, Actor *b, RwV3d *out_b);
int creature_melee_hit(Creature *creature);
extern DeadFade creature_blast_slots[16];
extern int creature_blast_next;
void creature_self_destruct(Creature *creature);
extern Actor *boss_bar_actor;
extern int boss_bar_max;
void boss_health_bar_set(Actor *boss);
void boss_health_bar_set_max(int max);
void anim_pose_bounds(AnimState *anim, RwV3d *min, RwV3d *max);
typedef struct BlastData
{
  int word_00;
  int section;
  char unknown_08[0x04];
  int word_0c;
  char unknown_10[0x04];
  int word_14;
  int word_18;
  float word_1c;
  float word_20;
  int word_24;
  float word_28;
  int word_2c;
  float word_30;
} BlastData;
RwV3d *actor_body_point_at_height(RwV3d *out, Actor *actor, RwV3d *point);
int actor_move_to_side_of_target(Actor *actor, Actor *target, RwV3d *side, int mode, float radius);
int body_collides(Actor *actor);
int actor_follow_route_to_actor(Actor *actor, Actor *target);
void creature_leap_attack(Actor *creature, RwV3d *to);
void actor_scale_to_size(float scale, Actor *actor, int a2);
extern CreatureLink creature_split_link;
typedef struct CreatureHit
{
  int damage;
  int type;
  int joint;
} CreatureHit;
void creature_on_hit(Creature *creature, Actor *source, CreatureHit *hit);
void creature_set_state(Creature *creature, int state);
int creature_get_up_clip(Creature *creature);
void creature_call_for_help(Creature *creature, Actor *blame);
void creature_reaction_update(Creature *creature, int knocked, int get_up);
extern int boss_stage;
extern AiRecord creature_ai_alt_a;
extern AiRecord creature_ai_alt_b;
extern AiRecord creature_ai_alt_c;
typedef struct AmbushPointData
{
  char unknown_00[0x14];
  int pose;
  float wait_min;
  float wait_max;
  float sight_range;
  int node_index;
  char unknown_28[0x04];
  RwV3d *spot;
} AmbushPointData;
int creature_go_to_ambush(Creature *creature, Actor *point);
void creature_ambush_pose(Creature *creature, Actor *point);
void creature_ignite(float f12, Creature *creature, int a1, int a2);
int creature_is_down(Creature *creature);
int creature_light_hit_clip(Creature *creature);
void creature_message_turn(Creature *creature, int direction);
void creature_shake_slot_add(Creature *creature, float a, float b, float c, float d);
int creature_side_hit_clip(Creature *creature, Actor *attacker);
int creature_start_hit_clip(Creature *creature);
int boss_message_hook(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply);
int boss_hit_message(Creature *creature, int stage, Actor *sender, int message, void *data, void *reply);
Actor *weapon_lob_for_creature(float f12, float f13, float f14, Creature *creature, RwV3d *direction, int a2, int a3, int t0);
Creature *formation_leader(Creature *creature);
void creature_reset_counter(void);
void creature_jumps_clear(void);
void creature_slots_clear(void);
void creature_shake_slots_clear(void);
void creature_burns_clear(void);
void formation_free(void);
void creature_weapon_statics_init(void);
void creature_weapon_offset(Actor *creature, int unused, RwV3d *pos, RwV3d *rot);
extern float creature_weapon_offset_z __attribute__((section(".data")));
typedef struct CreatureTypeRecord
{
  short max_hit_points;
  short armour;
  float walk;
  float run;
  float walk_alt;
  float turn;
  int unknown_14;
  int alarm_radius;
  int unknown_1c;
  float unknown_20;
  short unknown_24;
  short pad_26;
  float unknown_28;
  short unknown_2c;
  short pad_2e;
  float unknown_30;
  int pad_34;
  float walk_arc;
  float run_arc;
} CreatureTypeRecord;
void creature_type_records_init(void);
typedef struct TweakerEntry
{
  int stat;
  int key;
  int table;
  int value;
  char unknown_10[0x10];
} TweakerEntry;
typedef struct TweakerCommand
{
  char unknown_00[0x04];
  int type;
  int group;
  int count;
  TweakerEntry entries[1];
} TweakerCommand;
extern AttackRow *creature_attack_tables[9];
const char *tweaker_name_for_value(int table, int value);
int tweaker_set_creature_stat(TweakerCommand *command);
int tweaker_dispatch_command(TweakerCommand *command);
typedef struct TweakerName
{
  const char *name;
  int value;
} TweakerName;
extern TweakerName tweaker_anim_names[284];
extern TweakerName tweaker_model_names[668];
extern const char *tweaker_attack_type_names[9];
extern TweakerName tweaker_damage_names[15];
extern TweakerName tweaker_set_names[9];
extern TweakerName tweaker_creature_names[2];
extern TweakerName tweaker_attack_names[22];
int tweaker_value_for_name(int table, const char *name);
typedef struct PathNode
{
  RwV3d pos;
  char unknown_0c[0x04];
  float scale;
  int action_count;
  char unknown_18[0x02];
  short group;
  char unknown_1c[0x02];
  unsigned short flags;
  short links[8];
  char actions[0x10];
} PathNode;
typedef struct PathNodeTable
{
  unsigned int count;
  PathNode *nodes[1];
} PathNodeTable;
extern PathNodeTable *path_nodes;
extern float path_distance_far;
extern PathNode *path_nearest_node;
extern float path_nearest_distance;
extern float path_nearest_start_distance;
PathNode *path_first_link(PathNode *node, PathNode *excluded);
PathNode *path_find_route(Actor *owner, PathNode *from, PathNode *to, unsigned int flags, int want_distance, float *distance);
int path_actions_serialize(int mode, char *buffer);
void triangle_normal(RwV3d *out, RwV3d *p0, RwV3d *p1, RwV3d *p2);
RwV3d *path_farthest_clear_point(RwV3d *from, int group);
int path_nearest_of(Actor *actor, PathNode *from, int count, PathNode **candidates, int *index, float *distance, int first, float limit);
int path_nearest_of_wrapper(Actor *actor, PathNode *from, int count, PathNode **candidates, float *distance);
PathNode *path_node_by_index(int index);
PathNode *actor_nearest_path_node_toward(Actor *from, Actor *to);
extern PathNode *route_candidate_nodes[16];
extern Actor *route_candidate_actors[16];
Actor *actor_find_by_route(Actor *actor, int kind, int type, float *distance);
int path_node_run_actions(Actor *actor, PathNode *target);
PathNode *path_node_run_actions2(RwV3d *from, RwV3d *to, int group, float radius);
int path_node_actions_finished(Actor *actor, PathNode *node, int mode);
int path_step_run(Actor *actor, PathNode *node, float radius);
PathNode *path_route(Actor *actor, PathNode *from, PathNode *to, unsigned int flags, int a4);
PathNode *path_choose_successor(Actor *actor, PathNode *from, PathNode *at, unsigned int flags, float chance);
extern char *path_points;
RwV3d *path_point_by_index(int index);
typedef struct PathAction
{
  char unknown_00[0x0c];
  int point;
} PathAction;
extern Actor *camera_follow_actor;
extern Actor *camera_focus_actor;
extern Actor *camera_focus_previous;
extern int chase_stick_steering;
void camera_focus_reset(int hold_pending);
extern unsigned int level_requested;
extern int level_request_pending;
extern unsigned int actor_decl_count;
typedef struct Region
{
  short min_y;
  short max_y;
  char unknown_04[0x04];
  int point_count;
  float *points;
} Region;
extern Region *region_table;
int region_point_in_polygon(float *points, int count, float x, float z);
int region_contains_point(float height, RwV3d *point, int index);
typedef struct SplinePoint
{
  RwV3d pos;
  float one;
  int type;
  float seconds;
  char unknown_18[0x08];
} SplinePoint;
extern Spline *camera_spline_table;
void catmull_rom_point(RwV3d *out, SplinePoint *p0, SplinePoint *p1, SplinePoint *p2, SplinePoint *p3, float t);
void path_spline_segment_points(Spline *spline, int i, SplinePoint **prev, SplinePoint **cur, SplinePoint **next, SplinePoint **after);
int world_section_at_fn(RwV3d *point, int hint);
typedef struct ActorGrid
{
  Actor *cells[1024];
  int origin_x;
  int origin_z;
  int max_x;
  int max_z;
} ActorGrid;
extern ActorGrid actor_grid;
typedef struct GridQuery
{
  int cell;
  int row_start;
  int end;
} GridQuery;
void actor_grid_setup(ActorGrid *grid, RwV3d *box);
void actor_grid_move(ActorGrid *grid, Actor *actor);
void actor_grid_insert_new(ActorGrid *grid, Actor *actor);
void actor_grid_remove(ActorGrid *grid, Actor *actor);
Actor *actor_grid_query_box(float half, void *grid, RwV3d *centre, void *query);
Actor *actor_grid_next(void *grid, void *query);
int actor_grid_cell(ActorGrid *grid, RwV3d *position);
void actor_grid_link(ActorGrid *grid, Actor *actor, int cell);
typedef struct GridCell
{
  char unknown_00[0x2f0];
} GridCell;
extern GridCell collision_grid_cells[1];
GridCell *grid_cell_init(GridCell *cell);
void grid_init(void);
void matrix_translate_local(RwMatrix *out, RwMatrix *in, float x, float y, float z);
void matrix_turn_z(RwMatrix *out, RwMatrix *in, int angle);
void actor_model_center(Actor *actor, RwV3d *out);
void segment_query_set_field_44(SegmentQuery *query, unsigned int excluded);
void path_spline_nearest_on_segment(SplineWalker *w);
int path_follow_step(Actor *actor, int node);
int path_step_walk(Actor *actor, RwV3d *point, float radius);
void path_statics_init(void);
int save_word(void *field, char *buffer, int mode);
int save_vec3(void *vector, char *buffer, int mode);
int serialize_block(Actor **field, char *buffer, int mode);
int save_bytes(void *data, int size, char *buffer, int mode);
extern char actor_list_pool;
extern int *actor_list_count;
Actor *actor_list_at(void *list, int index);
void *memcpy(void *dst, const void *src, unsigned int size);
int actors_serialize(int mode, char *buffer);
int triggers_serialize(int mode, char *buffer);
int trigger_flags_serialize(int mode, unsigned char *buffer);
int actor_serialize(Actor *actor, char *buffer, int mode);
int inventory_serialize(char *buffer, int mode);
int persist_data_size(char *buffer, int size, int mode);
void save_set_load_mode(int mode);
void save_set_section_flag(int unused, int flag);
void save_card_name(int unused, char *name);
char *save_buffer(int *size, int flags);
char *save_named_buffer(int unused, char *name, int *size, int flags);
int save_game_to_memory(int unused, int mode);
extern int voice_owner_counter;
extern int save_load_mode;
extern int save_section_flag;
extern int checkpoint_size;
extern char save_name_buffer[];
extern char checkpoint_image[];
extern char *save_state_names[];
extern char save_name_separator[];
extern int heap_state[];
typedef struct PersistSlot
{
  int state;
  char data[0x6000];
  int size;
} PersistSlot;
extern PersistSlot persist_slots[6];
extern int persist_carried_health;
extern int persist_carried_armour;
extern int persist_carried_armour2;
void save_restore(char *name, int size, int mode);
int stream_read_is_active(void);
void persist_reset(void);
void mem_free_tracked(void *block);
typedef struct MemBlock
{
  struct MemBlock *prev;
  struct MemBlock *next;
  unsigned int size;
  unsigned int data;
} MemBlock;
typedef struct MemTrackRec
{
  unsigned int pointer;
  unsigned int size;
  int layer;
} MemTrackRec;
typedef struct MemState
{
  MemTrackRec *table;
  unsigned int heap_low;
  char unknown_08[4];
  unsigned int total_used;
  unsigned int used[13];
  unsigned int count;
  unsigned int high_water;
  unsigned int count_peak;
  int stack_depth;
  int layer_stack[5];
  MemBlock *main_heap;
  MemBlock *heaps[13];
  char unknown_a0[0x34];
  int layer_counter[13];
  unsigned int peak[13];
  char unknown_13c[4];
  unsigned int fallback_total;
  MemBlock *texture_heap;
} MemState;
extern MemState mem_state;
extern int mem_in_alloc;
extern int mem_hash_shift;
extern int mem_high_water_layer;
extern int mem_current_layer;
extern const char mem_report_format[] __attribute__((section(".data")));
extern char mem_peak_over_mark[] __attribute__((section(".data")));
extern char mem_peak_within_mark[] __attribute__((section(".data")));
void *mem_block_claim(MemBlock *block, unsigned int size, MemBlock **out);
MemBlock *mem_find_free_block(MemBlock *heap, unsigned int size, int align, int unused);
void mem_block_release(MemBlock *block);
void *mem_heap_alloc_zeroed(MemBlock *heap, unsigned int size, int align);
void *mem_heap_free_checked(void *pointer);
void *mem_main_heap_alloc(int size, int align);
void mem_main_heap_free(void *pointer);
void *mem_layer_alloc(int layer, unsigned int size, int align);
void *mem_layer_free(void *pointer);
MemTrackRec *mem_tracking_find(unsigned int pointer, unsigned int key);
void mem_tracking_add(unsigned int pointer, unsigned int size, int layer);
int mem_tracking_remove(unsigned int pointer);
void *mem_alloc_tracked(int size);
unsigned int mem_layer_push(int layer, int a1);
unsigned int mem_layer_pop(int layer);
void *mem_heap_realloc(MemBlock *heap, void *pointer, unsigned int size);
void *mem_heap_calloc(MemBlock *heap, unsigned int count, unsigned int size);
void *mem_main_heap_realloc(void *pointer, int size);
void *mem_main_heap_calloc(int count, int size);
void *mem_layer_realloc(int layer, void *pointer, unsigned int size);
void *mem_layer_calloc(int layer, unsigned int count, unsigned int size);
void *mem_calloc_tracked(int count, int size);
void *mem_alloc_aligned_tracked(int align, int size);
void mem_heap_init(MemBlock *heap, unsigned int size);
MemBlock *mem_layer_create(int layer, unsigned int size, int align);
int mem_probe_largest_heap_size(void);
void mem_system_init(int create_layers);
void mem_layers_reset_for_level(const int *level_sizes);
void mem_hooks_init(void);
void mem_report_usage(void);
typedef struct RenderAllocHooks
{
  void *(*alloc)(unsigned int size);
  void (*release)(void *memory);
  void *(*resize)(void *memory, unsigned int size);
  void *(*alloc_zeroed)(unsigned int count, unsigned int size);
} RenderAllocHooks;
extern RenderAllocHooks render_alloc_hooks __attribute__((section(".data")));
void render_free_texture_chain(MemBlock *chain);
void mem_layer_destroy(int layer);
void render_layers_free(void);
MemBlock *render_layers_reset(int size);
void render_layers_rebuild(void);
extern MemBlock *render_layer_8_heap;
void *menu_alloc(int size);
void mem_free_any(void *pointer);
void *mem_realloc_tracked(void *block, int size);
extern unsigned int clock_last_count;
extern unsigned int clock_elapsed;
unsigned int clock_accumulate_elapsed(void);
struct Actor;
struct ContainerItem;
struct RpAtomic;
extern unsigned int pad_pressed __attribute__((section(".data")));
extern float pad_sticks[3];
extern unsigned int update_counter;
extern int game_sub_mode;
extern int game_state;
extern int checkpoint_present;
int ui_sound_play(int sound);
int sound_stop_all(int a0);
int sound_frame_update(void);
int sound_sync(void);
void screen_push(int screen);
void screen_push_enter(int screen, int a1);
void screen_pop(void);
void screen_pop_to_game(void);
void screen_pop_n(int count);
void screen63_input(void);
void game_over_set(int flag, int reason, int frames);
void game_over_set_state(int r, int g, int b, int frames, int alpha, int hold, int a6);
void level_request(unsigned int level);
int movie_play(const char *name, int a1);
void message_box_set(int first, int second, int third, int fourth, int fifth);
void receipt_set(void *items, int count);
void keypad_setup(struct Actor *target, int code);
typedef struct BannerPanel
{
  int screen;
  int queued;
  unsigned short timer;
  char unknown_0a[0x02];
  int timer_active;
  int closing;
  short position;
  char unknown_16[0x02];
} BannerPanel;
int screen_request_push(BannerPanel *panel, int screen, unsigned short timer, int replace);
void screen_request_close(BannerPanel *panel, int screen);
void death_banner_step(BannerPanel *panel);
typedef struct MenuModelColour
{
  unsigned char *colour;
  unsigned char fade_from;
  unsigned char fade_to;
  unsigned char current;
  unsigned char alpha;
} MenuModelColour;
typedef struct MenuModel
{
  AnimState anim;
  MenuModelColour colours[10];
} MenuModel;
extern MenuModel menu_models[];
MenuModel *menu_model(int index);
MenuModel *hud_object(int index);
void menu_models_start_clips(int first, int last, int slow);
void menu_models_update(int first, int last);
void menu_model_alpha_fade(int index, int fade, unsigned char alpha);
void *model_for_each_material(struct RpAtomic *model, void *data);
void *menu_model_add_material_cb(void *material, MenuModel *model);
void menu_model_matrix_init(void);
RwMatrix *menu_model_matrix(void);
extern unsigned int menu_idle_start;
extern int menu_labels_shown;
extern signed char menu_row;
extern int continue_cursor;
extern unsigned char black_tint[4];
extern int brightness;
extern int continue_open;
extern char attract_movie[];
typedef struct BrightnessMenu
{
  char unknown_00[5];
  signed char level;
  char unknown_06[2];
  int saved;
} BrightnessMenu;
typedef struct SoundMenu
{
  char unknown_00[4];
  signed char row;
  signed char level;
  signed char other;
  char unknown_07;
  int mode;
  int volume;
  int word_10;
} SoundMenu;
typedef struct ControlsMenu
{
  char unknown_00[4];
  signed char row;
  signed char value;
  char unknown_06[2];
  int scheme;
  int vibration_off;
  int arm_toggle;
} ControlsMenu;
typedef struct CardListState
{
  char unknown_00[0x04];
  signed char row;
  signed char choice;
  signed char top;
  char unknown_07[0x29];
} CardListState;
typedef union MenuBlock
{
  unsigned char bytes[0x30];
  BrightnessMenu brightness;
  SoundMenu sound;
  ControlsMenu controls;
  CardListState card_list;
} MenuBlock;
extern MenuBlock menu_block __attribute__((section(".data")));
void continue_screen(void);
void screen33_input(void);
void screen33_enter(void);
void screen33_exit(void);
extern void *automap_camera;
void *automap_camera_init(void *camera);
void *game_alloc(int size);
void *automap_show(void);
void automap_close_reset(void *view);
void automap_clear_flag(void);
void message_box_show(char *text, int a1, int a2, int a3, int a4);
void receipt_show(struct ContainerItem *items, int count);
void keypad_open(struct Actor *target, int code);
extern unsigned char menu_label_colour[4];
extern unsigned char continue_colour[4] __attribute__((section(".data")));
extern int continue_message_id;
extern char continue_messages[];
void screen32_draw(void);
void screen35_draw(void);
int inv_quick_slots_active(void);
typedef struct CardPrompt
{
  int zero;
  int clock;
  char *text;
  int style;
  int third;
  int fourth;
} CardPrompt;
extern CardPrompt card_prompt_state;
extern char *strings_res;
int sceCdReadClock(void *clock);
void screen_sprite_set(int slot, int x0, int y0, int x1, int y1, float u0, float v0, float u1, float v1);
void screen_sprite_draw(int index);
int screen_depth(void);
void card_prompt(char *text, int style, int c, int d);
void screen46_draw(void);
void screen37_input(void);
void screen37_enter(void);
void screen36_enter(void);
void screen36_exit(void);
void screen62_enter(void);
void screen38_input(void);
void screen38_enter(void);
void screen45_input(void);
void screen45_enter(void);
void list_statics_init(void);
void screen46_enter(void);
void screen47_enter(void);
void screen48_enter(void);
void screen50_enter(void);
void screen51_enter(void);
void screen52_enter(void);
void screen53_enter(void);
void screen54_enter(void);
void screen55_enter(void);
void screen56_enter(void);
void screen58_enter(void);
void screen59_enter(void);
void screen60_enter(void);
void screen61_enter(void);
void screen63_enter(void);
void screen64_enter(void);
void screen66_enter(void);
void screen67_enter(void);
void screen68_enter(void);
void screen49_enter(void);
void screen46_input(void);
void screen46_exit(void);
int screen_stack_position_of(int screen);
extern unsigned char screen_count;
extern int screen_top;
extern int screen_stack[];
typedef struct ScreenEntry
{
  void (*draw)(void);
  void (*input)(void);
  void (*enter)(void);
  void (*exit)(void);
  void (*init)(void);
  void (*unknown_14)(void);
  void (*level_setup)(void);
  void (*leave)(void);
  char unknown_20[0x08];
  void (*level_load)(void);
} ScreenEntry;
extern ScreenEntry *screen_table[];
extern int game_over_flag;
extern int game_over_reason;
extern int game_over_frames;
extern int screen_cinematic;
extern int menu_request;
extern int screen_camera_active;
extern int pause_banner_screen;
extern BannerPanel banner_panel;
extern int pad_check_hold;
extern int controller_state;
extern struct Actor *menu_weapon;
extern int skip_trigger;
extern float hud_weapon_timer;
extern float hud_health_timer;
extern struct Actor *hud_last_actor;
extern struct Actor *hud_last_weapon;
extern int hud_last_health;
extern int hud_last_ammo;
typedef struct ScreenTint
{
  unsigned char red;
  unsigned char green;
  unsigned char blue;
  unsigned char alpha;
  unsigned short frames;
  unsigned short alpha_max;
  unsigned short frames_left;
  char unknown_0a[0x02];
  int hold;
  int seventh;
} ScreenTint;
extern ScreenTint screen_tint;
void screen_run_enter(void);
void screen_run_exit(void);
int fade_active(void);
int fade_idle(void);
void screen_fade(float seconds);
int sound_resume_all(int a0);
int sound_pause_all(int a0);
void wait_vblank(void);
extern volatile int vblank_count;
extern int vblank_handler_installed;
void death_push_hook(void);
void hud_death_hide_objects(void);
void screen00_input(void);
void screen00_cb6(void);
void screen00_cb7(void);
void screen05_enter(void);
void screen03_draw(void);
void video_slider_draw(void);
void screen03_input(void);
void screen03_enter(void);
void screen03_exit(void);
void ingame_menu_open(void);
void ingame_menu_close(void);
void ingame_menu_close_on_button(void);
void screen_set_cinematic(int flag);
void screen_flag_aim_fired(void);
void screen_set_camera_active(int flag);
void ingame_menu_set_mode(struct Actor *weapon);
void ingame_menu_set_mode_alt(struct Actor *weapon);
void screen10_input(void);
void screen14_input(void);
void screen30_enter(void);
void screen30_input(void);
void screen31_input(void);
void screen31_enter(void);
void screen32_enter(void);
void screen32_input(void);
void screen32_exit(void);
void screen34_enter(void);
void screen34_input(void);
void screen34_exit(void);
void gamestate00_cb0(void);
void gamestate00_cb3(void);
void death_banner_statics_init(void);
extern char toggle_separator_text[2] __attribute__((section(".data")));
void screen04_draw(void);
void screen04_input(void);
void screen04_enter(void);
void screen04_exit(void);
void screen05_draw(void);
void screen05_input(void);
void screen05_exit(void);
void screen06_draw(void);
void screen06_input(void);
void screen06_enter(void);
void screen06_exit(void);
void audio_sliders_draw(void);
void screen07_input(void);
void screen07_enter(void);
void screen07_exit(void);
void screen08_draw(void);
void view_clear(void);
void screen08_input(void);
typedef struct ControlsRow
{
  int x;
  int y;
} ControlsRow;
extern ControlsRow controls_rows[14];
extern char *controls_row_prefixes[14];
extern int *controls_scheme_actions[3];
extern char controls_action_names[];
void controls_rows_draw(void);
extern char controls_scheme_names[];
void screen07_draw(void);
void screen42_draw(void);
void screen42_input(void);
extern unsigned int hud_reticle_frame;
extern int hud_panel_last_health;
extern int hud_panel_last_charges;
extern int hud_panel_timer;
extern int hud_pulse_phase;
extern int hud_pulse_step;
extern int hud_flash_left;
extern int hud_flash_phase;
void hud_fade_colour(int object, int *target, int steps);
void hud_lerp_colour(float amount, unsigned char *from, unsigned char *to, int object, int pulse, int update_sprite, unsigned char *out);
void ui_camera_begin(int a0, int a1, int a2, int a3, int a4);
void hud_end(void);
void gs_reg_set(int setting, int value);
void hud_scope_draw(void);
void hud_scope_alt_draw(void);
void hud_missile_draw(void);
void hud_reticle_project(void);
void hud_reticle_draw(void);
void hud_panel_draw(int a0);
void screen00_draw(void);
int hud_panel_fade(void);
extern unsigned char hud_ammo_colour[4] __attribute__((section(".data")));
int hud_weapon_flash(int object);
void hud_weapon_flash_set(int object, int on, unsigned char steps);
extern unsigned char hud_health_colour_full[4];
extern unsigned char hud_health_colour_low[4];
extern unsigned char hud_armour_colour[4];
extern unsigned char minigame_track_colour[4] __attribute__((section(".data")));
extern unsigned char minigame_frame_colour[4] __attribute__((section(".data")));
extern unsigned char minigame_zone_colour[4] __attribute__((section(".data")));
extern unsigned char minigame_cursor_colour[4] __attribute__((section(".data")));
extern int minigame_button_sprite;
void hud_health_draw(float y);
void hud_armor_draw(float y);
void hud_email_icon_draw(float y);
void hud_weapon_draw(float y);
void hud_health_frame_draw(float y);
void hud_minigame_draw(void);
extern unsigned char *scope_power_materials[8];
extern unsigned char *scope_bearing_materials[12];
extern int scope_power_geometry;
extern int scope_bearing_geometry;
extern int scope_ring_geometry;
extern unsigned char *scope_ring_material;
extern unsigned char scope_transparent_colour[4];
extern unsigned char scope_opaque_colour[4];
extern unsigned char *missile_spinners[12] __attribute__((section(".data")));
extern unsigned char *missile_centre_ring;
extern unsigned char *missile_pointer;
extern unsigned char *missile_outer_ring;
extern unsigned char *missile_inner_ring;
extern int missile_dim_alpha;
extern int missile_bright_alpha;
void missile_heading_lamps(int selected, float blend);
void missile_lock_lamps(int locked, float progress);
void missile_range_lamp(float range);
void hud_missile_models_draw(void);
void hud_scope_models_draw(void);
void scope_ready_bar(float fill);
void scope_offset_gauge(float offset);
void scope_centre_lamp(int on, float offset);
void hud_scope_alt_models_draw(void);
extern void *scope_alt_shaft;
typedef struct ScopeView
{
  char unknown_00[0x50];
  float range;
  struct Actor *target;
  char unknown_58[0x04];
  float zoom;
  char unknown_60[0x04];
  float angle_a;
  float angle_b;
  float ready;
} ScopeView;
extern ScopeView scope_view;
void text_draw_hud_string(char *text, int x, int y, unsigned char *colour, int a4);
void sway_add_scope(void *clump, void *shaft, float a, float b, float c);
void sway_apply_scope(void *clump);
typedef struct Glyph
{
  float u0;
  float v0;
  float u1;
  float v1;
  int width;
  int height;
  int width2;
  int height2;
} Glyph;
typedef struct Font
{
  char unknown_00[0x10];
  int line_height;
  char unknown_14[0x08];
  Glyph glyphs[200];
} Font;
extern Font *font_table;
extern unsigned char font_current;
int text_code_advance(char c);
int text_line_height(void);
char *text_measure_words(char *text, unsigned short *width, int measure_trailing_spaces, float scale);
char *text_layout_measure(char *text, unsigned short limit, unsigned short *width, float scale);
int text_measure_height(char *text, int width);
typedef struct 
{
  short x;
  short y;
} TextPos;
int text_align_width(TextPos pos, int mode);
typedef struct TextLine
{
  char *text;
  char unknown_04[0x04];
  int id;
  char unknown_0c[0x30];
} TextLine;
extern TextLine *text_lines;
extern int text_line_count;
int language_get(void);
char *inner_thought_find(int id);
void text_set_clip(int x, int y, int height, int width);
void text_from_fb_x(int x, int y);
char *text_layout(char *text, int a1, int mode, int a3, void *raster, float scale);
extern short text_clip_left;
extern short text_clip_right;
extern short text_clip_top;
extern short text_clip_bottom;
extern short text_clip_saved_top;
extern short text_clip_saved_left;
extern short text_clip_saved_bottom;
extern short text_clip_saved_right;
typedef struct TextClipState
{
  short top;
  short left;
  short bottom;
  short right;
} TextClipState;
extern short text_pen_x;
extern short text_pen_y;
extern int text_held_pending;
extern int text_held_scheme;
extern int text_held_active;
extern unsigned char glyph_codes[] __attribute__((section(".data")));
typedef struct PadGlyphRow
{
  signed char glyph;
  char unknown_01[3];
} PadGlyphRow;
extern PadGlyphRow *pad_glyph_rows[] __attribute__((section(".data")));
int text_font_texture(int glyph);
void text_draw_glyph(char c, void *raster);
void text_layout_lines(char c, int a1, float scale);
void text_draw_aligned(char *text, void *raster, int mode);
typedef struct TextColour
{
  unsigned char r;
  unsigned char g;
  unsigned char b;
  unsigned char a;
} TextColour;
extern TextColour text_default_colour __attribute__((section(".data")));
extern TextColour text_current_colour;
extern TextColour text_layout_held_colour;
typedef struct TextPen
{
  unsigned short x;
  unsigned short y;
} TextPen;
void text_draw_run(char *text, char *end, void *raster, int width, int mode, TextPen pen, float scale);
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
extern int cinematic_mode;
extern float letterbox_amount;
extern float fade_time_left;
extern int fade_out;
extern float fade_total;
void fade_draw(void);
extern int cinematic_input_allowed;
extern int stick_frame_side;
extern unsigned char fog_colour[3];
extern float fog_far;
extern float fog_near;
void screen_fog_apply(void);
void letterbox_draw(float amount, float total);
typedef struct RingFxParticle
{
  float x;
  char unknown_04[0x04];
  float z;
  char unknown_0c[0x04];
  int angle;
  float speed;
  float size;
  char unknown_1c[0x04];
} RingFxParticle;
typedef struct RingFxView
{
  float progress;
  float fade;
  int count;
  char unknown_0c[0x04];
  float origin[3];
  char unknown_1c[0x04];
  RingFxParticle particles[10];
} RingFxView;
typedef union RingFx
{
  char unknown_00[0x160];
  RingFxView v;
} RingFx;
extern RingFx ring_fx_slots[4];
extern int ring_fx_mask;
void ring_fx_advance(RingFx *slot);
typedef struct RingFxVertex
{
  RwV3d position;
  unsigned char colour[4];
  char unknown_10[0x0c];
  float u;
  float v;
} RingFxVertex;
extern RingFxVertex ring_fx_vertices[4];
void ring_fx_clear(void);
void ring_fx_draw_quads(RingFx *slot);
void ring_fx_draw_jump(void);
void ring_fx_draw(void);
void ring_fx_update(void);
extern RwV3d static_view_up __attribute__((section(".data")));
extern RwV3d static_view_at __attribute__((section(".data")));
extern RwV3d static_view_position __attribute__((section(".data")));
extern RwV3d static_view_zero_a __attribute__((section(".data")));
extern RwV3d static_view_zero_b __attribute__((section(".data")));
extern RwV3d static_view_zero_c __attribute__((section(".data")));
extern RwV3d static_view_down __attribute__((section(".data")));
void static_view_frame_init(void);
void ring_fx_statics_init(void);
typedef struct ScreenStatic
{
  int id;
  float corner_a[2];
  float corner_b[2];
  int mode;
  float strength;
} ScreenStatic;
extern ScreenStatic screen_static;
void static_reset(void);
void static_draw(void);
typedef struct MotionBlur
{
  int active;
  float target;
  float from;
  float current;
  float duration;
  float duration_copy;
  struct RwRaster *raster;
} MotionBlur;
extern MotionBlur motion_blur;
typedef struct MotionBlurVertex
{
  float x;
  float y;
  float z;
  float near_plane;
  float u;
  float v;
  float inverse_near;
  float unknown_1c;
  float colour[4];
  float unknown_30[4];
} MotionBlurVertex;
extern MotionBlurVertex motion_blur_quad[4];
extern short motion_blur_quad_indices[6];
void motion_blur_build_quad(void *view, const int *rect);
typedef struct MotionBlurColour
{
  unsigned char red;
  unsigned char green;
  unsigned char blue;
  unsigned char alpha;
} MotionBlurColour;
void motion_blur_draw_quad(int raster, MotionBlurColour colour);
void motion_blur_update(void);
void text_set_colour(const unsigned char *colour);
void text_colour(unsigned char *out, int a1);
extern unsigned char text_colour_bright[4];
extern unsigned char text_colour_dim[4];
void ui_model_render(void *matrix, void *clump, int a2);
void frame_assign_matrix(RwMatrix *out, RwMatrix *source);
extern RwRGBA screen_line_colour __attribute__((section(".data")));
void screen_line_draw(int x0, int y0, int x1, int y1, const unsigned char *colour);
void screen_rect_draw(int texture, int x0, int y0, int x1, int y1, float u0, float v0, float u1, float v1, const void *colour);
void screen_quad_draw_points(int *texture, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, const unsigned char *colour, float u0, float v0, float u1, float v1);
void screen_quad_draw_textured(int texture, RwV3d *p0, RwV3d *p1, RwV3d *p2, RwV3d *p3, const unsigned char *colour, float u0, float v0, float u1, float v1);
void screen_rect_outline(int x0, int y0, int x1, int y1, const unsigned char *colour);
void screen_rect_fill_lines(int x0, int y0, int x1, int y1, const unsigned char *colour);
extern RwIm2DVertex screen_line_vertices[2] __attribute__((section(".data")));
typedef struct MenuPageModel
{
  int model;
  char unknown_04[0xdc];
} MenuPageModel;
typedef struct MenuPageText
{
  char *text;
  short x;
  short unknown_06;
  short y;
  short unknown_0a;
} MenuPageText;
extern MenuPageModel menu_tab_models[];
extern MenuPageText menu_tab_texts[];
extern MenuPageModel menu_automap_models[];
extern MenuPageModel menu_page_models[][20] asm("menu_automap_models") __attribute__((section(".data")));
extern MenuPageText menu_automap_texts[];
extern MenuPageModel menu_combine_models[];
extern MenuPageText menu_combine_texts[];
extern MenuPageModel menu_items_models[];
extern MenuPageText menu_items_texts[];
extern MenuPageModel menu_weapons_models[];
extern MenuPageText menu_weapons_texts[];
extern MenuPageModel menu_journal_models[];
extern MenuPageText menu_journal_texts[];
extern MenuPageText menu_quick_slot_texts[];
extern int quick_slot_weapons[3];
extern char *quick_slot_empty_labels[3];
void screen22_draw(void);
void inventory_combine_page_draw(void);
void inv_items_draw(void);
void inv_weapons_draw(void);
extern char inv_rounds_format[] __attribute__((section(".data")));
extern char menu_row_names[];
void menu_draw(void);
void screen65_draw(void);
extern unsigned char slider_tick_colour[4] __attribute__((section(".data")));
void checkpoint_notice_draw(void);
void screen_tint_draw(int a0);
void screen_tint_hold_draw(void);
int fade_level(void);
void hud_boss_bar_draw(void);
void frontend_draw(void);
extern char insert_movie_text[];
extern char angle_debug_format[];
void text_draw_menu_string(const char *text, int x, int y, int a3);
typedef struct DebugMenuCount
{
  int count;
  int unused;
} DebugMenuCount;
extern DebugMenuCount debug_menu_counts[];
typedef struct DebugMenuList
{
  int *ids;
  int count;
} DebugMenuList;
extern DebugMenuList debug_menu_lists[1];
extern char *debug_menu_names[];
extern char version_text[];
extern char debug_blank_text[];
extern unsigned char debug_menu_colour[4] __attribute__((section(".data")));
extern char debug_row_format[];
void frontend_debug_text_draw(void);
extern RwMatrix hud_reticle_matrix;
typedef struct MenuModelBlock
{
  char unknown_0000[22896];
  RwMatrix matrix;
} MenuModelBlock;
extern MenuModelBlock menu_model_block;
extern float hud_reticle_x __attribute__((section(".data")));
extern float hud_reticle_y;
extern float hud_reticle_z;
extern float hud_reticle_closed;
extern int hud_reticle_clip_started;
void anim_reticle_pose(float closed, MenuModel *model, int a1);
extern void *ui_saved_raster_a;
extern void *ui_saved_raster_b;
extern void *ui_saved_colour_raster;
extern void *ui_saved_depth_raster;
extern int ui_raster_swapped;
extern int ui_raster_replaced;
extern RwV2d ui_saved_view_window;
extern RwV2d ui_saved_view_offset;
extern void *ui_saved_frame;
extern void *ui_world;
extern void *ui_saved_world;
extern void *ui_light;
extern void *current_world __attribute__((section(".data")));
extern Camera ui_saved_camera;
extern RwRGBAReal ui_light_colour;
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
typedef struct CheatEntry
{
  char unknown_00[0x28];
  void (*action)(void);
} CheatEntry;
typedef struct CheatInput
{
  unsigned int presses[10];
  char unknown_28[0x04];
  int matched;
  int state;
  int count;
  int armed;
  CheatEntry *entries[1];
} CheatInput;
extern unsigned int pad_buttons_high;
extern unsigned long long pad_word64 asm("pad_buttons") __attribute__((section(".data")));
extern CheatEntry cheat_table[10] __attribute__((section(".data")));
void cheat_register(CheatInput *cheat);
int cheat_input(CheatInput *cheat);
int cheat_match(CheatInput *cheat);
void cheat_reset(CheatInput *cheat);
void cheat_clear_presses(CheatInput *cheat);
int cheat_weapon_held(int index);
void cheat_refill_armor(void);
void cheat_refill_health(void);
void cheat_rifle_mod_chips(void);
void cheat_pulse_rifle_mod_chips(void);
void cheat_shotgun_mod_chips(void);
void cheat_repeater_rifle_mod_chips(void);
void cheat_assault_rifle_mod_chips(void);
void cheat_bolt_thrower_mod_chips(void);
void cheat_play_movies(void);
void cheat_play_credits(void);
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
extern unsigned char impact_colour_a[4] __attribute__((section(".data")));
extern unsigned char impact_colour_b[4] __attribute__((section(".data")));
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
int line_of_sight(Actor *from, Actor *to, int a2, int a3);
int actor_can_target(float max_distance, Actor *self, Actor *target, float *distance, unsigned int flags);
int actor_point_in_facing_cone(float angle, Actor *viewer, RwV3d *point, int *behind);
Actor *actor_find_target(Actor *self, int cls, Actor *prefer, int flag, float angle, float range);
int actor_in_view_cone(float angle, Actor *viewer, Actor *target, int *behind);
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
typedef struct InventoryMenu
{
  short item_index;
  short weapon_index;
  short part_count;
  short part_index[2];
  char unknown_0a[0x02];
  int part_kind[2];
  char unknown_14[0x02];
  short item_scroll;
  short weapon_scroll;
  char unknown_1a[0x06];
  float item_slide;
  float weapon_slide;
} InventoryMenu;
extern InventoryMenu inventory_menu;
typedef struct MenuView
{
  char unknown_00[0x40];
  int page;
  int choice;
  char unknown_48[0x08];
} MenuView;
int inv_description_active(void);
void inventory_list_rows(int *list);
void inventory_cursor_reset(void);
int inventory_use_selected(void);
void inventory_set_weapon_cursor(int order);
void inventory_equip_selected_weapon(void);
void inventory_weapons_refresh(void);
int inventory_select_item(Actor *item);
int inv_items_input(void);
int inv_combine_input(void);
int inv_combine_accept(void);
void inventory_combine_attempt(void);
extern int combine_limit_reached;
extern int combine_merge_failed;
extern char upgrade_value_format[] __attribute__((section(".data")));
void inv_info_draw(void);
int inv_weapons_input(void);
void inventory_draw_hook(int a0);
extern int inventory_draw_arg __attribute__((section(".data")));
void screen10_draw(void);
void screen24_input(void);
void screen25_input(void);
void screen26_input(void);
void screen24_enter(void);
void screen25_enter(void);
void screen26_enter(void);
void screen27_enter(void);
void screen27_input(void);
void screen28_enter(void);
void screen28_input(void);
void screen29_enter(void);
void screen29_input(void);
void screen16_input(void);
void screen16_enter(void);
void screen10_enter(void);
void screen10_exit(void);
void screen10_cb4(void);
extern char *inventory_help_text;
extern int string_offset_from_88;
extern int string_offset_from_d6;
extern int string_offset_from_fe;
extern int string_offset_from_105;
extern int string_offset_from_10a;
extern int string_offset_from_11f;
extern int string_offset_from_135;
char *string_lookup(void *table, int id);
extern char *goal_texts_slot2[];
extern char *goal_texts_slot3[];
extern char *goal_texts_slot4[];
extern char *goal_texts_slot5[];
extern char *goal_texts_slot6[];
extern char *goal_texts_slot7[];
extern char *goal_texts_slot8[];
extern char *goal_texts_slot9[];
extern char *string_table_3bd688[];
extern char *string_table_3bdab8[];
extern char *string_table_3bdaf8[];
extern char *string_table_3bdb10[];
extern char *string_table_3bdb28[];
extern char *string_table_3bdb50[];
void strings_table_init(void);
void strings_chapter_offsets(void);
void strings_load(void);
void strings_level_table_clear(void);
typedef struct LevelTextRecord
{
  int draw_flag_0;
  int draw_flag_4;
  signed char alpha_1;
  char unknown_09[3];
  int vertex_count;
  int index_count;
  void **raster_slot;
  void *image;
  void *buffer;
  short *indices;
  RwV3d sphere_centre;
  float sphere_radius;
} LevelTextRecord;
extern LevelTextRecord level_text_records[];
extern char *strings_file_buffer;
typedef struct AutomapPart
{
  unsigned short *indices;
  int count;
  void *material;
} AutomapPart;
typedef struct AutomapRoom
{
  int id;
  unsigned short first_part;
  unsigned short end_part;
} AutomapRoom;
typedef struct AutomapCell
{
  unsigned short first;
  unsigned short end;
} AutomapCell;
typedef struct AutomapTriangle
{
  unsigned short vertex[3];
  short material;
} AutomapTriangle;
typedef struct AutomapGeometry
{
  char unknown_00[0x20];
  void **materials;
  char unknown_24[0x08];
  AutomapTriangle *triangles;
  unsigned char (*colours)[4];
} AutomapGeometry;
typedef struct AutomapFloor
{
  AutomapCell cells[10][10];
  float origin_x;
  float origin_z;
  float cell_width;
  float cell_height;
  unsigned short *cell_triangles;
  float min_x;
  float max_x;
  float min_z;
  float max_z;
  unsigned short vertex_count;
  char unknown_1b6[0x02];
  RpAtomic *object;
  AutomapGeometry *geometry;
  RwV3d *vertices;
  char unknown_1c4[0x04];
  unsigned int *explored;
  AutomapRoom *rooms;
  AutomapPart **parts;
  unsigned short room_count;
  char unknown_1d6[0x02];
  struct AutomapSection *section;
} AutomapFloor;
extern AutomapFloor automap_floors[];
extern float automap_scale;
extern int automap_room_id;
extern float automap_pan_x;
extern float automap_pan_y;
extern int automap_opened __attribute__((section(".data")));
extern int automap_floor_index;
extern AutomapFloor *automap_floor;
typedef struct AutomapNode
{
  void *data;
  struct AutomapNode *next;
} AutomapNode;
typedef struct AutomapList
{
  int count;
  int (*compare)(void *, void *);
  void (*free_cb)(void *);
  AutomapNode *head;
  AutomapNode *tail;
} AutomapList;
extern AutomapList automap_states;
typedef struct AutomapLegend
{
  char *name;
  char *text;
  int index_a;
  int index_b;
} AutomapLegend;
typedef struct AutomapLabel
{
  char *name;
  char unknown_04[0x0c];
  RwV3d position;
  char unknown_1c[0x04];
  int index;
  char unknown_24[0x0c];
} AutomapLabel;
typedef struct AutomapSection
{
  int state;
  unsigned short vertex_count;
  char unknown_06[0x02];
  unsigned int *explored;
  AutomapList *legend;
  AutomapList *labels;
  AutomapList *locks;
  signed char floor_count;
  char unknown_19[0x27];
} AutomapSection;
extern int automap_loaded;
void automap_free_sections(void *sections);
int automap_state_compare(void *a, void *b);
int automap_lock_compare(void *a, void *b);
int automap_floor_for_player(void);
AutomapRoom *automap_find_room_by_id(int id);
void automap_room_at_player(void);
void automap_paint(void);
void automap_reset_cache(void);
void automap_free_room_buffers(void);
void automap_load(void);
int automap_name_empty(char **record, const char *name);
void automap_label(int id, int kind, RwV3d *position);
void automap_add_lock(RwV3d *position);
void list_free_all(AutomapList *list);
void list_init(AutomapList *list, void (*free_cb)(void *), int (*compare_cb)(void *, void *));
int list_add(AutomapList *list, AutomapNode *after, void *item);
int list_remove(AutomapList *list, AutomapNode *prev, void **data_out);
void *list_find(AutomapList *list, void *key);
extern char automap_label_names[];
extern char automap_legend_names[];
void automap_reveal(void);
void automap_explore(void);
void automap_open(void);
void automap_input(void);
void automap_floor_sync(void);
int automap_persist_save(char *buffer);
int automap_persist_load(char *buffer);
int automap_persist(int flags, char *buffer);
unsigned int adler32(unsigned int adler, const void *data, int length);
void automap_remove_lock(RwV3d *position);
void automap_locks_draw(AutomapList *list);
void automap_legend_draw(AutomapList *list);
void automap_label_draw(char *text, RwV3d *position);
void automap_labels_draw(AutomapList *list);
typedef struct SceDmaChan
{
  unsigned int chcr;
  char unknown_04[0x1c];
} SceDmaChan;
SceDmaChan *sceDmaGetChan(int channel);
void sceDmaSend(SceDmaChan *channel, void *tag);
int sceDmaSync(SceDmaChan *channel, int mode, int timeout);
typedef struct AutomapColour
{
  unsigned char red;
  unsigned char green;
  unsigned char blue;
  unsigned char alpha;
} AutomapColour;
typedef struct AutomapSurface
{
  float ambient;
  float specular;
  float diffuse;
} AutomapSurface;
typedef struct AutomapMaterial
{
  char unknown_00[0x04];
  AutomapColour colour;
  char unknown_08[0x04];
  AutomapSurface surface;
} AutomapMaterial;
typedef struct AutomapFloorTable
{
  AutomapFloor floors[11];
  float scale;
  int room_id;
  float pan_x;
  float pan_y;
  int opened;
  int floor_count;
  int floor_index;
  AutomapFloor *floor;
} AutomapFloorTable;
extern AutomapFloorTable automap_floor_table;
extern char automap_render_init_packet[];
void automap_init_render_state(void);
void *automap_material_whiten(AutomapMaterial *material);
AutomapPart *automap_paint_vertices(AutomapPart *mesh, int unused, AutomapGeometry *geometry);
AutomapPart *automap_mesh_count(AutomapPart *mesh, int unused, int *count);
void automap_list_init_empty(void);
void automap_save_vertex_colours(void);
void automap_state_drop(void);
void automap_state_restore(int state);
void automap_restore_vertex_colours(void);
typedef struct AutomapMorphTarget
{
  char unknown_00[0x14];
  RwV3d *vertices;
} AutomapMorphTarget;
typedef struct AutomapGeometryMorphs
{
  char unknown_00[0x68];
  AutomapMorphTarget *morph_targets;
} AutomapGeometryMorphs;
void automap_load_floor_geometry(void);
void automap_build_grid(void);
void automap_build_rooms(void);
int automap_segments_cross(RwV2d *a0, RwV2d *a1, RwV2d *a2, RwV2d *a3);
typedef struct AutomapRoomBuild
{
  AutomapRoom *rooms;
  AutomapPart **parts;
  unsigned short room_count;
  unsigned short part_count;
} AutomapRoomBuild;
AutomapPart *automap_room_mesh_match(AutomapPart *mesh, int unused, AutomapRoomBuild *build);
int automap_tri_box(RwV3d *a, RwV3d *b, RwV3d *c, RwV2d *box_min, RwV2d *box_max);
extern int tri_box_corner_hits;
extern int tri_box_edge_hits;
extern int tri_box_contain_hits;
extern int tri_box_misses;
int automap_state_find(int state, AutomapNode **out);
void automap_restore_level_marker(int state, AutomapNode **out);
void automap_restore_section_saved(int state, AutomapSection *saved, AutomapSection *sections, int floor);
void automap_restore_section_new(int state, AutomapSection *sections, int floor);
void automap_restore_sections(int state, AutomapNode *node, AutomapNode *old);
void automap_restore_visited(int state, AutomapNode *node);
void automap_free_item(void *item);
void automap_free_item_labels(void *item);
void automap_free_item_none(void *item);
extern CheatInput *menu_cheat;
extern int menu_wait_cinematic;
extern int journal_state_flag;
extern int menu_screen_up __attribute__((section(".data")));
void *menu_object_reset(void *object);
typedef struct MenuViewState
{
  int clip;
  int zero_04;
  int zero_08;
  int zero_0c;
  int mode;
  int one_14;
  int one_18;
  int zero_1c;
  int zero_20;
  int zero_24;
  char unknown_28[0x08];
  RwV3d origin;
  char unknown_3c[0x04];
  float zero_40;
  char unknown_44[0x04];
  float scale_48;
  float scale_4c;
  int zero_50;
  int zero_54;
  char unknown_58[0x08];
  int zero_60;
} MenuViewState;
extern MenuViewState menu_view_state;
void menu_view_init(void);
struct Actor *ingame_menu_mode(void);
void ingame_menu_input(MenuView *view);
void ingame_menu_input_goals_tab(MenuView *view);
void ingame_menu_models_init(MenuView *view);
void ingame_menu_nothing(MenuView *view);
void ingame_menu_text_init(MenuView *view);
void screen09_cb6(void);
void screen09_cb7(void);
void screen12_cb4(void);
void screen17_draw(void);
void screen19_draw(void);
void screen19_input(void);
void screen19_enter(void);
void screen20_draw(void);
void screen20_input(void);
void screen20_enter(void);
void ingame_menu_input_automap_tab(MenuView *view);
void ingame_menu_input_journal_tab(MenuView *view);
void ingame_menu_draw(MenuView *view);
void automap_open_screen(MenuView *view);
void ingame_menu_tabs_draw(MenuView *view);
void automap_page_draw(MenuView *view);
void ingame_menu_combine_tab_draw(MenuView *view);
void ingame_menu_items_tab_draw(MenuView *view);
void ingame_menu_weapons_tab_draw(MenuView *view);
void ingame_menu_journal_tab_draw(MenuView *view);
void ingame_menu_goals_tab_draw(MenuView *view);
void inv_quick_slots_draw(MenuView *view);
void screen09_draw(void);
void screen18_draw(void);
static unsigned char text_colour_bright[4] = {0};
static unsigned char text_colour_dim[4] = {0};
inline static MenuPageModel *page_models(int page)
{
  return &menu_automap_models[page * 20];
}

void ingame_menu_journal_tab_draw(MenuView *view)
{
  RwMatrix place;
  int i = 0;
  MenuPageModel (*new_var)[20];
  unsigned char *pen;
  matrix_identity(&place);
  while (menu_page_models[5][i].model != 0)
  {
    int id;
    if (i < 2)
    {
      menu_model_alpha_fade(menu_page_models[5][i].model, 64, 25);
    }
    else
      if (i == 2)
    {
      menu_model_alpha_fade(menu_page_models[5][2].model, -1, 25);
    }
    new_var = menu_page_models;
    id = new_var[5][i].model;
    if (id == 0x194)
    {
      place.pos.y = 0.07f;
      place.pos.z = -0.44f;
      ui_model_render(&place, model_records[0x194].clump, 1);
    }
    else
      if (id == 0x17f)
    {
      place.pos.x = -0.055f;
      place.right.x = 1.22f;
      place.pos.y = 0.0f;
      ui_model_render(&place, model_records[0x17f].clump, 1);
    }
    else
    {
      ui_model_render(view, (model_records + id)->clump, 1);
    }
    i++;
  }

  i = 0;
  if (menu_automap_texts[90].text == 0)
  {
    return;
  }
  pen = ((unsigned char *) (&menu_automap_texts[90])) + 8;
  do
  {
    font_current = 0;
    text_set_clip(10, 10, 438, 630);
    text_set_colour(text_colour_bright);
    if (i <= 0)
    {
      text_set_colour(text_colour_dim);
    }
    i++;
    text_from_fb_x(*((short *) (pen - 4)), *((short *) pen));
    text_layout(*((char **) (pen - 8)), 0, 0, 0, 0, 1.0f);
    pen += 12;
  }
  while ((*((char **) (pen - 8))) != 0);
}
