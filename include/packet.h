#ifndef PACKET_H
#define PACKET_H
/* RenderWare's macros for writing a DMA packet, 16 bytes at a time, as the node renderers use them. The original's
 * instructions show them (inferred: the same register shapes in every renderer, and in the RenderWare library's own
 * copy at 0x22df84); the names are ours. */
#include "movie_queue.h"          /* dma_cursor */

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

/* joins two 64-bit halves into one 16-byte word */
#define MAKE128(ret, hi, lo) __asm__ volatile("pcpyld %0, %1, %2" : "=r"(ret) : "r"(hi), "r"(lo))

/* appends 16 bytes to the packet: a value, or a copy of what `from` points at */
#define PACKET_ADD(value) *((u128 *)dma_cursor)++ = (value)
#define PACKET_COPY(from) do { PACKET_ADD(*(u128 *)(from)); } while (0)

/* a tag in the high half, 0 in the low half */
#define PACKET_TAG(tag) do { \
    u128 _word; \
    MAKE128(_word, (u64)(tag), 0UL); \
    PACKET_ADD(_word); \
} while (0)

/* 16 zero bytes: padding */
#define PACKET_ZERO() do { u128 _zero = 0; PACKET_ADD(_zero); } while (0)

/* Puts a texture's filter mode (RwTexture.filter_mode, 2 to 6; anything else is nearest) into the MMAG (bit 5) and
 * MMIN (bits 6 to 8) fields of a GS TEX1 value whose bits are clear there (verified: the callers upload it to register
 * 20, TEX1_1). The original has this as one block of hand-written assembly (verified: its constants are loaded into the
 * assembler's own register, $1, which GCC 2.9 never uses). */
#define GS_TEX1_FILTER(value, filter) \
    __asm__ volatile(".set noreorder\n\t.set noat\n\t" \
                     "ori $1,$0,6\n\tbeql $1,%1,1f\n\tori %0,%0,0x160\n\t" \
                     "ori $1,$0,5\n\tbeql $1,%1,1f\n\tori %0,%0,0xc0\n\t" \
                     "ori $1,$0,4\n\tbeql $1,%1,1f\n\tori %0,%0,0x120\n\t" \
                     "ori $1,$0,3\n\tbeql $1,%1,1f\n\tori %0,%0,0x80\n\t" \
                     "ori $1,$0,2\n\tbeql $1,%1,1f\n\tori %0,%0,0x60\n\t" \
                     "ori %0,%0,0\n1:\n\tnop\n\t" \
                     ".set at\n\t.set reorder" \
                     : "=r"(value) : "r"(filter), "0"(value))

/* Four floats into one 16-byte word, multiplied on the way (the PS2's multimedia instructions move two at a time):
 * FLOATS_SCALED: x, y and z by `scale` and w by `w_scale`; FLOATS_SCALED_W: w as it is. */
#define FLOATS_SCALED(quad, x, y, z, w, scale, w_scale) { \
    float _a, _b; \
    u128 _pair; \
    __asm__("mul.s %2,%7,%9\n\tmul.s %3,%5,%8\n\t" \
            "mfc1 %0,%2\n\tmfc1 %1,%3\n\tpexew %0,%0\n\tpexew %1,%1\n\t" \
            "mul.s %2,%6,%8\n\tmul.s %3,%4,%8\n\t" \
            "mfc1 %0,%2\n\tmfc1 %1,%3\n\tppacw %0,%0,%1" \
            : "=&r"(quad), "=&r"(_pair), "=&f"(_a), "=&f"(_b) \
            : "f"(x), "f"(y), "f"(z), "f"(w), "f"(scale), "f"(w_scale)); \
}
#define FLOATS_SCALED_W(quad, x, y, z, w, scale) { \
    float _a, _b; \
    u128 _pair; \
    __asm__("mul.s %3,%5,%8\n\t" \
            "mfc1 %0,%7\n\tmfc1 %1,%3\n\tpexew %0,%0\n\tpexew %1,%1\n\t" \
            "mul.s %2,%6,%8\n\tmul.s %3,%4,%8\n\t" \
            "mfc1 %0,%2\n\tmfc1 %1,%3\n\tppacw %0,%0,%1" \
            : "=&r"(quad), "=&r"(_pair), "=&f"(_a), "=&f"(_b) \
            : "f"(x), "f"(y), "f"(z), "f"(w), "f"(scale)); \
}

/* A 16-byte packet word built in memory. Its 32-bit words are volatile, its floats and halves are not. The original's
 * own (inferred, GPT-6.3 Astra's ruling of 2026-12-26, research/lead/astra/volatile_ruling.md): this one
 * declaration gives every word of the eight files that use the quad and of particle_upload. Without it seven of the nine
 * don't match (some 8,000 versions each of five were tried), and with the whole quad volatile two don't. Whether the
 * original had a union or a macro that wrote the words is open. */
typedef union PacketQuad {
    volatile unsigned int w[4];
    float f[4];
    u64 d[2];                     /* d[0] the low half, d[1] the high */
} PacketQuad;

/* The GS's PRIM register and the tag before register data, field by field: Sony's SCE_GS_SET_PRIM and
 * SCE_GIF_SET_TAG, which are public (inferred: the original combines the constants in just their order). */
#define GS_PRIM(prim, iip, tme, fge, abe, aa1, fst, ctxt, fix) \
    ((u64)(prim) | ((u64)(iip) << 3) | ((u64)(tme) << 4) | ((u64)(fge) << 5) | ((u64)(abe) << 6) | \
     ((u64)(aa1) << 7) | ((u64)(fst) << 8) | ((u64)(ctxt) << 9) | ((u64)(fix) << 10))
#define GIF_TAG(nloop, eop, pre, prim, flg, nreg) \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) | ((u64)(flg) << 58) | \
     ((u64)(nreg) << 60))

/* A mesh's own packet and its counts, which an instance's word at +0x30 leads to (offsets verified from the words;
 * roles inferred). */
typedef struct PacketBuffer {
    char res_entry[0x18];         /* +0x00 RenderWare's resource entry header (inferred) */
    int uses;                     /* +0x18 counted up with interrupts off (verified use) */
    int count;                    /* +0x1c counted up; the buffer is registered when it turns 1 (verified use) */
    unsigned int address;         /* +0x20 the packet's address, in the word that refers to it (verified use) */
} PacketBuffer;

#endif
