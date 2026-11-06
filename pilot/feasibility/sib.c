extern int g[];
void callee(void);
void other(int);
void caller(int x) { if (x == 3) { g[0] = 2; callee(); return; } other(x); g[1] = 0; }
