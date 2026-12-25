/* rlh.h: what every decompiled file shares. */
#ifndef RLH_H
#define RLH_H

/* Placeholder names in the structures:
 *   pad_XX       bytes at +0xXX that hold nothing: they align the next field,
 *                round the record up, or are a vector's unused fourth word.
 *   unknown_XX, field_XX, word_XX, half_XX, byte_XX (XX: the offset, or the
 *                word's number)   a value whose meaning isn't known; the
 *                comment beside it says what is. In a file's own view of a
 *                record a header describes, unknown_XX is only the part that
 *                file doesn't use: look the offset up in the header. */

/* AT(address): where the original keeps a global that the Ghidra export
 * leaves unnamed. scripts/swap_check.py reads it from the headers in
 * include/ and links the name to that address. Write it right after the
 * declared name:
 *     extern struct Sector *world_sectors AT(0x410978);
 * Globals the export does name need no AT.
 *
 * It expands to a section attribute so the compiler doesn't take a small
 * one (8 bytes or less, at -G8) for gp-relative data of this file: it
 * would load it with one macro instruction, sometimes in a branch delay
 * slot, and the assembler (-G0) expands that to two, the second past the
 * branch (verified, anim_tick 2026-11-06: the loop count read as an
 * address). With it, the compiler builds the address, as the game does
 * for other files' globals.
 *
 * The match build (MATCH_BUILD, set by scripts/match_check.py) is the
 * game's own form instead, for files that match the original byte for
 * byte (verified, research/matching-trial 2026-11-08):
 *   AT(address)      expands to nothing: a plain extern, which the game
 *                    reaches with the assembler's macro (`lui at` for a
 *                    store, the loaded register for a load).
 *   AT_ABS(address)  always the section attribute: a global the game
 *                    reaches with the address built (lui + %lo in its own
 *                    register) even in the match build: one the original
 *                    declared bigger than 8 bytes.
 *   OWN(address, declaration)   a global of the original's own file, which
 *                    the game reaches gp-relative: in the match build an
 *                    initialised static (the original initialised them,
 *                    so their definitions come before the code and the
 *                    game's one-pass assembler knows them as small data;
 *                    verified, 77 of 78 in .sdata); in the normal build an
 *                    extern at ADDRESS, so it links to the game's copy:
 *                        OWN(0x40fd04, int subtitles_on);
 * The match build is assembled by SN Systems' ps2eeas (scripts/build.sh).
 * scripts/swap_check.py reads AT, AT_ABS (headers) and OWN (the file). */
#ifdef MATCH_BUILD
#define AT(address)
#if defined(BUILT_AS_CXX) && !defined(RLH_AS_C)
#ifndef OWN_ZERO
#define OWN_ZERO 0   /* a C++ file whose own global is an enum defines this as the enum's 0 first: C++ won't take a plain 0 */
#endif
#define OWN(address, declaration) declaration = {OWN_ZERO}   /* C++ takes no static after a header's extern */
#else
#define OWN(address, declaration) static declaration = {0}
#endif
#else
#define AT(address) __attribute__((section(".data")))
#define OWN(address, declaration) extern __attribute__((section(".data"))) declaration
#endif
#define AT_ABS(address) __attribute__((section(".data")))
/* AT_FN(address): where the original keeps a function the Ghidra export has no entry for (a callback the
 * export folds into the range of the function before it). It expands to nothing in every build: the function
 * is written in C in that function's file, right after it, and match_check.py compares it there as part of that
 * range; the scripts read the address from the header (as AT) so other files' calls to it are checked:
 *     void *model_first_atomic_cb(void *atomic, void **out) AT_FN(0x1c1dd8);   */
#define AT_FN(address)
/* DEBUG_STUB(): an empty one-pass loop, `do { } while (0)`, where the original has one. Inferred, not verified:
 * a debug macro (an assert or a debug print) that the release build compiles to nothing, in the form macros
 * with several statements take (RenderWare's own are written the same way). It does nothing, but GCC still
 * sees a loop: the original's code shows one by an alignment nop or an order that only a loop boundary gives,
 * and each use says which. Owner's decision, 2026-11-22: plain C, not a forced match. */
#define DEBUG_STUB() do { } while (0)
/* BUILT_AS_CXX: a src file that defines it (a line of its own, after the comment) is compiled by the release's C++
 * compiler, as extern "C" (scripts/build.sh). The original was C++ (inferred, 2026-12-23): there, the locals of
 * sibling blocks share stack slots, which cc1 never does for C, so some functions' words can't come from C. Only for a
 * function that doesn't match as C (test_match_check.py checks); the file stays C otherwise. Owner's decision,
 * 2026-12-23. */

/* STATIC_INIT: `#define STATIC_INIT name`, a line of its own beside BUILT_AS_CXX, is for a file with no function of its
 * own: globals with starting values worked out at run time. For those the C++ compiler writes a start-up function by
 * itself, and names it after the file's first global; scripts/build.sh gives it the export's NAME instead. Declare each
 * global in a header with AT(address), so match_check.py checks where the code puts it, and define it in the file. The
 * normal build leaves the definitions out, so the function fills the game's own globals (strings_table_init.c). */

/* C++'s bool, 4 bytes in this compiler. In a file built as C++ it is a type of its own, which lets GCC move its loads and
 * stores past those of ints; in C it is an int (found 2026-12-24: script_run_actions). */
#if defined(BUILT_AS_CXX) && !defined(RLH_AS_C)
typedef bool Bool;
#else
typedef int Bool;
#endif

typedef struct { float x, y, z; } RwV3d;   /* RenderWare's vector (verified) */

#endif
