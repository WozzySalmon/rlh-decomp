struct Flash { float t; int pad[4]; };
struct Shield { unsigned int count; int pad[2]; struct Flash flash[7]; int active; char rest[364 - 0xa8]; };
extern struct Shield shields[4];
