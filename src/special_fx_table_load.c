/* special_fx_table_load 0x1c2978: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 59 words, original 59; in the loop body the kind load sits three slots early: the original loads the record's kind after the table base and the count increment, ours right after the record's address).
 * Appends the entries of a tweaker command to the special-effect table: for each of the count (command +0x0c) records of 0x20 bytes from command +0x10 it stores the command's key (+0x08), the record's kind mapped by special_fx_kind_map, and copies the record's 28 bytes after its kind. Returns 0. There is no check against the table's 64 entries (verified from the words). */
#include "special_fx.h"

OWN(0x410544, int special_fx_table_count);   /* entries in special_fx_table (verified: special_fx_table_load adds one per entry) */

typedef struct SpecialFxRecord {
    int kind;                    /* +0x00 the script's effect kind (verified) */
    SpecialFxPayload payload;    /* +0x04 copied to the entry's payload (verified) */
} SpecialFxRecord;

typedef struct SpecialFxCommand {
    char unknown_00[0x08];
    int key;                     /* +0x08 (verified) */
    int count;                   /* +0x0c the number of records (verified) */
    SpecialFxRecord records[1];  /* +0x10 (verified) */
} SpecialFxCommand;

int special_fx_table_load(void *command)
{
    SpecialFxCommand *cmd = command;
    int i;

    for (i = 0; i < cmd->count; i++) {
        SpecialFxEntry *entry = &special_fx_table[special_fx_table_count++];
        int kind = cmd->records[i].kind;

        entry->key = cmd->key;
        entry->kind = special_fx_kind_map(kind);
        /* the payload through the record's address: as `cmd->records[i].payload' GCC builds the copy from the base
           first and the payload base's one `addu' comes out with its operands swapped (verified: the match check) */
        entry->payload = *(SpecialFxPayload *)((char *)&cmd->records[i] + 4);
    }
    return 0;
}
