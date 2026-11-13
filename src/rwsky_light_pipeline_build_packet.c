/* rwsky_light_pipeline_build_packet 0x189370: material callback (slot 4) of the lit-geometry pipeline. It unpacks
 * the mesh's vertices into the instance's buffers: for each of four clusters (xyz; uv; the vertex's colour word; the
 * three floats after it, scaled by 127 and cut to bytes) whose attribute bit and atomic flag are both set, it walks
 * the record's strips and writes one vertex per iteration at the index the mesh's index table gives. A strip is the
 * record's strip length; after it the buffer steps on by the record's advance, and the last, short strip steps back
 * first. The table at 0x3f90b0 holds the byte pairs the mesh format selects (shifts, steps, the corner cycle); the
 * mesh's flag 0x100 keeps it as the index table, and without the flag the table comes from the instance's record and
 * the two byte pairs swap. Returns 1 (verified from the words; the roles of the fields are inferred). */
#include "fx_light.h"
#include "renderware.h"

#define LIGHT_VERTEX_SIZE 36     /* the unpacked record: xyz floats, the colour word, three floats, uv floats */

/* One vertex's index: the halfword the index table holds at one shifted bit position, plus the other shifted bit
 * position. The table's bytes are shift counts (0xff, which the shift instruction masks to 31, means none). */
static unsigned int light_vertex_index(const unsigned char *indexbase, const unsigned char *shifts,
                                       const unsigned char *adds, unsigned int bit, int corner)
{
    unsigned int offset;

    offset = (bit << (shifts[corner] & 31)) << 1;
    return (*(const unsigned short *)(indexbase + offset) + (bit << (adds[corner] & 31))) & 0xffff;
}

int rwsky_light_pipeline_build_packet(ModelInstance *instance)
{
    LightNodeExtra *extra = (LightNodeExtra *)((char *)instance + 0x2c);
    LightMeshData *data = (LightMeshData *)(*(char **)extra->mesh_data + 0x18);
    RpAtomic *atomic = instance->atomic;
    unsigned int atomic_flags = *(const unsigned int *)atomic;   /* the RwObject flags word: the type byte first */
    unsigned int mesh_flags = instance->mesh->flags;
    unsigned int attributes = extra->attributes;
    const unsigned char *vertices = (const unsigned char *)atomic->unpacked_vertices;
    const unsigned char *indexbase;
    const unsigned char *shifts;
    const unsigned char *adds;
    const unsigned char *steps;
    unsigned char corner_cycle;
    unsigned int bitpos;
    int strip_step;
    int count = data->count;

    if ((mesh_flags & 2) != 0) {
        shifts = light_vertex_table + 9;
        adds = light_vertex_table + 12;
        steps = light_vertex_table + 15;
        corner_cycle = light_vertex_table[7];
        bitpos = light_vertex_table[8];
    } else {
        shifts = light_vertex_table + 4;
        adds = light_vertex_table + 5;
        steps = light_vertex_table + 6;
        corner_cycle = light_vertex_table[2];
        bitpos = light_vertex_table[3];
    }
    indexbase = light_vertex_table;
    if ((mesh_flags & 0x100) == 0) {
        const unsigned char *swap = shifts;

        shifts = adds;
        adds = swap;
        indexbase = (const unsigned char *)*(void **)extra->index_record;
    }
    strip_step = ((mesh_flags & 1) != 0) ? 2 : ((mesh_flags & 8) != 0);

    if ((attributes & 0x10) != 0 && (atomic_flags & 0x08) != 0) {
        unsigned char *dest = (unsigned char *)data->dest + data->xyz_cluster * 16;
        int remaining = count;
        int corner = 0;
        unsigned int bit = bitpos;

        while (remaining > 0) {
            unsigned char *out;
            int segment;
            int i;

            if (data->strip_length < remaining) {
                segment = data->xyz_end;
                remaining -= data->xyz_end - strip_step;
            } else {
                dest -= (int)data->xyz_back * 16;
                segment = remaining;
                remaining = 0;
            }
            out = dest;
            for (i = 0; i < segment; i++) {
                const float *source = (const float *)(vertices
                    + light_vertex_index(indexbase, shifts, adds, bit, corner) * LIGHT_VERTEX_SIZE);

                out[0] = ((const unsigned char *)source)[0];
                out[1] = ((const unsigned char *)source)[1];
                out[2] = ((const unsigned char *)source)[2];
                out[3] = ((const unsigned char *)source)[3];
                out[4] = ((const unsigned char *)source)[4];
                out[5] = ((const unsigned char *)source)[5];
                out[6] = ((const unsigned char *)source)[6];
                out[7] = ((const unsigned char *)source)[7];
                out[8] = ((const unsigned char *)source)[8];
                out[9] = ((const unsigned char *)source)[9];
                out[10] = ((const unsigned char *)source)[10];
                out[11] = ((const unsigned char *)source)[11];
                out += 12;
                bit += steps[corner];
                corner = (corner_cycle >> (corner * 2)) & 3;
            }
            bit -= strip_step;
            dest += (int)data->xyz_advance * 16;
        }
    }

    if ((attributes & 0x80) != 0 && (atomic_flags & 0x01) != 0) {
        unsigned char *dest = (unsigned char *)data->dest + data->uv_cluster * 16;
        int remaining = count;
        int corner = 0;
        unsigned int bit = bitpos;

        while (remaining > 0) {
            unsigned char *out;
            int segment;
            int i;

            if (data->strip_length < remaining) {
                segment = data->uv_end;
                remaining -= data->uv_end - strip_step;
            } else {
                dest -= (int)data->uv_back * 16;
                segment = remaining;
                remaining = 0;
            }
            out = dest;
            for (i = 0; i < segment; i++) {
                const unsigned char *source = vertices
                    + light_vertex_index(indexbase, shifts, adds, bit, corner) * LIGHT_VERTEX_SIZE + 0x1c;

                out[0] = source[0];
                out[1] = source[1];
                out[2] = source[2];
                out[3] = source[3];
                out[4] = source[4];
                out[5] = source[5];
                out[6] = source[6];
                out[7] = source[7];
                out += 8;
                bit += steps[corner];
                corner = (corner_cycle >> (corner * 2)) & 3;
            }
            bit -= strip_step;
            dest += (int)(short)data->uv_advance * 16;
        }
    }

    if ((attributes & 0x40) != 0 && (atomic_flags & 0x10) != 0) {
        unsigned char *dest = (unsigned char *)data->dest + data->colour_cluster * 16;
        int remaining = count;
        int corner = 0;
        unsigned int bit = bitpos;

        while (remaining > 0) {
            unsigned char *out;
            int segment;
            int i;

            if (data->strip_length < remaining) {
                segment = data->colour_end;
                remaining -= data->colour_end - strip_step;
            } else {
                dest -= (int)data->colour_back * 16;
                segment = remaining;
                remaining = 0;
            }
            out = dest;
            for (i = 0; i < segment; i++) {
                const unsigned char *source = vertices
                    + light_vertex_index(indexbase, shifts, adds, bit, corner) * LIGHT_VERTEX_SIZE + 0x0c;

                out[0] = source[0];
                out[1] = source[1];
                out[2] = source[2];
                out[3] = source[3];
                out += 4;
                bit += steps[corner];
                corner = (corner_cycle >> (corner * 2)) & 3;
            }
            bit -= strip_step;
            dest += (int)data->colour_advance * 16;
        }
    }

    if ((attributes & 0x10) != 0 && (atomic_flags & 0x08) != 0) {
        unsigned char *dest = (unsigned char *)data->dest + data->colour_f_cluster * 16;
        int remaining = count;
        int corner = 0;
        unsigned int bit = bitpos;

        while (remaining > 0) {
            unsigned char *out;
            int segment;
            int i;

            if (data->strip_length < remaining) {
                segment = data->colour_f_end;
                remaining -= data->colour_f_end - strip_step;
            } else {
                dest -= (int)data->colour_f_back * 16;
                segment = remaining;
                remaining = 0;
            }
            out = dest;
            for (i = 0; i < segment; i++) {
                const float *source = (const float *)(vertices
                    + light_vertex_index(indexbase, shifts, adds, bit, corner) * LIGHT_VERTEX_SIZE);

                out[0] = (unsigned char)(int)(source[4] * 127.0f);
                out[1] = (unsigned char)(int)(source[5] * 127.0f);
                out[2] = (unsigned char)(int)(source[6] * 127.0f);
                out += 3;
                bit += steps[corner];
                corner = (corner_cycle >> (corner * 2)) & 3;
            }
            bit -= strip_step;
            dest += (int)data->xyz_advance * 16;
        }
    }

    return 1;
}
