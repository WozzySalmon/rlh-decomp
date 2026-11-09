/* ipu_restore_dma_state 0x162ee0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * The counterpart of ipu_save_dma_state (verified: disassembly; the reading is inferred). Works out where channel 4
 * (the bitstream into the IPU) has to restart: the saved MADR less the quadwords that were in the IPU's FIFO (from the
 * saved BP), the saved QWC plus them, the saved CHCR | 0x100. When the restart address falls below the ring's start it
 * wraps (MADR + ring size, QWC to the ring's start, TADR to the tag list's start); otherwise, if the saved MADR and
 * the restart address are in different sectors, MADR/QWC/TADR are re-aimed at the saved MADR's sector and CHCR's tag
 * id is 0 or 3 (3 unless the saved MADR is the first free sector's start). The ring's first sector and used count
 * are adjusted where the restart point falls outside the used sectors. Then, under the semaphore: channel 3 is
 * restarted from its saved registers if it had any data, and when sectors are in use the IPU's bit position is
 * restored (IPU_CMD 0, waiting out IPU_CTRL's busy bit before and after) and channel 4 is restarted; IPU_CTRL is
 * restored, the ring's active flag set to 1, and 1 returned. */
#include "ipu.h"

#define D3_MADR (*(volatile unsigned int *)0x1000b010)
#define D3_QWC (*(volatile unsigned int *)0x1000b020)
#define D4_QWC (*(volatile unsigned int *)0x1000b420)
#define D4_MADR (*(volatile unsigned int *)0x1000b410)
#define D4_TADR (*(volatile unsigned int *)0x1000b430)
#define IPU_CMD (*(volatile unsigned int *)0x10002000)
#define IPU_CTRL (*(volatile int *)0x10002010)

int ipu_restore_dma_state(IpuRing *ring)
{
    unsigned int bp = ring->saved_ipu_bp;
    int fifo_a = (bp >> 8) & 0xf;
    int fifo_b = (bp >> 16) & 3;
    int fifo = fifo_b + fifo_a;
    unsigned int tadr = ring->saved_d4_tadr;
    unsigned int bit = bp & 0x7f;
    unsigned int madr = ring->saved_d4_madr - (fifo << 4);
    unsigned int qwc = ring->saved_d4_qwc + fifo;
    unsigned int chcr = ring->saved_d4_chcr | 0x100;
    int id;
    int first;
    int last;

    WaitSema(ring->sema);
    if (madr < (unsigned int)ring->buffer) {
        int size = ring->sector_count << 11;

        qwc = ((unsigned int)ring->buffer - madr) >> 4;
        tadr = (unsigned int)ring->tags & 0xfffffff;
        madr += size;
        id = 0;
        if (ring->saved_d4_madr != (unsigned int)ring->buffer) {
            id = 3;
            if (ring->saved_d4_madr == (unsigned int)ring->buffer + size)
                id = 0;
        }
        chcr = ((ring->saved_d4_chcr & 0xfffffff) | (id << 28)) | 0x100;
        if ((ring->sector_count - ring->read_sector) % ring->sector_count < 0
            || (ring->sector_count - ring->read_sector) % ring->sector_count >= ring->used_sectors) {
            ring->read_sector = ring->sector_count - 1;
            ring->used_sectors++;
        }
    } else {
        first = ipu_ring_sector_index_from_addr(ring, ring->saved_d4_madr);
        last = ipu_ring_sector_index_from_addr(ring, madr);
        if (first != last) {
            qwc = ((unsigned int)ring->buffer + (first << 11) - madr) >> 4;
            tadr = ((first << 4) + (unsigned int)ring->tags) & 0xfffffff;
            id = (ring->buffer + (ring->saved_d4_madr - (unsigned int)ring->buffer) % (ring->sector_count << 11)
                  == ring->buffer + (ring->read_sector + ring->used_sectors) % ring->sector_count * 2048) ? 0 : 3;
            chcr = ((ring->saved_d4_chcr & 0xfffffff) | (id << 28)) | 0x100;
            if ((last + ring->sector_count - ring->read_sector) % ring->sector_count < 0
                || (last + ring->sector_count - ring->read_sector) % ring->sector_count >= ring->used_sectors) {
                ring->read_sector = last;
                ring->used_sectors++;
            }
        }
    }
    if (ring->saved_d3_madr != 0 && ring->saved_d3_qwc != 0) {
        D3_MADR = ring->saved_d3_madr;
        D3_QWC = ring->saved_d3_qwc;
        ipu_from_dma_start_chcr(ring->saved_d3_chcr | 0x100);
    }
    if (ring->used_sectors != 0) {
        while (IPU_CTRL < 0)
            ;
        IPU_CMD = bit;
        while (IPU_CTRL < 0)
            ;
    }
    D4_MADR = madr;
    D4_TADR = tadr;
    D4_QWC = qwc;
    if (ring->used_sectors != 0)
        ipu_to_dma_start_chcr(chcr);
    IPU_CTRL = ring->saved_ipu_ctrl;
    ring->active = 1;
    SignalSema(ring->sema);
    return 1;
}
