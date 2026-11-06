struct View { char p0[0x80]; float near_, far_; char p88[4]; float fog_k, fog_b; };
struct LevelInfo { int id; const char *name; char rest[32]; };
extern struct View *game_view;
extern struct LevelInfo level_table[];
extern int level_current, level_requested_abs, level_state, frame_count, intro_movie_pending;
static float fog_near, fog_far;
static int level_requested, level_leaving;
float *keepf[] = { &fog_near, &fog_far };
int *keepi[] = { &level_requested, &level_leaving };
int state_can_load(int);
void debug_printf(const char *, ...);
void state_leave(void); void level_load(void); void movie_play(const char *, int);
void bitmap_slot_free(int, int); void pad_state_snapshot_save(void); void sound_frame_update(void);
int fade_done(void); void state_tick(void); void script_level_leave_effects(void); void bolts_update(float);
void music_cues_update(void); void actors_update_all(void); void triggers_update_all(void); void collision_update(void);
void ring_fx_update_jump(void); void actors_update_kind(int); void actors_delete_level(void); void actors_free_deleted(void);
void shield_flash_timers_update(void); void wave_update(void); void matanim_flip_update(void); void matanim_update(void);
void death_push(void); void stream_read_range_finish(void);

void level_change(void)
{
    struct View *v = game_view;
    float k = (fog_near - fog_far) / (1.0f / v->near_ - 1.0f / v->far_);
    v->fog_k = k;
    v->fog_b = fog_near - v->near_ * k;
    if (level_requested_abs != level_current) {
        if (state_can_load(level_requested)) {
            debug_printf("Change to level %s\n", level_table[level_requested].name);
            level_leaving = 0;
            state_leave();
            level_load();
        } else {
            level_leaving = 0;
            level_requested_abs = level_current;
        }
    }
    if (intro_movie_pending) {
        intro_movie_pending = 0;
        movie_play("fmv/Ch0/ProA10By.pss", 1);
    }
    if (level_requested_abs == level_current && !level_leaving) bitmap_slot_free(5, 7);
    pad_state_snapshot_save();
    sound_frame_update();
    if ((level_state == -1 || level_state == 0) && fade_done()) {
        int run;
        state_tick();
        if (level_state == 3) run = 0;
        else if (level_state == 4) run = 0;
        else run = level_requested == level_current && !level_leaving;
        if (run) script_level_leave_effects();
        bolts_update(1.0f / 30.0f);
        music_cues_update();
        actors_update_all();
        triggers_update_all();
        collision_update();
        ring_fx_update_jump();
        actors_update_kind(11);
        actors_delete_level();
        actors_free_deleted();
        shield_flash_timers_update();
        wave_update();
        matanim_flip_update();
        matanim_update();
    }
    death_push();
    stream_read_range_finish();
    frame_count++;
}
