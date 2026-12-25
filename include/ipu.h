/* ipu.h: the movie player's MPEG bitstream ring and the EE IPU DMA (0x1627d0-0x162f00). Labels: verified, inferred,
 * open. */
#ifndef IPU_H
#define IPU_H
#include "rlh.h"

/* Sony kernel semaphore calls (named by the export). */
typedef struct SemaParam {
    int count;          /* +0x00 (not written here) */
    int max_count;      /* +0x04 */
    int init_count;     /* +0x08 */
    int wait_threads;   /* +0x0c (not written here) */
    int attr;           /* +0x10 (not written here) */
    int option;         /* +0x14 (not written here) */
} SemaParam;
int CreateSema(SemaParam *param);   /* 0x295d70: returns the semaphore id */
int WaitSema(int sema);             /* 0x295db0 */
int DeleteSema(int sema);           /* 0x295d80 */
int SignalSema(int sema);           /* 0x295d90 */

/* One record of the ring's timestamp queue (24 bytes each; verified: ipu_ring_reset's stores). */
typedef struct IpuStamp {
    long long first;     /* +0x00 -1 when unused (verified) */
    long long second;    /* +0x08 -1 when unused (verified) */
    int position;        /* +0x10 where the stamped bytes start, from the ring's buffer start (verified:
                          * movie_timestamp_push) */
    int length;          /* +0x14 how many bytes; 0 an empty record (verified: push and trim) */
} IpuStamp;

/* The bitstream ring record: ipu_ring_init's first argument, MovieMpeg + 0x48 (verified: movie_mpeg_init), 0x60 bytes
 * up to MovieMpeg's state word. The ring is `sector_count` sectors of 2 KB at `buffer`; each sector has a 16-byte DMA tag
 * in `tags`. */
typedef struct IpuRing {
    char *buffer;           /* +0x00 the ring's data (verified: ipu_ring_reset points the tags into it) */
    char *tags;             /* +0x04 the DMA tag list, uncached (address | 0x20000000; verified: ipu_ring_init) */
    int sector_count;       /* +0x08 number of 2 KB sectors (verified) */
    int read_sector;        /* +0x0c first sector in use (inferred) */
    int used_sectors;       /* +0x10 whole sectors filled (inferred) */
    int partial_bytes;      /* +0x14 bytes in the sector being filled (inferred) */
    int size_bytes;         /* +0x18 sector_count * 2048 (verified) */
    unsigned int saved_d4_madr;   /* +0x1c channel 4 MADR saved by ipu_save_dma_state (verified) */
    unsigned int saved_d4_tadr;   /* +0x20 channel 4 TADR (verified) */
    unsigned int saved_d4_qwc;    /* +0x24 channel 4 QWC (verified) */
    unsigned int saved_d4_chcr;   /* +0x28 channel 4 CHCR (verified) */
    unsigned int saved_d3_madr;   /* +0x2c channel 3 MADR (verified) */
    unsigned int saved_d3_qwc;    /* +0x30 channel 3 QWC (verified) */
    unsigned int saved_d3_chcr;   /* +0x34 channel 3 CHCR (verified) */
    unsigned int saved_ipu_bp;    /* +0x38 IPU_BP (0x10002020; verified) */
    unsigned int saved_ipu_ctrl;  /* +0x3c IPU_CTRL (0x10002010; verified) */
    int sema;               /* +0x40 the ring's semaphore (verified) */
    int active;             /* +0x44 1 while the DMA runs (inferred) */
    unsigned long long total_bytes;   /* +0x48 bytes committed so far (inferred) */
    IpuStamp *stamps;       /* +0x50 timestamp queue (verified: cleared by ipu_ring_reset) */
    int stamp_count;        /* +0x54 its length (verified) */
    int stamp_head;         /* +0x58 cleared by reset (open) */
    int stamp_tail;         /* +0x5c cleared by reset (open) */
} IpuRing;

int ipu_ring_sector_index_from_addr(IpuRing *ring, unsigned int addr);   /* 0x1627d0 */
void ipu_from_dma_start_chcr(unsigned int chcr);   /* 0x162810: channel 3 */
void ipu_to_dma_start_chcr(unsigned int chcr);     /* 0x162878: channel 4 */
void dma_tag_build(void *tag, unsigned int addr, int id, int qwc);   /* 0x1628e0 */
int ipu_ring_init(IpuRing *ring, char *buffer, unsigned int tags, int sector_count, IpuStamp *stamps, int stamp_count);   /* 0x162908 */
int ipu_ring_reset(IpuRing *ring);   /* 0x162980 */
void ipu_ring_get_write_spans(IpuRing *ring, char **ptr1, int *len1, char **ptr2, int *len2);   /* 0x162ac8 (parameters inferred from the disassembly) */
void ipu_ring_commit_bytes(IpuRing *ring, int bytes);   /* 0x162bb0 */
int ipu_ring_refill_after_nodata(IpuRing *ring);   /* 0x162c00 */
int ipu_save_dma_state(IpuRing *ring);   /* 0x162de0 */
int ipu_restore_dma_state(IpuRing *ring);   /* 0x162ee0 */
int ipu_ring_shutdown(IpuRing *ring);   /* 0x163200: returns 1 */
int ipu_ring_get_fill_bytes(IpuRing *ring);   /* 0x163258 */
void ipu_ring_round_up_2k(IpuRing *ring);   /* 0x1632a8 */
int mpeg_timestamp_queue_push(IpuRing *queue, IpuStamp *stamp);   /* 0x163468: the timestamp queue is the IpuRing at 0x2dbf08 */
int mpeg_timestamp_queue_trim(IpuRing *queue, IpuStamp *stamp);   /* 0x1632f8 */
#endif
