/* rumble_large: decomp-permuter's try (2026-11-22): 2 words differ from the original's, where src/rumble_large.c has 15.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void rumble_large(int port, int level, float seconds, float decay)
{
  PadPort *p = &pad_ports[port];
  PadPort *q;
  float t;
  float m;
  float peak;
  float lv;
  float f;
  float f2;
  float d;
  float d2;
  if (p->vibration_off != 0)
  {
    return;
  }
  t = p->large_time;
  m = (t < 0.0f) ? (0.0f) : (t);
  p->large_time = m;
  if (seconds < m)
  {
    seconds = m;
  }
  p->large_time = seconds;
  f = (float) level;
  peak = p->large_level_f;
  f2 = (f < peak) ? (peak) : (f);
  p->large_level_f = f2;
  d = p->large_decay;
  d2 = (decay < d) ? (d) : (decay);
  p->large_decay = d2;
  q = p;
  if (seconds != 0.0f)
  {
    lv = (float) q->large_level;
    pad_set_large_motor_actuator(&pad_actuators[port], (int) ((lv < f2) ? (f2) : (lv)));
    {
      float lf;
      float dd;
      float rest;
      float left;
      dd = q->large_decay;
      lf = q->large_level_f;
      rest = lf - dd;
      left = q->large_time - 0.033333335f;
      q->large_time = left;
      if (rest < 0.0f)
      {
        rest = 0.0f;
      }
      q->large_level_f = rest;
      if (left <= 0.0f)
      {
        q->large_level_f = 0;
        q->large_time = -1.0f;
        q->large_decay = 0;
      }
    }
  }
  else
  {
    q = p;
    pad_set_large_motor_actuator(&pad_actuators[port], q->large_level);
  }
}
