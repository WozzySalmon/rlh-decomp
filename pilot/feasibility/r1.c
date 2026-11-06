typedef struct { float x, y, z; } V3;
typedef struct { V3 sup, inf; } BBox;
BBox *bbox_init(BBox *b, const V3 *v) { b->inf = *v; b->sup = *v; return b; }
