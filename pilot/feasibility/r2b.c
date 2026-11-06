typedef struct Link { struct Link *next, *prev; } Link;
typedef struct Obj { int head[2]; Link inFrame; } Obj;
typedef struct Frame { char pad[0x90]; Link objects; } Frame;
typedef Obj *(*ObjCB)(Obj *, void *);
Frame *frame_for_all_objects(Frame *f, ObjCB cb, void *data)
{
    Link *end = &f->objects;
    Link *cur = end->next;
    while (cur != end) {
        Link *next = cur->next;
        if (!cb((Obj *)((char *)cur - 8), data)) return f;
        cur = next;
    }
    return f;
}
