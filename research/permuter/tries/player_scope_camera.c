/* player_scope_camera: decomp-permuter's try (2026-11-22): 25 words differ from the original's, where src/player_scope_camera.c has 29.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
int player_scope_camera(float fov, int zoom, int buttons)
{
  Actor *missile = (Actor *) zoom;
  register char *md asm("$20") = ((char *) missile) + 0x168;
  register RwV3d *mpos asm("$19");
  RwV3d *fp;
  float qy;
  int btns = buttons;
  float eye[4];
  float look[4];
  float probe[4];
  RwMatrix m;
  RwMatrix *pm;
  float vel[4];
  float cam[4];
  float fwd[4];
  RwV3d *q;
  float *ps;
  register float qx3 asm("$f1");
  float *sf;
  float *sv;
  float yaw_in;
  float pitch_in;
  float turn;
  float f;
  float ground;
  register float speed asm("$f4");
  float speed2;
  float p0;
  float p1;
  float p2;
  float pf;
  int i;
  if (missile_start_done == 0)
  {
    float zero = 0.0f;
    missile_start_velocity.y = zero;
    missile_start_velocity.x = zero;
    missile_start_done = 1;
    missile_start_velocity.z = zero;
  }
  if (player_scope_pending_end == 0)
  {
    Actor *owner;
    float e0;
    register float e2 asm("$f2");
    RwV3d *pq0;
    float ground0;
    RwV3d *eo;
    camera_last_class = 67;
    default_view_window = game_camera.fov;
    player_scope_pending_end = 1;
    missile_turn = 0.0f;
    missile_flag_78c = 0;
    eo = (RwV3d *) eye;
    asm("" : "=r"(eo) : "0"(eo), "r"(&game_camera));
    camera_eye_position(eo, &game_camera);
    asm volatile("" : : : "memory");
    scope_saved_eye.x = eye[0];
    scope_saved_eye.y = eye[1];
    scope_saved_eye.z = eye[2];
    matrix_copy(scope_saved_view, game_camera.view);
    camera_set_view_window(&game_camera, 0, fov, fov, 1.4285715f);
    owner = missile->owner;
    if (owner)
    {
      RwV3d *ov = &owner->velocity;
      ((Player *) owner)->state = 1;
      ov->x = missile_start_velocity.x;
      ov->y = missile_start_velocity.y;
      ov->z = missile_start_velocity.z;
    }
    missile_zoom = 1.5f;
    q = (controlled_actor->attach) ? (actor_target_position(controlled_actor->attach)) : (&controlled_actor->pos);
    eye[0] = q->x;
    eye[1] = q->y;
    eye[2] = q->z;
    if (missile->attach)
    {
      pq0 = actor_target_position(missile->attach);
      mpos = &missile->pos;
    }
    else
    {
      mpos = &missile->pos;
      pq0 = mpos;
    }
    look[0] = pq0->x;
    qy = pq0->y;
    e0 = eye[0];
    e2 = eye[2];
    missile_hover = qy - eye[1];
    look[1] = qy;
    look[0] = e0;
    look[2] = e2;
    probe[0] = e0;
    probe[1] = qy;
    probe[2] = e2;
    ground0 = collision_floor_height_below((RwV3d *) probe, 0, missile_floor_probe);
    missile_bob_count = 0;
    missile_floor_prev = ground0;
    missile_floor = ground0;
    goto have_pos;
  }
  have_pos:
  mpos = &missile->pos;

  matrix_copy(&scope_base_view, (missile->attach) ? ((void *) path_point_position(missile->attach)) : ((void *) (&missile->right)));
  pitch_in = 0.0f;
  yaw_in = pitch_in;
  if (btns & 0x1000)
  {
    yaw_in = ((float) (-pad_ports[0].analog[2])) * 0.0078125f;
    pitch_in = ((float) pad_ports[0].analog[3]) * 0.0078125f;
  }
  else
    if (btns & 0x10)
  {
    yaw_in = 1.0f;
  }
  else
    if (btns & 0x20)
  {
    yaw_in = -1.0f;
  }
  speed = missile_turn_speed;
  speed2 = speed;
  turn = (yaw_in * speed) * 0.033333335f;
  missile_zoom += (pitch_in + pitch_in) * 0.033333335f;
  if (missile_zoom < missile_zoom_min)
  {
    missile_zoom = missile_zoom_min;
  }
  else
    if (missile_zoom_max < missile_zoom)
  {
    missile_zoom = missile_zoom_max;
  }
  if ((__builtin_fabsf(yaw_in) > 0.9f) && (speed2 < 120.0f))
  {
    missile_turn_speed = speed + 1.0f;
  }
  else
    if (30.0f < speed2)
  {
    missile_turn_speed = speed - 0.5f;
  }
  else
  {
    missile_turn_speed = 30.0f;
  }
  missile_turn = turn;
  pm = &m;
  matrix_identity(pm);
  matrix_rotate_y(pm, &scope_base_view, turn * 0.017453292f);
  eye[0] = m.at.x;
  eye[1] = m.at.y;
  eye[2] = m.at.z;
  look[0] = -m.right.x;
  look[1] = -m.right.y;
  look[2] = -m.right.z;
  player_orient_to_direction(missile, (RwV3d *) eye, (RwV3d *) look);
  p0 = *((float *) (md + 112));
  p1 = *((float *) (md + 116));
  p2 = *((float *) (md + 120));
  pf = *((float *) (md + 60));
  probe[0] = p0;
  probe[1] = p1;
  probe[2] = p2;
  f = pf;
  {
    register float cam0 asm("$f1");
    if (missile->attach)
    {
      q = (RwV3d *) (((char *) path_point_position(missile->attach)) + 32);
      cam0 = q->x;
    }
    else
    {
      q = &missile->forward;
      cam0 = q->x;
    }
    cam[0] = cam0;
    cam[1] = q->y;
    cam[2] = q->z;
    asm("" : "=m"(cam[0]) : "0"(cam[0]));
    asm("" : "=m"(cam[1]) : "0"(cam[1]));
 do { } while (0);
    asm("" : "=m"(cam[2]) : "0"(cam[2]));
  }
  {
    float vx;
    float vy;
    float vz;
    vy = f * cam[1];
    vx = f * cam[0];
    vz = f * cam[2];
    {
      register float rx asm("$f6");
      register float ry asm("$f4");
      register float rz asm("$f1");
      register float ax asm("$f5");
      register float ay asm("$f2");
      register float az asm("$f0");
      asm("" : "=m"(m.right.x), "=m"(m.right.y), "=m"(m.right.z) : "0"(m.right.x), "1"(m.right.y), "2"(m.right.z), "m"(cam[2]));
      asm("" : "=m"(m.at.x), "=m"(m.at.y), "=m"(m.at.z) : "0"(m.at.x), "1"(m.at.y), "2"(m.at.z), "m"(cam[2]));
      rx = -m.right.x;
      ry = -m.right.y;
      rz = -m.right.z;
      ax = -m.at.x;
      ay = -m.at.y;
      az = -m.at.z;
      vel[1] = vy;
      *((float *) (md + 112)) = vx;
      *((float *) (md + 120)) = vz;
      m.right.x = rx;
      m.right.y = ry;
      m.right.z = rz;
      m.at.x = ax;
      m.at.y = ay;
      m.at.z = az;
      *((float *) (md + 116)) = 0.0f;
      vel[2] = vz;
      vel[0] = vx;
      cam[0] = ax;
      cam[1] = ay;
      cam[2] = az;
    }
  }
  {
    register float qx asm("$f2");
    register float qy2 asm("$f0");
    register float qz2 asm("$f1");
    float prev2;
    RwV3d *pq;
    if (missile->attach)
    {
      pq = actor_target_position(missile->attach);
      qx = pq->x;
    }
    else
    {
      pq = mpos;
      qx = pq->x;
    }
    cam[0] = qx;
    asm("" : "=m"(cam[1]) : "0"(cam[1]));
    qy2 = pq->y;
    cam[1] = qy2;
    prev2 = missile_floor;
    qz2 = pq->z;
    cam[2] = qz2;
    missile_floor_prev = prev2;
    fp = fwd;
    fwd[0] = qx;
    fwd[1] = qy2;
    fwd[2] = qz2;
    ground = collision_floor_height_below(fp, 0, missile_floor_probe);
  }
  missile_floor = ground;
  missile_floor_step = __builtin_fabsf(missile_floor_prev - ground);
  if (missile_floor_jump < missile_floor_step)
  {
    missile_floor = missile_floor_prev;
  }
  i = missile_bob_count;
  {
    register int mask asm("$5") = 0x2000000;
    register int fl asm("$3");
    float bobv;
    missile_bob_count = i + 1;
    asm("" : "=r"(mask) : "0"(mask), "r"(i));
    ps = sin_table;
    asm("" : "=r"(ps) : "0"(ps), "r"(i));
    fl = missile->flags;
    fl |= mask;
    asm("" : "=r"(fl) : "0"(fl), "r"(mask));
    missile->flags = fl;
    bobv = ps[((int) (((((float) i) * 0.20943953f) * 2048.0f) / 6.2831855f)) & 0x7ff];
    missile->pos.x = cam[0];
    cam[1] = (missile_floor + missile_hover) + (bobv * 0.1f);
    mpos->y = cam[1];
    mpos->z = cam[2];
  }
  camera_place_at_point(&game_camera, (RwV3d *) cam);
  camera_set_view_rows(&game_camera, pm);
  if (game_camera.fov != fov)
  {
    camera_set_view_window(&game_camera, 0, fov, fov, 1.4285715f);
  }
  *((float *) (((char *) (&scope_view)) + 0)) = cam[0];
  *((float *) (((char *) (&scope_view)) + 4)) = cam[1];
  *((float *) (((char *) (&scope_view)) + 8)) = cam[2];
  camera_forward_vector(fp, &game_camera);
  *((float *) (((char *) (&scope_view)) + 16)) = fwd[0];
  sf = &(*((float *) (((char *) (&scope_view)) + 16)));
  sf[1] = fwd[1];
  sf[2] = fwd[2];
  if (missile->attach)
  {
    q = (RwV3d *) (((char *) path_point_position(missile->attach)) + 32);
    qx3 = q->x;
  }
  else
  {
    q = &missile->forward;
    qx3 = q->x;
  }
  fwd[0] = qx3;
  fwd[1] = q->y;
  fwd[2] = q->z;
  asm("" : "=m"(fwd[0]) : "0"(fwd[0]));
  asm("" : "=m"(fwd[1]) : "0"(fwd[1]));
  asm("" : "=m"(fwd[2]) : "0"(fwd[2]));
  {
    float len = vu0_sqrt((fwd[0] * fwd[0]) + (fwd[2] * fwd[2]));
    sv = (float *) (&scope_view);
    sv[25] = atan2f(fwd[1], len) * 57.295776f;
  }
  sv[26] = 180.0f - (atan2f(fwd[0], fwd[2]) * 57.295776f);
  if ((yaw_in != 0.0f) || (pitch_in != 0.0f))
  {
    sv[23] = atan2f(yaw_in, pitch_in) * 57.295776f;
  }
  else
  {
    sv[23] = 1000.0f;
  }
  sv = (float *) (&scope_view);
  actor_send_message(missile, controlled_actor, 100, (int) sv, 0);
  sv[22] = sv[20] / (*((float *) (md + 60)));
  if (btns & 0x10000000)
  {
    int ret;
    ret = 1;
    guided_projectile = 0;
    *((int *) (md + 104)) = 1;
    return ret;
  }
  return 1;
}
