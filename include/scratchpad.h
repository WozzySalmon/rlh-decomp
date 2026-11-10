/* scratchpad.h: the EE scratchpad and its RAM copies (0x156da8-0x1580a8), and Sony's cache flush. */
#ifndef SCRATCHPAD_H
#define SCRATCHPAD_H
#include "rlh.h"

#define SCRATCHPAD ((char *)0x70000000)   /* the EE's 16 KB scratchpad RAM (verified: the address the copies read and write) */
extern char scratchpad_ram_copy[0x4000] AT_ABS(0x414fc0);   /* scratchpad_save_to_ram's copy (verified: address; 16 KB by the loop) */
extern char movie_scratchpad_copy[0x4000] AT_ABS(0x418fc0);   /* movie_save_scratchpad's copy, taken before a movie plays (verified: address) */

void FlushCache(int mode);   /* 0x295e70: Sony's; named in the export. It returns nothing, as Sony's kernel.h has it: declared int, the four scratchpad copies built their buffer's address in the wrong register (decomp-permuter, 2026-11-10) */
void scratchpad_save_to_ram(void);   /* 0x156da8 */
void scratchpad_restore_from_ram(void);   /* 0x156e00 */
void movie_save_scratchpad(void);   /* 0x1580a8 */

#endif
