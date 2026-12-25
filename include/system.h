/* system.h: the library and debug functions game code calls. */
#ifndef SYSTEM_H
#define SYSTEM_H
#include "rlh.h"

void crt_exit_run_dtors(int code) __attribute__((noreturn));            /* 0x1eb718: the runtime's exit (inferred from ceil_log2 calling it with 0) */
int rand(void);                               /* libc: 0 to 0x7fffffff (RAND_MAX, verified by rand_int_range) */
void srand(unsigned int seed);                /* libc 0x28d018 */

/* The soft-float routines this compiler calls for doubles, by the names
 * it uses: the game's libgcc has them as __extendsfdf2, __fixunssfsi and one compare
 * for every relation, gcc_fp_cmp_d (verified: the game calls it for <
 * and >). */
double fptodp(float x) AT(0x1ed218);
float dptofp(double x) AT(0x1ecf28);      /* the game's __truncdfsf2 (verified: camera_set_view_window) */
double tan(double x);                      /* 0x281cc8 */
double pow(double x, double y);           /* 0x2821f0: libm */
double atan2(double y, double x);        /* 0x281fb8 */
unsigned int fptoui(float x) AT(0x1ed150);   /* the game's __fixunssfsi */
int dpcmp(double a, double b) AT(0x1eccb8);
double litodp(int x) AT(0x1ecd08);                   /* the game's __floatsidf (verified: creature_sight) */
double dpsub(double a, double b) AT(0x1ec728);   /* the game's __subdf3 (verified: spline_newton_crossing) */
double dpmul(double a, double b) AT(0x1ec790);   /* the game's soft_muldf3 (verified: quat_slerp) */
double dpdiv(double a, double b) AT(0x1eca38);   /* the game's __divdf3 (verified: quat_slerp) */
double dpadd(double a, double b) AT(0x1ec6d0);   /* the game's __adddf3 (verified: quat_slerp) */
int dptoli(double x) AT(0x1ecdc0);               /* the game's __fixdfsi (verified: quat_slerp) */
unsigned int dptoul(double x) AT(0x1ece58);      /* the game's __fixunsdfsi, the name the compiler calls it by (verified: sound_pitch_table_init) */
float sqrtf(float x);
float acosf(float x);                         /* libm 0x282620 */
float asinf(float x);                         /* libm 0x282720 */
float sinf(float x);                          /* libm 0x281e40 */
float cosf(float x);                          /* libm 0x281d58 */
float tanf(float x);                          /* libm 0x281f30 */
float expf(float x);                          /* libm 0x282948 */

/* The FPU's square root as the game's compiler inlined it: sqrt.s, and
 * libm's sqrtf only for a NaN (verified: body_collide_walls). */
static __inline__ float fpu_sqrt(float x)
{
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    if (r != r)
        r = sqrtf(x);
    return r;
}

/* libc string routines (named in the export; same prototypes as save.h). */
unsigned int strlen(const char *s);   /* 0x28e2c0 (also in card.h) */
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
char *strupr(char *s);
char *strncpy(char *dst, const char *src, unsigned int count);   /* 0x28e688 */

/* The debug console (0x1b3868 debug_printf formats into debug_text, 0x451ce0;
 * verified). When debug_draw_enabled (0x342124) and debug_draw_ready (gp-0x6b18
 * = 0x410458) are both nonzero it also draws the text (inferred roles). */
extern char debug_text[] AT(0x451ce0);
extern int debug_draw_enabled AT_ABS(0x342124);
extern int debug_draw_ready AT(0x410458);
void debug_print_at(int x, int y, const char *format, ...);   /* 0x1b01c8 */
struct Im3DVertex;   /* renderware.h */
void debug_line_vertex_set(struct Im3DVertex *vertex, unsigned char *colour, RwV3d *position, float *uv);   /* 0x1aac08: fills a debug line vertex: colour bytes 0-2 and alpha 255, the uv pair (+0x1c, +0x20), the position (verified: its words; roles inferred) */
void debug_draw_cube(RwV3d *centre, unsigned char *colour, float size);   /* 0x1b0240: draws a wireframe cube of side `size` about the centre as lines, in the RGBA colour (verified: disassembly) */
void debug_draw_box(struct RwMatrix *axes, RwV3d *size);   /* 0x1aaec8: a debug oriented box: collision_prop_bounds passes a matrix copy (right, up, at, centre rows) and the body's size (+0x70) (verified) */
void debug_draw_cylinder(RwV3d *at, float height, float radius);   /* 0x1aac80: a debug cylinder at the point (collision_cylinder_bounds passes the body's position, its step (+0x34) and radius (+0x50); inferred from that call) */
void debug_draw_sphere(RwV3d *centre, unsigned char red, unsigned char green, unsigned char blue, float radius);   /* 0x1ab250: a debug wireframe sphere at the centre in the colour (the colour bytes are masked with 0xff on entry: verified; roles inferred from debug_draw_sphere_white's call) */
void debug_draw_sphere_white(RwV3d *centre, float radius);   /* 0x1ab4f0: debug_draw_sphere in white (colour 255, 255, 255); the argument roles are inferred from body_head_world_test_alt's call */
extern short cube_edge_indices[24] AT_ABS(0x350758);   /* the 12 edges of debug_draw_cube's 8 corners, as 24 vertex indices (verified: its address; contents are the original's) */
void view_start_frame(int a0);                                /* 0x1d0398 */
void brightness_apply(int a0, int a1);                        /* 0x1d09d0 (argument types open) */
int vsprintf(char *buffer, const char *format, void *args);   /* 0x292e48: args points at 8-byte argument slots (verified: debug_printf) */
int strcmp(const char *a, const char *b);   /* 0x28e068 */
char *strcpy(char *dst, const char *src);
void *memset(void *dst, int value, unsigned int size);   /* 0x28c468 */
int printf(const char *format, ...);   /* 0x28c5a0 */
void *malloc(unsigned int size);   /* 0x28b738: libc */
void free(void *memory);          /* 0x28b760: libc */
void *memalign(unsigned int alignment, unsigned int size);   /* 0x28b538: libc */
void *calloc(unsigned int count, unsigned int size);   /* 0x289b10: libc */
void *realloc(void *memory, unsigned int size) AT(0x28d058);   /* libc (the export leaves it unnamed; role inferred from its use as the third allocator hook) */
int sprintf(char *buffer, const char *format, ...);   /* 0x28da88 (also in container.h) */
char *strcat(char *dst, const char *src);
int strcasecmp(const char *a, const char *b);   /* 0x28dcf8 */
int debug_printf(const char *format, ...);   /* 0x1b3868: the debug console (a sink in replays) */
double fmod(double x, double y);   /* 0x2820d0 */
float powf(float x, float y);   /* libm 0x282c00 */

void libc_exit_to_kernel(int status);   /* 0x29aae0 */
void game_exit(int code);   /* 0x1000b8: libc_exit_to_kernel(0), ignoring code (crt_exit_run_dtors passes the exit code: verified); the 8 bytes after it (addiu v1,35; syscall) are another routine */

int strncasecmp(const char *a, const char *b, unsigned int count);   /* 0x28e3f8 */
void *memmove(void *dst, const void *src, unsigned int size);   /* 0x28c364: libc */
int atoi(const char *text);   /* 0x289ae8 */
char *strtok(char *text, const char *delimiters);   /* 0x28f840: libc */
double atof(const char *text);   /* 0x289ac8: libc */
void _cleanup(void);   /* 0x28a110: libc's stdio cleanup (inferred: called by the exit routine before game_exit) */

/* The next serial number, one counter for all: a new actor's (actor_init), a queued track's sound (actor_play_sound) and
 * a voice line's (voice_over_play) take it and add one; the persistent save stream keeps it first (verified). */
extern int next_serial AT(0x410108);
#endif
