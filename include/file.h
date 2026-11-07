/* file.h: reading files from the disc (Sony file I/O). */
#ifndef FILE_H
#define FILE_H
#include "rlh.h"

int sceOpen(const char *path, int mode);        /* Sony's; named in the export */
int sceClose(int fd);
int file_open_read(const char *name, int mode); /* 0x1579d0: a cdrom0: path from `name`, opened with `mode` (verified) */
void file_close(int fd) AT(0x157a08);           /* a jump to sceClose (verified) */
int file_length_from_handle(int fd) AT(0x157ab8);
int file_size(const char *name);   /* 0x157a60: bytes, 0 if it cannot be opened */
void cdrom_path_build(const char *name, char *out);   /* 0x1b36f8 */

#endif
