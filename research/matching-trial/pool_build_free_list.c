/* pool_build_free_list 0x1bab28: matching trial (MATCH in place, 21 of 21 instructions; check.sh says LENGTH DIFFERS only because the target has a trailing alignment nop, 2026-11-08). Numbers every slot of a fixed-size pool and
 * fills its pointer table with each slot's payload address. */
typedef struct Pool {
    int pad0[3];
    int payload_offset;     /* 12 */
    int slot_size;          /* 16 */
    char *slots;            /* 20 */
    char **table;           /* 24 */
    int count;              /* 28 */
    int free_head;          /* 32 */
} Pool;

void pool_build_free_list(Pool *pool)
{
    int i;

    pool->free_head = 0;
    for (i = 0; i < pool->count; i++) {
        char *slot = pool->slots + pool->slot_size * i;
        *(int *)slot = i;
        pool->table[i] = slot + pool->payload_offset;
    }
}
