/* menu_view_init 0x175a60 as what it is: the start-up function the C++ compiler writes for a file's globals (as
 * strings_table_init.c; src/menu_view_init.c is the C written by hand, 18 words off). 6 words off, all of them two
 * registers swapped (the 1 stored into one_14 and one_18 is in a2 in the original, the pointer to origin in a3; here the
 * other way round). Not in src/: its constructors are real C++, not C built as C++ (the owner's rule, 2026-12-23).
 *
 * Verified by the words: the three empty countdown loops and the three clearing ones are GCC's own loops for arrays of
 * classes whose constructor does nothing (110; 6 of 20; 1 of 20, the 20 not at the start of their class) or clears
 * three words (1, 1 and 6 of 18); camera_reset_menu is a constructor (it returns its argument), so ui_saved_camera is a
 * global of a class; clip is not an int (an enum or a pointer puts its store in the original's place).
 * What is left: the compiler ranks origin's pointer (3 uses over 42) just above the 1 (3 uses over 44); about 17,000 orders and
 * types of the assignments and about 1,500 ways to write the vector class never turned that round. */
#define BUILT_AS_CXX
struct Vec { float x,y,z; Vec() {} Vec(float a,float b,float c) { x=a; y=b; z=c; } Vec &operator=(const Vec &v) { x=v.x; y=v.y; z=v.z; return *this; } };
struct MenuView {
enum Clip { CLIP_0, CLIP_LAST = 1000 } clip; int zero_04; int zero_08; int zero_0c; int mode; int one_14; int one_18; int zero_1c; int zero_20; int zero_24; char u28[8]; Vec origin; char u3c[4]; float zero_40; char u44[4]; float scale_48, scale_4c; int zero_50;int zero_54; char u58[8]; int zero_60;
    MenuView()  {
origin = Vec(0.0f, 0.0f, 0.0f); zero_04 = 0; one_14 = 1; clip = (Clip)256; mode = 167; zero_1c = 0; zero_24 = 0; scale_48 = 1.0f; zero_54 = 0; zero_40 = 0.0f; zero_50 = 0; zero_08 = 0; scale_4c = 1.0f; one_18 = 1; zero_0c = 0; zero_20 = 0; zero_60 = 0;
    }
};
struct E { E() {} };
struct T { int text, x, y; T() { text = 0; x = 0; y = 0; } };
struct P { T t[18]; };
struct Q { int n; E e[20]; int m; };
struct Cam { int a[10]; Cam(); };
MenuView menu_view_state;
E labels[110];
Q q6[6];
Q q1[1];
P menu_quick_slot_texts[1];
P menu_tab_texts[1];
P menu_automap_texts[6];
Cam ui_saved_camera;
