/* creature_self_destruct: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/creature_self_destruct.c has 4.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void creature_self_destruct(Creature *creature)
{
  Frame F __attribute__((aligned(16)));
  char *d = ((char *) ((Actor *) creature)) + 0x168;
  Creature *old;
  Actor *blast;
  DeadFade *fade;
  RwV3d *src;
  RwV3d *src2;
  Mat8 *m;
  float zero;
  float one;
  float tenth;
  RwV3d *at;
  float height;
  float radius;
  int slot;
  int sec;
  int cnt99;
  int cnt255;
  int mid_colour;
  int high_colour;
  float new_var;
  actor_disable_gravity((Actor *) creature);
  creature->held[4] = 0;
  if (creature->target)
  {
    actor_send_message(creature->target, (Actor *) creature, 0x4a, 0, 0);
  }
  old = (Creature *) creature_blast_slots[creature_blast_next].active;
  if (old)
  {
    old->partner = 0;
    old->flags &= ~0x1000000;
  }
  ((Creature *) (((char *) d) - 0x168))->partner = (int *) (&creature_blast_slots[creature_blast_next]);
  anim_pose_bounds(creature->anim, &F.pmin, &F.pmax);
  height = 1.5f * (F.pmax.y - F.pmin.y);
  src = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
  F.pos.x = src->x;
  F.pos.y = src->y;
  F.pos.z = src->z;
  actor_joint_world_position((Actor *) creature, 1094, &F.pos);
  m = (creature->attach) ? ((Mat8 *) path_point_position(creature->attach)) : ((Mat8 *) (&creature->back_axis));
  F.matrix = *m;
  memset((char *) (&F.data), 0, 52);
  zero = 0.0f;
  one = 1.0f;
  tenth = 0.1f;
  sec = *((int *) (((char *) ((Creature *) (((char *) d) - 0x168))) + 0x16c));
  F.data.word_14 = 0x131234;
  cnt255 = 255;
  F.data.word_18 = cnt255;
  *((float *) (&F.data.word_2c)) = 0.00166666671f;
  cnt99 = 99;
  F.data.word_1c = zero;
  F.data.word_20 = tenth;
  F.data.word_24 = 0;
  F.data.word_28 = one;
  F.data.word_30 = one;
  blast = actor_create(0x19, 99, &F.pos, (RwMatrix *) (&F.matrix), (F.data.section = sec, F.data.word_0c = cnt99, (char *) (&F.data)), 0, 0);
  fade = (DeadFade *) ((Creature *) (((char *) d) - 0x168))->partner;
  radius = *((float *) (((char *) creature) + 0x130));
  at = &F.floor_at;
  fade->rate = 0.015f;
  fade->depth = height;
  fade->progress = zero;
  *((void **) (&fade->active)) = (void *) creature;
  blast->flags &= ~8;
  F.floor_at.x = F.pos.x;
  F.floor_at.y = F.pos.y;
  new_var = 0.33333334f;
  F.floor_at.z = F.pos.z;
  fade->base_y = collision_floor_height_below(at, 0, 10.0f);
  fade->actor = blast;
  actor_play_sound(243, (Actor *) creature, 0, zero, zero, 0);
  *((float *) (((char *) blast) + 0x190)) = radius;
  slot = ((Creature *) (((char *) d) - 0x168))->death_effect;
  creature_blast_next = (creature_blast_next + 1) % 16;
  if (slot)
  {
    fade->rate = fade->rate + fade->rate;
    ((int (*)(Actor *, int, RwV3d *, int, int, float)) effect_start)((Actor *) creature, slot, &F.pos, 0, 0, zero);
  }
  else
  {
    float px;
    float ax;
    float py;
    float ay;
    float az;
    float pz;
    float bx;
    float by;
    float bz;
    float cx;
    float cy;
    float cz;
    F.floor_at.x = zero;
    at->y = one;
    F.floor_at.z = zero;
    F.v1.x = zero;
    F.v1.y = new_var;
    F.v1.z = zero;
    F.v2.x = zero;
    F.v2.y = tenth;
    F.v2.z = zero;
    mid_colour = 0x28;
    high_colour = 0xc0;
    F.colour.b[2] = mid_colour;
    F.colour.b[3] = high_colour;
    F.colour.b[1] = 5;
    F.colour.b[0] = 5;
    F.faded_colour = F.colour;
    F.faded_colour.b[3] = 0x80;
    src2 = (creature->attach) ? (actor_target_position(creature->attach)) : (&creature->pos);
    px = src2->x;
    *((volatile float *) (&F.src_pos.x)) = px;
    ax = F.v1.x;
    py = src2->y;
    *((volatile float *) (&F.src_pos.y)) = py;
    ay = F.v1.y;
    az = F.v1.z;
    pz = src2->z;
    bx = F.v2.x;
    by = F.v2.y;
    bz = F.v2.z;
    cx = F.floor_at.x;
    cy = F.floor_at.y;
    cz = F.floor_at.z;
    F.src_pos.z = pz;
    F.src_pos.y = py - 0.5f;
    F.blast_pos.x = px;
    F.blast_pos.y = py - 0.5f;
    F.blast_pos.z = pz;
    F.v1_copy.x = ax;
    F.v1_copy.y = ay;
    F.v1_copy.z = az;
    F.v2_copy.x = bx;
    F.v2_copy.y = by;
    F.v2_copy.z = bz;
    F.v3_copy.x = cx;
    F.v3_copy.y = cy;
    F.v3_copy.z = cz;
    F.colour_copy = F.colour;
    F.faded_copy = F.faded_colour;
    ((ExplosionSpawn4) explosion_spawn)(radius, 2.25f, 5.5f, &F.blast_pos, 4, &F.v1_copy, &F.v2_copy, *((Colour4 *) ((char *) (&F.colour_copy))), *((Colour4 *) ((char *) (&F.faded_copy))), &F.v3_copy, 0, 0);
  }
}
