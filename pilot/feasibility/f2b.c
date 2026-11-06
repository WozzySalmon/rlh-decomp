struct ClipType { int key; char *clips; unsigned int count; };
char *npc_type_clip_entry(int key, struct ClipType *t, int unused, unsigned int idx)
{
    for (; t->key; t++) {
        if (t->key == key) {
            if (idx >= t->count) return 0;
            return t->clips + idx * 16;
        }
    }
    return 0;
}
