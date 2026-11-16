/* squad_load 0x126020: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * Resets the 32 formation rows
 * (squad 0, spacing and speed 1.0, no members) and the 64 member nodes (verified), and when no table is loaded yet reads
 * the squad text: from the level's table at level_table_d0 word 0 when there is one, else the disc file "squad.txt"
 * through a 4096-byte buffer that is freed before it is parsed (verified from the words; the original reads it after the
 * free). Text: a count, then per squad a name (8 bytes kept at +0x80), a mask (slots_used) and 16 x/y pairs, split at
 * "\n " (the delimiter string at 0x40f6b0 is the file's own; inferred). Records are 0x90 bytes (verified). */
#include "creature.h"
#include "level_data.h"
#include "renderware.h"
#include "mem.h"
#include "save.h"
#include "system.h"

OWN(0x40f6a8, SquadRecord *squad_records);
OWN(0x40f6ac, int squad_count);
OWN(0x40f6b0, char squad_delimiters[16]);

typedef struct { char c[8]; } SquadName;

void squad_load(void)
{
    int i;
    int k;
    int count;
    int n;
    int next;
    char *text;
    void *stream;
    SquadRecord *record;
    char *token;

    for (k = 0; k < 32; k++) {
        formation_rows[k].squad = 0;
        formation_rows[k].spacing = 1.0f;
        formation_rows[k].members = 0;
        formation_rows[k].speed = 1.0f;
    }
    for (k = 0; k < 64; k++) {
        formation_nodes[k].creature = 0;
        formation_nodes[k].next = 0;
    }
    if (squad_records)
        return;
    if (level_table_d0) {
        text = (char *)level_table_d0->word[0];
    } else {
        stream = RwStreamOpen(2, 1, "squad.txt");
        mem_layer_push(1, 0);
        text = mem_alloc_tracked(4096);
        mem_layer_pop(1);
        RwStreamRead(stream, text, 4096);
        RwStreamClose(stream, 0);
        mem_free_tracked(text);
    }
    count = atoi(strtok(text, squad_delimiters));
    squad_count = count;
    squad_records = mem_alloc_tracked(count * 144);
    for (n = 0; n < count; n = next) {
        token = strtok(0, squad_delimiters);
        next = n + 1;
        record = &squad_records[n];
        *(SquadName *)&record->slot[16] = *(SquadName *)token;
        record->slots_used = atoi(strtok(0, squad_delimiters));
        for (i = 0; i < 16; i++) {
            record->slot[i].x = atof(strtok(0, squad_delimiters));
            record->slot[i].y = atof(strtok(0, squad_delimiters));
        }
        strtok(0, squad_delimiters);
    }
}
