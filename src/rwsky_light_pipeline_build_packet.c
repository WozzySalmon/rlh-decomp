/* rwsky_light_pipeline_build_packet 0x189370: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since
 * it is written plainly over an array of field records, the attribute word is an enum read afresh in each test, and
 * the setup is one do { } while (0)).
 * Material callback (slot 4) of the lit-geometry pipeline: writes the mesh's
 * vertices into its cached packet, one attribute at a time: the position, the texture coordinates, the colour and the
 * normal (its floats times 127, as bytes), each when the instance asks for it and the vertices have it (the flags in the
 * atomic's first word). An attribute's vertices lie in batches: a full one holds the field's `count`, and the next starts
 * `overlap` vertices back (2 for a strip); the last, short one is moved back by `reverse`. The vertex numbers come from
 * the mesh's index table or, with the mesh's flag 0x100, are made by the byte table at 0x3f90b0: for each corner of a
 * triangle a shift for the lookup, a shift for what is added to it and a step, with the order of the corners in `cycle`.
 * Returns 1 (verified: the instructions; the fields' meanings are inferred). The setup is one `do { } while (0)`, a macro
 * in the original (inferred: only so do the registers come out). */
#include "fx_light.h"
#include "renderware.h"

int rwsky_light_pipeline_build_packet(ModelInstance *instance)
{
    LightInstance *light = (LightInstance *)instance;
    LightPacketHeader *header = (LightPacketHeader *)(*light->entry + 0x18);
    RpAtomic *atomic = light->atomic;
    int count = header->count;
    unsigned short *indices;
    const unsigned char *shifts;
    const unsigned char *adds;
    const unsigned char *steps;
    unsigned int cycle;
    unsigned int start;
    int corner;
    unsigned int bit;
    int remaining;
    int overlap;

    do {
        if (light->mesh->flags & 2) {
            cycle = light_vertex_table[7];
            start = light_vertex_table[8];
            shifts = &light_vertex_table[9];
            adds = &light_vertex_table[12];
            steps = &light_vertex_table[15];
        } else {
            cycle = light_vertex_table[2];
            start = light_vertex_table[3];
            shifts = &light_vertex_table[4];
            adds = &light_vertex_table[5];
            steps = &light_vertex_table[6];
        }
        if (light->mesh->flags & 1)
            overlap = 2;
        else if (light->mesh->flags & 8)
            overlap = 1;
        else
            overlap = 0;
        if (!(light->mesh->flags & 0x100)) {
            const unsigned char *swap = shifts;

            shifts = adds;
            adds = swap;
            indices = *light->indices;
        } else {
            indices = (unsigned short *)light_vertex_table;
        }
    } while (0);
    if (light->attributes & LIGHT_POSITION) {
        if (*(unsigned int *)atomic & 8) {
            char *dest = header->data + header->field[LIGHT_FIELD_POSITION].offset * 16;
            LightVertex *vertices = (LightVertex *)atomic->unpacked_vertices;
            float *out = (float *)dest;

            corner = 0;
            bit = start;
            remaining = count;

            while (remaining > 0) {
                int run;

                if (remaining <= header->batch_size) {
                    run = remaining;
                    remaining = 0;
                    dest -= header->field[LIGHT_FIELD_POSITION].reverse * 16;
                    out = (float *)dest;
                } else {
                    run = header->field[LIGHT_FIELD_POSITION].count;
                    remaining -= run - overlap;
                }
                while (run--) {
                    unsigned short index = indices[bit << shifts[corner]] + (bit << adds[corner]);
                    RwV3d position = vertices[index].position;

                    *out++ = position.x;
                    *out++ = position.y;
                    *out++ = position.z;
                    bit += steps[corner];
                    corner = (cycle >> (corner * 2)) & 3;
                }
                bit -= overlap;
                dest += header->field[LIGHT_FIELD_POSITION].skip * 16;
                out = (float *)dest;
            }
        }
    }
    if (light->attributes & LIGHT_UV) {
        if (*(unsigned int *)atomic & 1) {
            char *dest = header->data + header->field[LIGHT_FIELD_UV].offset * 16;
            LightVertex *vertices = (LightVertex *)atomic->unpacked_vertices;
            float *out = (float *)dest;

            corner = 0;
            bit = start;
            remaining = count;

            while (remaining > 0) {
                int run;

                if (remaining <= header->batch_size) {
                    run = remaining;
                    remaining = 0;
                    dest -= header->field[LIGHT_FIELD_UV].reverse * 16;
                    out = (float *)dest;
                } else {
                    run = header->field[LIGHT_FIELD_UV].count;
                    remaining -= run - overlap;
                }
                while (run--) {
                    unsigned short index = indices[bit << shifts[corner]] + (bit << adds[corner]);

                    *out++ = vertices[index].u;
                    *out++ = vertices[index].v;
                    bit += steps[corner];
                    corner = (cycle >> (corner * 2)) & 3;
                }
                bit -= overlap;
                dest += header->field[LIGHT_FIELD_UV].skip * 16;
                out = (float *)dest;
            }
        }
    }
    if (light->attributes & LIGHT_COLOUR) {
        if (*(unsigned int *)atomic & 0x10) {
            char *dest = header->data + header->field[LIGHT_FIELD_COLOUR].offset * 16;
            LightVertex *vertices = (LightVertex *)atomic->unpacked_vertices;
            unsigned int *out = (unsigned int *)dest;

            corner = 0;
            bit = start;
            remaining = count;

            while (remaining > 0) {
                int run;

                if (remaining <= header->batch_size) {
                    run = remaining;
                    remaining = 0;
                    dest -= header->field[LIGHT_FIELD_COLOUR].reverse * 16;
                    out = (unsigned int *)dest;
                } else {
                    run = header->field[LIGHT_FIELD_COLOUR].count;
                    remaining -= run - overlap;
                }
                while (run--) {
                    unsigned short index = indices[bit << shifts[corner]] + (bit << adds[corner]);
                    RwRGBA colour = vertices[index].colour;

                    *out++ = colour.red | (colour.green << 8) | (colour.blue << 16) | (colour.alpha << 24);
                    bit += steps[corner];
                    corner = (cycle >> (corner * 2)) & 3;
                }
                bit -= overlap;
                dest += header->field[LIGHT_FIELD_COLOUR].skip * 16;
                out = (unsigned int *)dest;
            }
        }
    }
    /* the normals: tested by the position's bits and stepped by the position's skip, as the original does (verified) */
    if (light->attributes & LIGHT_POSITION) {
        if (*(unsigned int *)atomic & 8) {
            char *dest = header->data + header->field[LIGHT_FIELD_NORMAL].offset * 16;
            LightVertex *vertices = (LightVertex *)atomic->unpacked_vertices;
            signed char *out = (signed char *)dest;

            corner = 0;
            bit = start;
            remaining = count;

            while (remaining > 0) {
                int run;

                if (remaining <= header->batch_size) {
                    run = remaining;
                    remaining = 0;
                    dest -= header->field[LIGHT_FIELD_NORMAL].reverse * 16;
                    out = (signed char *)dest;
                } else {
                    run = header->field[LIGHT_FIELD_NORMAL].count;
                    remaining -= run - overlap;
                }
                while (run--) {
                    unsigned short index = indices[bit << shifts[corner]] + (bit << adds[corner]);
                    RwV3d normal = vertices[index].normal;

                    *out++ = (int)(normal.x * 127.0f);
                    *out++ = (int)(normal.y * 127.0f);
                    *out++ = (int)(normal.z * 127.0f);
                    bit += steps[corner];
                    corner = (cycle >> (corner * 2)) & 3;
                }
                bit -= overlap;
                dest += header->field[LIGHT_FIELD_POSITION].skip * 16;
                out = (signed char *)dest;
            }
        }
    }
    return 1;
}
