/* rlh.h: what every decompiled file shares. */
#ifndef RLH_H
#define RLH_H

/* AT(address): where the original keeps a global that the Ghidra export
 * leaves unnamed. It expands to nothing; scripts/swap_check.py reads it
 * from the headers in include/ and links the name to that address. Write
 * it right after the declared name:
 *     extern struct Sector *world_sectors AT(0x410978);
 * Globals the export does name need no AT. */
#define AT(address)

typedef struct { float x, y, z; } RwV3d;   /* RenderWare's vector (verified) */

#endif
