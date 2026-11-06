struct Flash { float t; int pad[4]; };
struct Shield { unsigned int count; int pad[2]; struct Flash flash[7]; int pad2[3]; int active; char rest[364 - 168]; };
extern struct Shield shields[4];
void shield_flash_timers_update(void)
{
    int i; unsigned int j;
    for (i = 0; i < 4; i++) {
        struct Shield *s = &shields[i];
        if (s->active) for (j = 0; j < s->count; j++) s->flash[j].t += 0.033333335f;
    }
}
