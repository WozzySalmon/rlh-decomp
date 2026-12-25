/* movie.h: the movie player's start-up, shutdown and file reading (0x158100-0x159580), and the small helpers
 * around it. Labels: verified, inferred, open. */
#ifndef MOVIE_H
#define MOVIE_H
#include "rlh.h"
#include "ring_buffer.h"
#include "movie_queue.h"
#include "ipu.h"

/* Callees in the movie code, named by the export (addresses in the comments). */
void thread_yield(void);   /* 0x158fc0: rotates the ready queue of priority 1 (verified) */
void movie_restore_scratchpad(void);   /* 0x158100 */
void movie_table_init(void);   /* 0x158158 */
void movie_free_buffers(int mode);   /* 0x158350 */
int movie_restore_graphics(int mode);   /* 0x1589e0 */
void movie_sound_resume(void);   /* 0x158af0 */
void movie_sound_pause(void);   /* 0x158af8 */
int movie_audio_buffer_ready(void);   /* 0x158fc8 */
void movie_idle_thread_entry(void);   /* 0x159310 */
void movie_audio_pump_tick(void);   /* 0x159328 */
void movie_alloc_buffers(int mode);   /* 0x1581a8 */
int movie_setup_graphics(int mode);   /* 0x158388 */
void movie_threads_start(const char *name);   /* 0x159000 */
int movie_run_playback(const char *name, int mode);   /* 0x158d08 */
void spu_set_master_volume(int volume);   /* 0x156cf8 */
int RotateThreadReadyQueue(int priority);   /* 0x295cc0: Sony's; named in the export */

/* RenderWare's resource arena (named by the export). */
int RwResourcesEmptyArena(void);   /* 0x23deb8 */
void *RwResourcesAllocateResEntry(void *owner, void **owner_ref, int size, void *destroy_notify);   /* 0x23dbb0 */
int RwResourcesFreeResEntry(void *entry);   /* 0x23dfe8 */

/* The movie player's buffers, carved from one 0x447000-byte RenderWare arena entry by movie_alloc_buffers (verified:
 * the addresses and the sizes in the disassembly; roles inferred from where movie_threads_start passes them). */
extern int movie_frame_images AT(0x411208);   /* frame image buffers, 64-aligned (passed as an uncached address to the frame queue) */
extern int movie_frame_records AT(0x41120c);  /* frame records, 64-aligned */
extern int movie_mpeg_work AT(0x411210);      /* movie_mpeg_init's t0 argument, 4112 bytes (open) */
extern int movie_idle_stack AT(0x411218);     /* the idle thread's 0x800-byte stack */
extern int movie_audio_ring_data AT(0x41121c);   /* the soundtrack ring's source buffer, 0xc000 bytes (stream_thread_init's a1) */
extern int movie_decode_stack AT(0x411224);   /* the decode thread's 0x4000-byte stack */
extern int movie_mpeg_work2 AT(0x411228);     /* movie_mpeg_init's t2 argument (open) */
extern void *movie_mpeg_buffer AT(0x411214);  /* mem_alloc_tracked(0x13c768): movie_mpeg_init's buffer (a1; a2 is its size) */
extern void *movie_bitstream_buffer AT(0x411220);   /* mem_alloc_tracked(0x80000) (movie_mpeg_init's a3) */

extern RingBuffer *movie_ring AT(0x40fa14);   /* mem_alloc_tracked(0x5000c = sizeof(RingBuffer)): the movie file's byte ring (verified: sizes; also read by the player loop as its second argument) */

/* Graphics and DMA calls the movie player makes (named by the export; arguments from the disassembly, meanings
 * of the Sony ones from the PS2 SDK's libgraph, inferred). */
int movie_subtitle_font_free(int font);   /* 0x161d28 */
void dma_restore_vif1_gif_state(void);   /* 0x1f2418 */
int dma_wait_vif1_gif_idle(int a0, int a1);   /* 0x1f24b8: returns a value (verified: movie_vsync_handler keeps it; meaning open); arguments open, both 0 */
int sceDmaReset(int mode);   /* 0x2781a8 */
int sceGsSyncV(int mode);   /* 0x276a40 */
int sceGsResetGraph(int mode, int inter, int omode, int ffmode);   /* 0x2761d0 */
void rwsky_device_restore_after_movie(void);   /* 0x2551c0 */
void rwsky_device_suspend_for_movie(void);   /* 0x2556d8 */
void rw_sky2_texcache_flush(void);   /* 0x25f888 */
void gs_fill_screen_colour(int a0, int a1, int a2, int width, int height);   /* 0x1570c0 (open: a0 to a2 are 0 here) */
void sceGsSetDefClear(void *clear, int ctxt, int x, int y, int w, int h, int r, int g, int b, int a, int z);   /* 0x276558 */
void sceGsSetDefClear2(void *clear, int ctxt, int x, int y, int w, int h, int r, int g, int b, int a, int z);   /* 0x277698 */
void sceGsSetDefDBuff(void *db, int psm, int w, int h, int ztest, int zpsm, int clear);   /* 0x276748 */
void sceGsSetHalfOffset(void *draw_env, int centerx, int centery, short halfoff);   /* 0x277610: Sony's; named in the export */
void sceGsSwapDBuff(void *db, int id);   /* 0x2769e0: Sony's; named in the export */
extern char movie_gs_dbuff[] AT(0x2dbfe0);   /* the movie's double-buffer GS environment (sceGsDBuff, inferred; 0x2dc0c0 and 0x2dc1b0 are its two clear records) */

/* The movie file record (movie_file, 0x2dbe88, 0x38 bytes): a file on the disc read by the CD stream, or a host file. */
typedef struct MovieFile {
    int on_cd;           /* +0x00 1 = read by the CD stream (sceCdSt*); movie_open_file sets it first, clears it when the stream is used? (open) */
    int size;            /* +0x04 the file's size in bytes (the CD record's size; verified: movie_open_file copies +0x0c to it; movie_player_loop reads it) */
    int cd_lsn;          /* +0x08 the CD record's first sector (sceCdSearchFile's output; verified) */
    int cd_size;         /* +0x0c the CD record's size (verified) */
    char cd_name[16];    /* +0x10 sceCdlFILE.name (inferred: Sony's layout; lsn +0x08 and size +0x0c agree) */
    unsigned char cd_date[8];   /* +0x20 (inferred) */
    unsigned int cd_flag;   /* +0x28 (inferred) */
    int iop_buffer;      /* +0x2c the IOP heap buffer for the CD stream (verified) */
    int fd;              /* +0x30 the host file descriptor (verified: sceClose / sceRead in close_file / read_data) */
    int unknown_34;      /* +0x34 nothing reads or writes it (verified: by name) */
} MovieFile;

/* The MPEG decoder state (0x2dbec0, 0xb8 bytes seen; movie_mpeg_init's first argument). */
typedef struct MovieMpeg {
    int width;               /* +0x00 the decoded picture's width in pixels (verified: movie_decode_loop passes it to
                              * movie_frame_upload_and_draw) */
    int height;              /* +0x04 its height (verified: the same call) */
    int frame_count;         /* +0x08 sceMpeg.frameCount: 0 for the first picture; a stop is taken from 11 (verified
                              * uses; name Sony's) */
    char unknown_0c[0x3c];   /* +0x0c the rest of sceMpeg (time stamps, flags, library pointer); the game reads none
                              * (inferred: Sony's layout) */
    IpuRing stream_ring;     /* +0x48 the bitstream ring, 0x60 bytes up to the state word (verified: ipu_ring_init at
                              * movie_mpeg_init, and the ring helpers' mpeg + 0x48) */
    int state;               /* +0xa8 movie_state_get / set_stop_requested / exchange (3 = decode finished; verified from the loop) */
    char unknown_ac[4];      /* +0xac nothing reads or writes it (verified: by name); a semaphore in Sony's sample
                              * decoder (inferred) */
    int dmac_handler_id;     /* +0xb0 AddDmacHandler's result (verified: movie_threads_start / shutdown) */
    int intc_handler_id;     /* +0xb4 AddIntcHandler's result (verified) */
} MovieMpeg;
extern MovieMpeg movie_mpeg_state AT(0x2dbec0);
extern MovieFile movie_file AT(0x2dbe88);   /* the movie file record (movie_open_file's first argument; open) */
extern int movie_result AT(0x40fa24);   /* the skip-button word movie_player_loop leaves; movie_run_playback returns it (inferred) */
int movie_player_loop(MovieMpeg *mpeg, RingBuffer *ring, MovieFile *file);   /* 0x158d50 */
void movie_threads_shutdown(void);   /* 0x159270 */

int movie_open_file(MovieFile *file, const char *name);   /* 0x159338 */
int movie_close_file(MovieFile *file);   /* 0x159520 */
int movie_read_data(MovieFile *file, void *buffer, int size);   /* 0x159570 */
int sceCdStStop(void);   /* 0x1f8688 */
int sceCdSync(int mode);   /* 0x1f7c60 */
int sceCdDiskReady(int mode);   /* 0x1f81c0 */
int sceCdStInit(int bufmax, int bankmax, int iop_buffer);   /* 0x1f8610 */
int sceCdSearchFile(void *file, const char *path);   /* 0x1f77f0 */
int sceCdGetError(void);   /* 0x1f8480 */
int sceCdStStart(int lsn, void *mode);   /* 0x1f8640 */
int sceCdStRead(int sectors, void *buffer, int mode, int *error);   /* 0x1f86c0 */

/* The vsync/vblank handlers and their flags (0x157788-0x1579c0). The flags the handlers' own file keeps are OWN(...)
 * in those files; this one is read by the player elsewhere. */
extern int movie_missed_frames AT(0x40fa20);   /* counts vsyncs that found no decoded frame ready; cleared by movie_wait_field_and_start and movie_clear_play_flags (inferred: movie_vsync_handler) */
int movie_vsync_handler(void);   /* 0x157788: an INTC handler (returns 0) */
int movie_vblank_end_handler(void);   /* 0x157938: an INTC handler (returns 0) */
void movie_wait_field_and_start(int field);   /* 0x157970 */
extern int movie_mode AT(0x40fa04);   /* the mode movie_setup_graphics was given (0, 1 or 2; its own OWN there; inferred) */
unsigned int movie_frame_upload_and_draw(unsigned int packet, unsigned char *image, int whole_frame, int width, int height);   /* 0x1572f8: builds the GIF packet that uploads the decoded frame (image, width x height) in 16 x 16 blocks and draws it as a sprite; `packet` is the packet buffer (parameter roles inferred) */
void movie_clear_play_flags(void);   /* 0x1579b0 */
void movie_init_debug_print(void);   /* 0x1579c0 */

void gs_push_alpha_1(unsigned long alpha);   /* 0x159770 */
int rwsky_dma_ensure_packet_space(int a0, int a1);   /* 0x24aa10: 0 when the DMA buffer has no room (capture_copy_framebuffer's call passes 1 and -18) */

/* ASCII to Shift-JIS (memory card names; 0x1597e8-0x159978). */
typedef struct SjisSymbol {
    unsigned short sjis;     /* +0x00 the full-width character (verified: the table's bytes, 0x8140 for space) */
    unsigned short ascii;    /* +0x02 the ASCII code it stands for (verified) */
} SjisSymbol;
typedef struct SjisRange {
    unsigned short first;    /* +0x00 the full-width code the range starts at (inferred: added to the offset) */
    unsigned short ascii;    /* +0x02 the ASCII code the range starts at (inferred) */
} SjisRange;
extern SjisSymbol memcard_sjis_symbols[] AT(0x2dda10);   /* the punctuation, in ASCII order (verified: the file's bytes) */
extern SjisRange memcard_sjis_ranges[3] AT(0x2dda98);   /* digits, upper case, lower case (verified 2026-11-09: the original builds 0x2dda98, where the file holds 0x824f/0x30, 0x8260/0x41, 0x8281/0x61; 0x2db4a8 was wrong, zeros) */
unsigned short memcard_ascii_to_sjis(unsigned char c);   /* 0x1597e8 */
void memcard_string_to_sjis(const char *text, unsigned short *out);   /* 0x1598d8: void, though its last statement returns a value (see the file) */

/* RenderWare's file object as the game's file layer keeps it: only the length field is known (0xa008 bytes in). */
typedef struct RwFile {
    char unknown_0000[0xa008];   /* +0x0000 RenderWare's file record up to the length; the game reads none of it
                                  * (verified: by name) */
    int length;                  /* +0xa008 the file's length (inferred: rw_file_get_length returns it) */
} RwFile;
int rw_file_parse_open_mode(const char *mode);   /* 0x159988 */

/* Sony's thread parameter block (SifThreadParam / ThreadParam; the offsets verified from the stores in movie_threads_start). */
typedef struct ThreadParam {
    int status;              /* +0x00 (not written here) */
    void *entry;             /* +0x04 */
    void *stack;             /* +0x08 */
    int stack_size;          /* +0x0c */
    void *gp;                /* +0x10 */
    int init_priority;       /* +0x14 */
    int current_priority;    /* +0x18 (not written here) */
    unsigned int attr;       /* +0x1c (not written here) */
    unsigned int option;     /* +0x20 */
    int wait_type;           /* +0x24 (inferred: Sony's ThreadParam; not written here) */
    int wait_id;             /* +0x28 (inferred) */
    int wakeup_count;        /* +0x2c (inferred) */
} ThreadParam;
/* Sony kernel calls the movie threads use (named by the export). */
int CreateThread(ThreadParam *param);   /* 0x295c50: returns the thread id */
int _StartThread(int thread, void *argument);   /* 0x295c70 */
int TerminateThread(int thread);   /* 0x295c80 */
int DeleteThread(int thread);   /* 0x295c60 */
int DisableDmac(int channel);   /* 0x296540 */
int EnableDmac(int channel);   /* 0x2965a8 */
int RemoveDmacHandler(int channel, int id);   /* 0x295bd0 */
int AddDmacHandler(int channel, int (*handler)(int), int next);   /* 0x295bb0 */
int DisableIntc(int cause);   /* 0x296470 */
int EnableIntc(int cause);   /* 0x2964d8 */
int movie_mpeg_shutdown(MovieMpeg *mpeg);    /* 0x163830: returns 1 (verified) */


/* The vsync handler's words (0x40f9c8-0x40f9d8): the handlers' own files declare the ones they use gp-relative as OWN
 * under these names; movie_threads_start clears all five with absolute stores (verified: disassembly). */
extern volatile int movie_vsync_enabled AT(0x40f9c8);
extern volatile int movie_vsync_count AT(0x40f9cc);
extern volatile int movie_frame_release_pending AT(0x40f9d0);
extern volatile int movie_vsync_word_d4 AT(0x40f9d4);   /* open */
extern volatile int movie_vsync_word_d8 AT(0x40f9d8);   /* open */
/* EE DMAC registers (verified: the stores in movie_threads_start). */
#define DMAC_CTRL (*(volatile unsigned int *)0x1000e000)   /* D_CTRL: 3 is set (DMA enable and release cycle, inferred) */
#define DMAC_STAT (*(volatile unsigned int *)0x1000e010)   /* D_STAT: 4 is written (inferred: clears the channel 2 interrupt flag) */
int movie_mpeg_init(MovieMpeg *mpeg, void *buffer, int buffer_size, void *bitstream, int a4, int a5, int a6, int a7);   /* 0x1636e8 (parameters from movie_threads_start; roles open) */
int movie_mpeg_create_decoder(MovieMpeg *mpeg, int type, int a2, int (*put)(void *, MovieChunk *, RingBuffer *), RingBuffer *ring);   /* 0x1637f8 */

int movie_video_put(void *mpeg, MovieChunk *chunk, RingBuffer *ring) AT_FN(0x1cf7f8);   /* unnamed: the MPEG put function for the video stream, movie_ring_write's twin (written in rand_bell.c) */
void movie_decode_thread_entry(MovieMpeg *mpeg);   /* 0x163a30 */

int sceMpegInit(void);   /* 0x279810: Sony's MPEG library */
int sceMpegDemuxPss(MovieMpeg *mpeg, char *data, int size, char *ring, int ring_size);   /* 0x278ce0: Sony's; feeds `size` bytes of PSS data (returns the bytes used; the last two arguments are the ring buffer and its size, inferred from the PS2 SDK) */

extern int game_gp AT(0x416f70);   /* its address is the global pointer's value (what gp holds in game code); the movie threads are started with it. An int, as Sony's samples declare _gp: GCC then builds the address in one piece, as the original has it (verified: movie_threads_start) */

void movie_state_set_stop_requested(MovieMpeg *mpeg);  /* 0x163888: sets the state word to 1 (inferred); returns nothing (verified) */
int movie_state_get(MovieMpeg *mpeg);   /* 0x163898 */
int ipu_decode_remaining(MovieMpeg *mpeg);   /* 0x163918: nonzero once the end-of-stream code is fed (inferred) */
int ipu_frames_pending(MovieMpeg *mpeg);   /* 0x1639e8: nonzero once everything is decoded (inferred) */

int movie_subtitle_init(int display_base, int width, int height, int a3);   /* 0x1618a0 (arguments from movie_setup_graphics; roles open) */
int movie_subtitle_font_load(void *font_file, int index, int a2, int a3);   /* 0x1619f0 (arguments from movie_setup_graphics; roles open) */
extern int movie_display_base AT(0x40fa28);   /* the display buffer address worked out from the GS display register (inferred) */
extern void *movie_font_buffer AT(0x40fa2c);   /* the subtitle font file's tracked buffer (verified: allocated, loaded, freed in turn) */

/* Batch 56 (matching run): the MPEG decoder glue, 0x1636e8-0x163e20. The bitstream ring is MovieMpeg.stream_ring, the
 * IpuRing at +0x48 (ipu.h; verified), and the timestamp queue at 0x2dbf08 is that same ring (movie_mpeg_state + 0x48). */
int sceMpegCreate(MovieMpeg *mpeg, void *buffer, int buffer_size);   /* 0x2798b0: Sony's (arguments inferred from movie_mpeg_init) */
int sceMpegAddCallback(MovieMpeg *mpeg, int type, int (*callback)(), void *data);   /* 0x279c18: Sony's; type 0 error, 1 no data, 2 stop DMA, 3 restart DMA, 5 timestamp (verified: movie_mpeg_init) */
int sceMpegAddStrCallback(MovieMpeg *mpeg, int type, int channel, int (*put)(void *, MovieChunk *, RingBuffer *), RingBuffer *ring);   /* 0x278fd0: Sony's */
int mpeg_stub_return_true(MovieMpeg *mpeg);   /* 0x279af0: Sony's library stub (inferred: the result is unused here) */
int mpeg_has_no_pending_frame(MovieMpeg *mpeg);   /* 0x279b60: Sony's (named by the export); nonzero when no decoded frame is pending (inferred) */
int sceMpegGetPicture(MovieMpeg *mpeg, void *destination, int size);   /* 0x279af8: Sony's (arguments inferred from movie_decode_loop) */
int sceMpegIsEnd(MovieMpeg *mpeg);   /* 0x279b50: Sony's */
int sceMpegReset(MovieMpeg *mpeg);   /* 0x279b70: Sony's */
int movie_mpeg_error_callback(void) AT_FN(0x163d98);   /* unnamed: returns 1; the callback type 0 of movie_mpeg_init (verified: 2 words, inside movie_decode_loop's exported range) */
int movie_mpeg_nodata_callback(void);   /* 0x163da0: yields, refills the ring; returns 1 */
int movie_mpeg_stop_dma_callback(void);   /* 0x163dd0 */
int movie_mpeg_restart_dma_callback(void);   /* 0x163df8 */
void movie_stream_ring_get_write_spans(MovieMpeg *mpeg, char **ptr1, int *len1, char **ptr2, int *len2);   /* 0x163818: ipu_ring_get_write_spans of the ring at +0x48 */
void movie_stream_ring_commit_bytes(MovieMpeg *mpeg, int bytes);   /* 0x163820 */
void movie_state_clear(MovieMpeg *mpeg);   /* 0x163828 */
int movie_state_exchange(MovieMpeg *mpeg, int state);   /* 0x1638a0: stores `state`, returns the old one */
void movie_timestamp_push(MovieMpeg *mpeg, long long first, long long second, int position, int length);   /* 0x1638b0: roles inferred */
int movie_stream_ring_get_fill_bytes(MovieMpeg *mpeg);   /* 0x1638f0 */
extern char movie_end_code[4] AT_ABS(0x40fba8);   /* the 4 bytes ipu_decode_remaining feeds the ring at the end of the file (inferred: 00 00 01 b7, an MPEG sequence end code; not read here) */
extern void *movie_subtitle_packet AT(0x40fbac);   /* the 16 KB subtitle DMA packet buffer: movie_decode_loop allocates it (layer 1, 16-aligned) on the first frame when subtitles are on, movie_mpeg_shutdown frees it (verified) */
int movie_decode_loop(MovieMpeg *mpeg);   /* 0x163aa0 */

#endif
