/* file.h: reading files from the disc (Sony file I/O). */
#ifndef FILE_H
#define FILE_H
#include "rlh.h"

int sceOpen(const char *path, int mode);        /* Sony's; named in the export */
int sceClose(int fd);
int sceRead(int fd, void *buffer, int size);          /* Sony's; named in the export */
int sceIoctl(int fd, int command, void *argument);   /* Sony's; named in the export (command 1 polled by sound_load_bank until the argument is 0) */
int file_open_read(const char *name, int mode); /* 0x1579d0: a cdrom0: path from `name`, opened with `mode` (verified) */
void file_close(int fd);           /* a jump to sceClose (verified) */
int file_length_from_handle(int fd);
int file_size(const char *name);   /* 0x157a60: bytes, 0 if it cannot be opened */
void cdrom_path_build(const char *name, char *out);   /* 0x1b36f8 */
void cdrom_require_file(const char *name);   /* 0x1b37e8: loads an IOP module from the disc, hangs when it cannot (inferred) */
int sceSifLoadModule(const char *path, int args, const char *argp);   /* Sony's; named in the export */
void *anim_clip_load_file(char *path);   /* 0x158088: reads the file into a buffer, 0 when it cannot (inferred from anim_clip_register) */
void file_free_alloc(void *buffer);      /* 0x158040: frees such a buffer (inferred) */

#endif
