/* model_name.h: the game's name plugin of RenderWare materials (0x1d3168-0x1d33c0): 8 bytes per object, the first the name string pointer.
 * The files that define the plugin's callbacks own name_plugin_offset (gp-relative), so they cannot include renderware.h, which declares it
 * for everyone else; the RenderWare calls they need are declared here. Labels: verified, inferred. */
#ifndef MODEL_NAME_H
#define MODEL_NAME_H
#include "rlh.h"
#include "matanim.h"   /* RpMaterialRegisterPlugin */

typedef struct ModelNameData {   /* the plugin's 8 bytes in a material, at name_plugin_offset (verified: model_name_plugin_stream_read) */
    char *name;                  /* +0x00 the name string, from mem_alloc_tracked (verified) */
    int surface;                 /* +0x04 the surface kind shots read: 0 no texture, 1 texture without a mask name, 2 with one, 3 mask name starting "CR_" (verified from the stores; the "CR_" tag inferred) */
} ModelNameData;
void *model_name_plugin_construct(void *object) AT_FN(0x1d3168);   /* the plugin's constructor: clears the name pointer (unnamed in the export; written in anim_compress_keys.c) */
void *model_name_plugin_destruct(void *object);                 /* 0x1d3180: frees the name (export's name) */
void *model_name_plugin_stream_read(void *stream, int length, void *object);   /* 0x1d3238 (export's name; arguments inferred from the other two callbacks) */
void *model_name_plugin_stream_write(void *stream, int length, char *object);  /* 0x1d31c8: writes the name's length (16 bits) and its bytes; returns the stream (verified) */
int model_name_plugin_stream_size(char *object);                /* 0x1d3320: the name's length + 2, or 0 with no name (verified) */

int RpMaterialRegisterPluginStream(int plugin_id, void *read, void *write, void *size);   /* 0x21fb40 (arguments verified from the call) */
void *RwStreamWrite(void *stream, void *buffer, int size);      /* 0x23e640: returns the stream (inferred; the result is unused by the name plugin) */

#endif
