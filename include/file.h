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
void *rw_file_open_impl(const char *name, const char *mode);   /* 0x159a80: the open behind rw_file_open: a cdrom0: path from `name`, a 0xa014-byte record from mem_alloc_tracked, the mode parsed by rw_file_parse_open_mode; the record, or 0 when the mode is empty or the open or a seek fails (verified: disassembly) */
int rw_file_exists(const char *name);   /* 0x159c10: opens `name` with mode "r" through the default RenderWare file interface and closes it again; 1 if it opened (verified) */
int rw_file_write(const void *buffer, int size, int count, void *file);   /* 0x159dd0 (inferred: fwrite) */
int rw_file_seek(void *file, long offset, int whence);   /* 0x159eb8 (inferred: fseek, RenderWare's long offset (verified: the 64-bit adds); whence 0 start, 1 current, 2 end) */
char *rw_file_gets(char *buffer, int size, void *file);   /* 0x15a040 (inferred: fgets) */
int rw_file_puts(const char *text, void *file);   /* 0x15a190 (inferred: fputs) */
int rw_file_eof(void *file);   /* 0x15a258 (inferred: feof) */
/* The buffered file record of the game's file layer (RwFile in movie.h knows only the length): a 0xa000-byte read
 * buffer, then four words (offsets verified from rw_file_open_impl, which writes them all). Accessors, as RwFile is
 * not to change: */
#define RWFILE_HANDLE(f)  (*(int *)((char *)(f) + 0xa000))   /* the Sony file descriptor */
#define RWFILE_POSITION(f) (*(int *)((char *)(f) + 0xa004))  /* the file position the reads and writes are at */
#define RWFILE_LENGTH(f)  (*(int *)((char *)(f) + 0xa008))    /* the file's length (the same word as RwFile.length) */
#define RWFILE_BUFFERED(f) (*(unsigned int *)((char *)(f) + 0xa00c))   /* the read position inside the 0xa000-byte buffer; 0xa000 = nothing buffered */
#define RWFILE_BUFFER_SIZE 0xa000
/* RenderWare's file function table (RwFileFunctions, 11 entries, 0x2c bytes, in the engine instance at 0x3dd0c4; the order
 * verified from rw_file_interface_install, which fills entries 0 to 8 and 9 with a stub; the types from the functions'
 * own parameters). The game's layer in this file replaces them. */
typedef struct RwFileFunctions {
    int (*exists)(const char *name);                                        /* +0x00 */
    void *(*open)(const char *name, const char *mode);                      /* +0x04 */
    int (*close)(void *file);                                               /* +0x08 */
    int (*read)(void *buffer, int size, int count, void *file);             /* +0x0c */
    int (*write)(const void *buffer, int size, int count, void *file);      /* +0x10 */
    char *(*gets)(char *buffer, int size, void *file);                      /* +0x14 */
    int (*puts)(const char *text, void *file);                              /* +0x18 */
    int (*eof)(void *file);                                                 /* +0x1c */
    int (*seek)(void *file, long offset, int whence);                       /* +0x20 */
    int (*flush)(void *file);                                               /* +0x24 (the game installs rw_file_flush_stub) */
    int (*tell)(void *file);                                                /* +0x28 (left as it was; role from the library's defaults) */
} RwFileFunctions;
RwFileFunctions *RwOsGetFileInterface(void);   /* 0x23b798: the engine's table */
int rw_file_flush_stub(void *file) AT_FN(0x15a2b0);   /* unnamed (2 words: jr ra, v0 = 0): the stub the game installs as the table's flush; it sits after rw_file_eof inside the export's range for it (verified: disassembly) */
extern int rw_file_plugin_offset AT(0x411230);   /* the offset RenderWare gave the file-interface plugin in the engine instance (0x3dd000 +): where the saved default table lives (verified: rw_file_interface_install stores it, restore reads it) */
extern int rw_file_install_count AT(0x411234);   /* how many times the game's file interface is installed (verified: install adds 1, restore takes 1) */
void *rw_file_interface_install(void *engine, int offset, int size);   /* 0x15a2b8: the plugin constructor: saves the default table at the plugin's offset and puts the game's functions in the table (verified) */
void *rw_file_interface_restore(void *engine, int offset, int size);   /* 0x15a400: the destructor: copies the saved table back and counts the install down (verified) */

/* The record file_load_alloc returns: 8 bytes allocated through the RenderWare allocator (verified). */
typedef struct LoadedFile {
    void *data;     /* +0x00 the file's bytes, allocated through the same allocator (verified) */
    int size;       /* +0x04 their length (verified) */
} LoadedFile;
LoadedFile *file_load_alloc(const char *name);   /* 0x157f90: whole file into allocated memory, 0 if it cannot be opened (verified) */

#endif
