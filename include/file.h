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

/* File I/O of the 0x157a00-0x158100 group (addresses and roles from the disassembly; labels in the comments). */
int sceLseek(int fd, int offset, int whence);   /* 0x299490: Sony's; named in the export (whence 0 start, 2 end) */
int sceWrite(int fd, const void *buffer, int size);   /* 0x299938: Sony's; named in the export */
int file_seek(int fd, int offset, int whence);   /* 0x157bc8: sceLseek, called not tail-called (verified) */
int file_read_wait(int fd, void *buffer, int size);   /* 0x157be8: sceRead, then polls sceIoctl command 1 until it reports done; returns 1 (verified) */
int file_load_into_buffer(void *buffer, const char *name, int size);   /* 0x157b10: reads `name` (all of it when size is 0) into buffer; returns file_read_wait's result, 0 if it cannot be opened (verified) */
void file_write_all(const char *name, const void *buffer, int size);   /* 0x157c30: creates/truncates `name` (flags 0x602) and writes the buffer; prints a message when the open fails but goes on (verified) */

/* RenderWare's memory function table (RwMemoryFunctions; named by the export through RwOsGetMemoryInterface). */
typedef struct RwMemoryInterface {
    void *(*allocate)(unsigned int size);   /* +0x00 (verified: file_load_alloc) */
    void (*release)(void *memory);          /* +0x04 (verified: file_free_alloc) */
} RwMemoryInterface;
RwMemoryInterface *RwOsGetMemoryInterface(void);   /* 0x23d7c8 */
void *rw_file_open(const char *name, const char *mode);   /* 0x159b70 (inferred: fopen) */
int rw_file_get_length(void *file);   /* 0x159978 (inferred) */
int rw_file_read(void *buffer, int size, int count, void *file);   /* 0x159c70 (inferred: fread) */
int rw_file_close(void *file);   /* 0x159b90 (inferred) */

/* The record file_load_alloc returns: 8 bytes allocated through the RenderWare allocator (verified). */
typedef struct LoadedFile {
    void *data;     /* +0x00 the file's bytes, allocated through the same allocator (verified) */
    int size;       /* +0x04 their length (verified) */
} LoadedFile;
LoadedFile *file_load_alloc(const char *name);   /* 0x157f90: whole file into allocated memory, 0 if it cannot be opened (verified) */

#endif
