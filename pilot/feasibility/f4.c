struct Flash { float t; int pad[4]; };
struct Shield { unsigned int count; int pad[2]; struct Flash flash[7]; int active; char rest[364 - 0xa8]; };
extern struct Shield shields[4];
void shield_flash_timers_update(void)
{
    int i;
    unsigned int j;
    for (i = 0; i < 4; i++) {
        if (shields[i].active && shields[i].count) {
            for (j = 0; j < shields[i].count; j++)
                shields[i].flash[j].t += 1.0f / 30.0f;
        }
    }
}
