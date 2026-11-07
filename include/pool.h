/* pool.h: the fixed pools the game takes actors and bodies from
 * (pool_take 0x1babd8 / pool_release 0x1bac60). */
#ifndef POOL_H
#define POOL_H
#include "rlh.h"

typedef struct Pool { char unknown_00[0x48]; } Pool;   /* the record is open; its size is the gap between the two pools (inferred) */
extern Pool actor_pool AT(0x523618);   /* actors (verified: actor_pool_take) */
extern Pool body_pool AT(0x523660);    /* collision bodies (verified: body_pool_take) */

/* The pool's array of element pointers (+0x18; verified: actors_delete_level, actors_free_deleted). */
#define POOL_ITEMS(pool) (*(void ***)((char *)(pool) + 0x18))

void *pool_take(Pool *pool);                    /* 0x1babd8: the next free element, 0 when none (inferred) */
void pool_release(Pool *pool, void *element);   /* 0x1bac60 */

void *actor_pool_take(void);                    /* 0x195678 */
void actor_pool_release(void *actor);           /* 0x195518 */
void *body_pool_take(void);                     /* 0x195698 */
void body_pool_release(void *body);             /* 0x195528 */

#endif
