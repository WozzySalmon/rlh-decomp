/* movie_open_file 0x159338: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the IOP buffer
 * size is 0x28010 (lui 2, ori 0x8010), not 0x8010; the C had the wrong size).
 * Opens the movie `name` on the disc through the CD stream: builds the cdrom0: path, restarts the stream (stop,
 * sync, disk-ready), allocates a 0x28010-byte IOP buffer (verified: lui 2, ori 0x8010) and initialises the stream with it, looks the file up
 * (without its "cdrom0:" prefix) and starts the stream at its first sector. When the lookup fails it prints the
 * CD error by name and hangs forever. Returns 1. Verified: disassembly and strings; the roles inferred. */
#include "movie.h"
#include "file.h"
#include "movie_audio.h"
#include "system.h"

int movie_open_file(MovieFile *file, const char *name)
{
    char path[256];
    char stream_mode[8];
    int iop_buffer;

    cdrom_path_build(name, path);
    file->on_cd = 1;
    debug_printf("HATING LIFE for file %s (reduced: %s)\n", name, name + 7);
    if (file->on_cd) {
        debug_printf("FILE->IsOnCD\n");
        sceCdStStop();
        sceCdSync(0);
        sceCdDiskReady(0);
        file->cd_lsn = 0;
    } else
        file->cd_lsn = 1;
    iop_buffer = sceSifAllocIopHeap(0x28010);
    file->iop_buffer = iop_buffer;
    sceCdStInit(80, 5, ((unsigned int)iop_buffer + 15) / 16 * 16);
    if (sceCdSearchFile(&file->cd_lsn, path + 7) == 0) {
        switch (sceCdGetError()) {
        case -1:
            debug_printf("CDError:  SCECdErFAIL\n");
            break;
        case 0:
            debug_printf("CDError:  SCECdErNO\n");
            break;
        case 50:
            debug_printf("CDError:  SCECdErEOM\n");
            break;
        case 49:
            debug_printf("CDError:  SCECdErTRMOPN\n");
            break;
        case 48:
            debug_printf("CDError:  SCECdErREAD\n");
            break;
        case 20:
            debug_printf("CDError:  SCECdErCUD\n");
            break;
        case 19:
            debug_printf("CDError:  SCECdErNORDY\n");
            break;
        case 1:
            debug_printf("CDError:  SCECdErABRT\n");
            break;
        default:
            debug_printf("CDError:  default\n");
            break;
        }
        for (;;)
            ;
    }
    file->size = file->cd_size;
    stream_mode[0] = 0;
    stream_mode[1] = 0;
    stream_mode[2] = 0;
    sceCdStStart(file->cd_lsn, stream_mode);
    return 1;
}
