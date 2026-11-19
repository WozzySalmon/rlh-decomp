/* pool.h: the fixed pools the game takes actors and bodies from
 * (pool_take 0x1babd8 / pool_release 0x1bac60). */
#ifndef POOL_H
#define POOL_H
#include "rlh.h"

typedef struct Pool {
    void (*refill)(int);         /* +0x00 called (with the cursor) when every element is out; 0 = none (verified: pool_take) */
    int align;                   /* +0x04 alignment of the storage, 0 = none (verified: pool_allocate_storage, pool_free_storage) */
    int element_size;            /* +0x08 bytes of one element after padding to align (verified: pool_allocate_storage) */
    int header_size;             /* +0x0c bytes before each element; its first word is the element's slot in items (verified: pool_release) */
    int stride;                  /* +0x10 bytes from one record to the next (verified: pool_release) */
    int records;                 /* +0x14 address of the first record (inferred: pool_release subtracts it from the header address) */
    void **items;                /* +0x18 element pointers; [0, next) are out, the rest free (verified) */
    int count;                   /* +0x1c elements in the pool; 0 = an empty pool (verified) */
    int next;                    /* +0x20 the cursor: items[next] is the next to hand out (verified) */
    char name[0x24];             /* +0x24 the pool's name (verified: pool_set_name copies to it); its length is the rest of the record (inferred) */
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
Pool *pool_construct(Pool *pool);               /* 0x1ba8a0: builds the pool and returns it (verified: v0 = the pool; only the pool is passed, from actor_pools_init's call) */
void pool_destroy(Pool *pool, int flags);       /* 0x1ba918: flags 2 in both calls of body_pool_unref (verified) */
/* How many users hold each pool: the first reference constructs it and the last destroys it (verified:
 * actor_pools_init, body_pool_unref; gp-relative words of that file). */
extern int body_pool_refs AT(0x411460);
extern int actor_pool_refs AT(0x411464);
void body_pool_unref(void);                     /* 0x195538 */
void actor_pools_unref(void) AT_FN(0x1bada0);   /* the same, another file's copy (no export entry; written in actor_pool_set_name.c) */
void actor_pools_init(void);                    /* 0x195598 */
int *actor_list(void);   /* 0x1956b8: returns 0x523638, the actor pool's cursor word &actor_pool.next, the value
                            actor_pools_init stores at 0x410148 (verified) */

extern Pool *pool_list[] AT(0x364da0);          /* every constructed pool, in order of construction; the count is pool_construct's and pool_destroy's own gp-relative word 0x4104b8 (inferred) */

void pool_set_name(Pool *pool, const char *name);              /* 0x1ba898 */
void pool_set_refill_callback(Pool *pool, void (*refill)(int));   /* 0x1ba910 */
int pool_allocate_storage(Pool *pool, int element_size, int align, int count);   /* 0x1ba9f8: 1 when made, 0 if it could not (inferred) */
void pool_build_free_list(Pool *pool);                         /* 0x1bab28 */
int pool_free_storage(Pool *pool);                             /* 0x1bab80 */
void actor_pool_set_name(const char *name);                    /* 0x1bad90 */
void actor_pools_construct_once(void);                         /* 0x1bae00 */
void actor_pool_create(int count);                             /* 0x1bae68 */
void body_pool_set_name(const char *name);                     /* 0x1baeb8 */

#endif
