/* screenshot.h: the screenshot writer (0x156e58): reads the GS frame buffer back and writes a TGA file. Labels:
 * verified, inferred, open. */
#ifndef SCREENSHOT_H
#define SCREENSHOT_H
#include "rlh.h"

/* A TGA file header: 18 bytes (verified: the copy is 18 bytes; the fields are the TGA format's). */
typedef struct TgaHeader {
    unsigned char id_length;         /* +0x00 */
    unsigned char colour_map_type;   /* +0x01 */
    unsigned char image_type;        /* +0x02 2 = uncompressed true colour */
    unsigned char colour_map[5];     /* +0x03 */
    short x_origin;                  /* +0x08 */
    short y_origin;                  /* +0x0a */
    short width;                     /* +0x0c 512 in the image (verified) */
    short height;                    /* +0x0e 448 in the image (verified) */
    unsigned char bits_per_pixel;    /* +0x10 32 */
    unsigned char descriptor;        /* +0x11 0x20: top-left origin */
} TgaHeader;
extern TgaHeader screenshot_tga_header AT(0x2db740);   /* the header copied to the front of every screenshot (verified: the address and contents) */
extern char screenshot_store_image[] AT(0x2db760);     /* the GS store-image environment (sceGsStoreImage, inferred) */

short sceGsSetDefStoreImage(void *store, short sbp, short sbw, short psm, short x, short y, short w, short h);   /* 0x276cc0: Sony's; named in the export (parameters from the SDK, inferred) */
int sceGsExecStoreImage(void *store, void *destination);   /* 0x276f80: Sony's; named in the export; -1 on a time out */
void screenshot_capture_and_save(void);   /* 0x156e58 */
/* Nonzero asks for a screenshot: game_main_tick draws the world three more times, calls screenshot_capture_and_save and clears it (verified from the words; who sets it is open). */
extern int screenshot_requested AT(0x40f9c0);

#endif
