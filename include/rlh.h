/* rlh.h: what every decompiled file shares. */
#ifndef RLH_H
#define RLH_H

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
 *                    register) even in the match build; e.g. a float of
 *                    another file read in a delay slot.
 *   OWN(address)     written first, in place of `static`: a global of the
 *                    original's own file, which the game reaches
 *                    gp-relative. A `static` in the match build; in the
 *                    normal build an extern at ADDRESS, so it links to the
 *                    game's copy. Never give it an initialiser (the game's
 *                    copy holds the value):
 *                        OWN(0x40fd04) int screen05_toggle;
 * scripts/swap_check.py reads AT, AT_ABS (headers) and OWN (the file). */
#ifdef MATCH_BUILD
#define AT(address)
#define OWN(address) static
#else
#define AT(address) __attribute__((section(".data"))) __attribute__((section(".data")))
#define OWN(address) extern __attribute__((section(".data")))
#endif
#define AT_ABS(address) __attribute__((section(".data")))

typedef struct { float x, y, z; } RwV3d;   /* RenderWare's vector (verified) */

#endif
