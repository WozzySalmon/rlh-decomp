/* sif_dma_copy_wait 0x156c80: byte for byte the original's (match_check.py: MATCH, 2026-11-08).
 * Copies `size` bytes from the EE buffer to the IOP address by one SIF DMA transfer,
 * flushing the data cache first, and waits until sceSifDmaStat says the transfer is done (verified: disassembly).
 * Does nothing when size <= 0. Returns size, 0 when nothing was copied (verified). */
#include "movie_audio.h"
#include "scratchpad.h"

int sif_dma_copy_wait(int iop_address, void *ee_address, int size)
{
    SifDmaTransfer transfer;
    int id;

    if (size <= 0)
        return 0;
    transfer.src = ee_address;
    transfer.dest = iop_address;
    transfer.size = size;
    transfer.attr = 0;
    FlushCache(0);
    id = sceSifSetDma(&transfer, 1);
    while (sceSifDmaStat(id) >= 0)
        ;
    return size;
}
