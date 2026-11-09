/* pool.h: the fixed pools the game takes actors and bodies from
 * (pool_take 0x1babd8 / pool_release 0x1bac60). */
#ifndef POOL_H
#define POOL_H
#include "rlh.h"

typedef struct Pool {
    void (*refill)(int);         /* +0x00 called (with the cursor) when every element is out; 0 = none (verified: pool_take) */
    char unknown_04[8];
    int header_size;             /* +0x0c bytes before each element; its first word is the element's slot in items (verified: pool_release) */
    int stride;                  /* +0x10 bytes from one record to the next (verified: pool_release) */
    int records;                 /* +0x14 address of the first record (inferred: pool_release subtracts it from the header address) */
    void **items;                /* +0x18 element pointers; [0, next) are out, the rest free (verified) */
    int count;                   /* +0x1c elements in the pool; 0 = an empty pool (verified) */
    int next;                    /* +0x20 the cursor: items[next] is the next to hand out (verified) */
    char unknown_24[0x24];
} Pool;   /* the record is open; its size is the gap between the two pools (inferred) */
extern Pool actor_pool AT(0x523618);   /* actors (verified: actor_pool_take) */
extern Pool body_pool AT(0x523660);    /* collision bodies (verified: body_pool_take) */

/* The pool's array of element pointers (+0x18; verified: actors_delete_level, actors_free_deleted). */
#define POOL_ITEMS(pool) (*(void ***)((char *)(pool) + 0x18))

void *pool_take(Pool *pool);                    /* 0x1babd8: the next free element, 0 when none (inferred) */
int pool_release(Pool *pool, void *element);    /* 0x1bac60: 1 when taken back, 0 if not a handed-out element (verified) */

void *actor_pool_take(void);                    /* 0x195678 */
void actor_pool_release(void *actor);           /* 0x195518 */
void *body_pool_take(void);                     /* 0x195698 */
void body_pool_release(void *body);             /* 0x195528 */
void pool_construct(Pool *pool);                /* 0x1ba8a0: builds the pool (only the pool is passed; verified from actor_pools_init's call) */
void pool_destroy(Pool *pool, int flags);       /* 0x1ba918: flags 2 in both calls of body_pool_unref (verified) */
/* How many users hold each pool: the first reference constructs it and the last destroys it (verified:
 * actor_pools_init, body_pool_unref; gp-relative words of that file). */
extern int body_pool_refs AT(0x411460);
extern int actor_pool_refs AT(0x411464);
void body_pool_unref(void);                     /* 0x195538 */
void actor_pools_init(void);                    /* 0x195598 */
int *actor_list(void);   /* 0x1956b8: returns 0x523638, the actor pool's cursor word &actor_pool.next, the value
                            actor_pools_init stores at 0x410148 (verified) */

#endif
