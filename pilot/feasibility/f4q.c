struct Flash { float t; int pad[4]; };
struct Shield { unsigned int count; int pad[2]; struct Flash flash[7]; int pad2[3]; int active; char rest[364 - 168]; };
struct Fx { char head[0x100]; struct Shield shields[4]; };
extern struct Fx fx;
void shield_flash_timers_update(void)
{
    int i; unsigned int j;
    for (i = 0; i < 4; i++) {
        if (fx.shields[i].active) for (j = 0; j < fx.shields[i].count; j++) fx.shields[i].flash[j].t += 0.033333335f;
    }
}
