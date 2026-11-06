struct AnimDef { int p0[3]; float duration; };
struct Interp { int p0, p4; struct AnimDef *anim; float time; };
struct Rec { int p0; struct Interp *main; int p8; struct Interp *blend; int pending; };
struct Flags { unsigned int b0:1, end_test:1, backwards:1, b3:6, fresh:1, rest:22; };
struct AnimState {
    int p0, p4; void *hier; struct Interp *alt; int p16; int playing;
    unsigned int flags; char p28[84 - 28]; int blend_playing; unsigned int bflags;
};
struct Interp *anim_hierarchy(struct AnimState *);
struct Rec *anim_hierarchy_record_find(struct Interp *);
void RtAnimInterpolatorSubAnimTime(struct Interp *, float);
void RtAnimInterpolatorAddAnimTime(struct Interp *, float);
void RpHAnimHierarchyUpdateMatrices(struct Interp *);

void anim_advance(struct AnimState *st, int update, float dt, float bdt)
{
    void *hier = st->hier;
    struct Interp *h = st->alt;
    struct Rec *rec;

    if (!hier && !h) return;
    st->flags &= ~0x200;
    st->bflags &= ~0x200;
    if ((st->flags & 4)) dt = -dt;
    if ((st->bflags & 4)) bdt = -bdt;
    if (hier) h = anim_hierarchy(st);
    if (!h) return;
    rec = anim_hierarchy_record_find(h);
    if (dt != 0.0f) {
        h = rec->main;
        if ((st->flags & 2) && (st->flags & 4)) {
            float t = h->time + dt;
            if (t < 0.0f) dt -= t;
        }
        if ((st->flags & 4) || dt < 0.0f) RtAnimInterpolatorSubAnimTime(h, -dt);
        else RtAnimInterpolatorAddAnimTime(h, dt);
        if ((st->flags & 2)) {
            float t = h->time;
            if ((st->flags & 4)) st->playing = 0.0f < t;
            else st->playing = t + dt <= h->anim->duration;
        }
    }
    if (!hier || update) RpHAnimHierarchyUpdateMatrices(h);
    if (!st->blend_playing || bdt == 0.0f) {
        rec->pending = 0;
        return;
    }
    h = rec->blend;
    if ((st->bflags & 4) || bdt < 0.0f) RtAnimInterpolatorSubAnimTime(h, -bdt);
    else RtAnimInterpolatorAddAnimTime(h, bdt);
    if ((st->bflags & 2)) {
        float t = h->time + bdt;
        if ((st->bflags & 4)) st->blend_playing = 0.0f <= t;
        else st->blend_playing = t <= h->anim->duration;
    }
    if (!hier || update) RpHAnimHierarchyUpdateMatrices(h);
    else rec->pending = 1;
}
