/* overlay_instance_node_create 0x184d70: matching trial (MATCH, 2026-11-08). Builds a RenderWare PS2 "all" pipeline with a
 * single PS2All node, sets that node's callback (0x183f40) and inner pipeline, and returns the finished pipeline. */
typedef struct RxPipeline {
    char pad0[44];
    int flags_a;        /* 44 */
    int flags_b;        /* 48 */
} RxPipeline;
typedef struct RxNodeDefinition { char *name; } RxNodeDefinition;
typedef struct RxNode RxNode;

extern RxPipeline *RxPipelineCreate(void);                                  /* 0x268218 */
extern RxPipeline *RxPipelineLock(RxPipeline *pipeline);                    /* 0x269d68 */
extern RxNodeDefinition *RxNodeDefinitionGetPS2All(void);                   /* 0x22c0b8 */
extern RxPipeline *RxLockedPipeAddFragment(RxPipeline *p, int a, RxNodeDefinition *d, int b);   /* 0x269ef0 */
extern RxNode *RxPipelineFindNodeByName(RxPipeline *p, char *name, int a, int b);   /* 0x26a4e8 */
extern RxPipeline *RxLockedPipeUnlock(RxPipeline *p);                       /* 0x269718 */
extern void RxPipelineNodePS2AllSetCallBack(RxNode *node, int which, void (*callback)(void));  /* 0x22c0c8 */
extern void rwsky_ps2_all_set_inner_pipeline(RxNode *node, void *inner);    /* 0x22c110 */
extern void overlay_instance_node_callback(void);                           /* 0x183f40 */

RxPipeline *overlay_instance_node_create(void *inner)
{
    RxPipeline *pipeline = RxPipelineCreate();
    RxPipeline *locked;
    RxNodeDefinition *definition;
    RxNode *node;

    pipeline->flags_a = 278;
    pipeline->flags_b = 1;
    locked = RxPipelineLock(pipeline);
    definition = RxNodeDefinitionGetPS2All();
    locked = RxLockedPipeAddFragment(locked, 0, definition, 0);
    RxPipelineFindNodeByName(locked, definition->name, 0, 0);
    locked = RxLockedPipeUnlock(locked);
    node = RxPipelineFindNodeByName(locked, definition->name, 0, 0);
    RxPipelineNodePS2AllSetCallBack(node, 1, overlay_instance_node_callback);
    rwsky_ps2_all_set_inner_pipeline(node, inner);
    return locked;
}
