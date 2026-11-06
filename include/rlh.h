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
 * for other files' globals. */
#define AT(address) __attribute__((section(".data"))) __attribute__((section(".data")))

typedef struct { float x, y, z; } RwV3d;   /* RenderWare's vector (verified) */

#endif
