struct Trig { char p0[48]; int type; char p34[64 - 52]; int output; int clear_on_enter; char p48[76 - 72]; int mode; char p50[92 - 80];
    int section; char p60[120 - 96]; int target; int message; char payload[24]; int inside; int p9c; int armed; int cursor; char actions[4]; };
void trigger_set(int, int); int trigger_get(int); void save_set_section_flag(int, int);
void *actor_by_decl_index(int); void actor_send_message(void *, int, int, void *, int);
void script_run_actions(void *, void *, int, int, int);
void trigger_fire(struct Trig *t, void *user)
{
    if (t->type == 77) {
        trigger_set(t->output, 1);
        save_set_section_flag(t->section, t->output);
    } else switch (t->mode) {
    case 0:
        if (t->type == 79) trigger_set(t->output, !trigger_get(t->output));
        else trigger_set(t->output, t->inside);
        break;
    case 1:
        trigger_set(t->output, t->inside);
        if (!t->inside) t->output = 255;
        t->armed = t->inside;
        break;
    case 2:
        trigger_set(t->output, 1);
        break;
    }
    if (t->inside) {
        trigger_set(t->clear_on_enter, 0);
        if (t->inside && t->target != -1) {
            void *a = actor_by_decl_index(t->target);
            if (a) actor_send_message(a, 0, t->message, t->payload, 0);
        }
    }
    script_run_actions(user, t->actions, t->cursor, t->inside ? 1 : 2, 0);
}
