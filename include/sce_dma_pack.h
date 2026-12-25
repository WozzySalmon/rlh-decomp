/* sce_dma_pack.h: Sony's DMA packet builder (libdma, 0x278740-0x278b20) and the GS draw-environment calls the
 * movie player's packet code makes. Named by the export; the arguments are from the disassembly (verified), the
 * roles from the PS2 SDK's libgraph (inferred). */
#ifndef SCE_DMA_PACK_H
#define SCE_DMA_PACK_H
#include "rlh.h"

typedef unsigned int SceQword __attribute__((mode(TI)));   /* a 128-bit value (lq / sq) */

/* A GIF tag (verified: the bit positions the movie code sets; the GS manual's layout). */
typedef struct GifTag {
    unsigned long nloop : 15;    /* +0x00 bits 0-14 */
    unsigned long eop : 1;       /* bit 15 */
    unsigned long pad16 : 16;    /* bits 16-31 */
    unsigned long id : 14;       /* bits 32-45 */
    unsigned long pre : 1;       /* bit 46 */
    unsigned long prim : 11;     /* bits 47-57 */
    unsigned long flg : 2;       /* bits 58-59 */
    unsigned long nreg : 4;      /* bits 60-63 */
    unsigned long regs;          /* +0x08 the register descriptors, 4 bits each (0xe = A+D) */
} GifTag;

/* The packet builder's state: 16 bytes (verified: the frame; fields +0x4 read by the caller, the rest open). */
typedef struct SceDmaPack {
    int current;                 /* +0x00 where the next word goes (verified: sceGifPkInit, sceGifPkReset) */
    void *tag_start;             /* +0x04 the first tag of the finished packet, which the caller sends (verified: gs_fill_screen_colour) */
    int *dma_tag;                /* +0x08 the open DMA tag, 0 none (verified: close_tag adds the quadwords to it) */
    int *gif_tag;                /* +0x0c the open GIF tag (verified: begin_gif_tag stores it) */
} SceDmaPack;

void sce_dma_pack_init(SceDmaPack *pack, void *buffer);   /* 0x278740 */
void sce_dma_pack_reset(SceDmaPack *pack);   /* 0x278750 */
unsigned int sce_dma_pack_close_tag(SceDmaPack *pack);   /* 0x278760: returns a value movie_frame_upload_and_draw passes on (verified; meaning open) */
void sce_dma_pack_open_cnt(SceDmaPack *pack, int a1, int a2, int a3);   /* 0x2787b8 (arguments 0 here) */
void sce_dma_pack_open_ret(SceDmaPack *pack, int a1, int a2, int a3);   /* 0x278958 (arguments 0 here) */
void sce_dma_pack_open_call(SceDmaPack *pack, void *address, int a2, int a3, int a4);   /* 0x2788c8 (arguments 0 here) */
void sce_dma_pack_open_end(SceDmaPack *pack, int a1, int a2, int a3);   /* 0x2789d0 (arguments 0 here) */
void sce_dma_pack_begin_gif_tag(SceDmaPack *pack, SceQword tag);   /* 0x278a60 */
void sce_dma_pack_end_gif_tag(SceDmaPack *pack);   /* 0x278a78 */
void *sce_dma_pack_advance_words(SceDmaPack *pack, int count);   /* 0x278a48: returns the address of the words reserved */
void sce_dma_pack_add_ad(SceDmaPack *pack, int reg, unsigned long data);   /* 0x278b20: an A+D entry (GS register address, data) */
void sce_dma_pack_add_ref(SceDmaPack *pack, void *address, int qwords, int a3, int a4, int a5);   /* 0x278830 (a3 to a5 are 0 here) */

void sceGsSetDefDrawEnv(void *env, short psm, short w, short h, short ztest, short zpsm);   /* 0x276370: Sony's; named in the export */
void dma_gif_send_packet_wait(void *giftag);   /* 0x276660 (the export's name; takes the draw environment's GIF tag, inferred) */

#endif
