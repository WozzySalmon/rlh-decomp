/* rumble_envelope: decomp-permuter's try (2026-11-22): 0 words differ from the original's, where src/rumble_envelope.c has 7.
 * Not a file for src/: the permuter's formatting and names, no comments. The change it shows is made in the
 * src file by hand (research/permuter/README.md). */
void rumble_envelope(RumbleEnvelope *env, int state)
{
  for (;;)
  {
    if (rumble_profile_set == 0)
    {
      rumble_profile = env;
      rumble_profile_set = 1;
    }
    if (state >= 0)
    {
      env->state = state;
    }
    switch (env->state)
    {
      case 1:
        env->repeats = 0;

      case 6:
        env->level = rumble_profile->profile[0];
        env->hold = rumble_profile->profile[7];
        env->repeat_time = rumble_profile->profile[9];
        if (255.0f <= env->repeats)
      {
        env->repeats = 0;
      }
        env->rate = rumble_profile->profile[1];
        env->state = 2;
        rumble_set_level(env->port, env->level);
        return;

      case 2:
      {
        float v;
        float r;
        float rate;
        if (rumble_profile->profile[4] <= env->level)
        {
          state = 3;
          continue;
        }
        r = env->rate;
        v = env->level + r;
        env->level = v;
        env->level = (v < rumble_profile->profile[3]) ? (rumble_profile->profile[3]) : ((rumble_profile->profile[4] < v) ? (rumble_profile->profile[4]) : (v));
        rate = r * rumble_profile->profile[2];
        if (!(rate < 255.0f))
        {
          rate = 255.0f;
        }
        env->rate = rate;
        rumble_set_level(env->port, env->level);
        return;
      }

      case 3:
        env->hold = env->hold - 0.033333335f;
        if (env->repeats < rumble_profile->profile[8])
      {
        env->repeat_time = env->repeat_time - 0.033333335f;
        if (env->repeat_time <= 0.0f)
        {
          env->repeats = env->repeats + 1.0f;
          state = 6;
          continue;
        }
      }
        if (env->hold <= 0.0f)
      {
        env->hold = 0.0f;
        env->rate = rumble_profile->profile[5];
        state = 4;
        continue;
      }
        rumble_set_level(env->port, env->level);
        return;

      case 4:
      {
        float v;
        float r;
        float rate;
        float lv;
        r = env->rate;
        v = env->level - r;
        env->level = v;
        lv = (v < rumble_profile->profile[3]) ? (rumble_profile->profile[3]) : ((rumble_profile->profile[4] < v) ? (rumble_profile->profile[4]) : (v));
 do { env->level = lv; } while (0);
        if (env->repeats < rumble_profile->profile[8])
        {
          env->repeat_time = env->repeat_time - 0.033333335f;
          if (env->repeat_time <= 0.0f)
          {
            env->repeats = env->repeats + 1.0f;
            state = 6;
            continue;
          }
        }
        else
          if (lv <= rumble_profile->profile[3])
        {
          state = 5;
          continue;
        }
        rate = r * rumble_profile->profile[6];
        if (!(rate < 255.0f))
        {
          rate = 255.0f;
        }
        env->rate = rate;
        rumble_set_level(env->port, env->level);
        return;
      }

      case 5:
      {
        float stop = 0.0f;
        env->hold = stop;
        env->repeat_time = stop;
        env->level = stop;
        rumble_set_level(env->port, stop);
        env->state = 7;
        return;
      }

      default:
        return;

    }

  }

}
