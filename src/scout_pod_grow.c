/* scout_pod_grow 0x12bc58: ages a pod by 1/30 s and scales it to its model group's scale over the spawner's grow time (fraction capped at 1), divided by the host's scale. */
#include "scout.h"

void scout_pod_grow(Actor *spawner, Creature *pod, float *age, float host_scale)
{
    float frac = 1.0f;
    float grow = SCOUT_SPAWNER_DATA(spawner)->grow_time;

    *age += 0.033333335f;
    if (!(grow < *age))
        frac = *age / grow;
    pod->model_scale = model_records[pod->anim->group].scale / host_scale * frac;
}
