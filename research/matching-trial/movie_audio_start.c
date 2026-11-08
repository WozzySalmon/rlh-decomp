/* movie_audio_start 0x1566c8: matching trial (MATCH, 2026-11-08). Sets the SPU input volume to maximum,
 * starts the streaming transfer from the movie's IOP buffer via a libsd remote call, sets state 2. */
typedef struct MovieAudio {
    int state;          /* 0 */
    char pad0[64];
    int buffer_base;    /* 68 */
    int size;           /* 72 */
    char pad1[4];
    int buffer_offset;  /* 80 */
} MovieAudio;

extern void spu_set_input_volume(int volume);
extern int sceSdRemote(int a, long b, int c, int d, int e, int f, int g);

void movie_audio_start(MovieAudio *m)
{
    spu_set_input_volume(0x7fff);
    sceSdRemote(1, 0x80e0, 0, 19, m->buffer_base, (m->size / 1024) * 1024, m->buffer_base + m->buffer_offset);
    m->state = 2;
}
