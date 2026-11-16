/* shadow_render_actor_silhouette 0x153a68: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since
 * the clear colour is a 4-byte RwRGBA copy, the children walk the list's link offset, a dead copy of the camera
 * frame's at and the stack locals are declared in the original's order, the stack addresses are set in both arms
 * of if (first), and the projection and caster addresses come from one ShadowState pointer).
 * Clears the shadow camera and renders the actor's model and its visible attached children into it (all lighting,
 * texturing and blending off), builds shadow_state.projection from the camera's frame (inverse, scaled by -0.5 /
 * view width and 1 / (view width + 2), shifted by 0.5), and records the actor's target position (or its position)
 * as the caster's. */
/* Shape notes (matching; the code does the same as before): clear_colour is the 4 bytes of shadow_clear_colour (RwRGBA, an unaligned word copy); camera_at is a dead copy of the camera frame's `at` that the original keeps (verified: its words); the children are walked by the list's link offset (ActorList.link_offset, next link at +3; verified); the two stack addresses and the caster address are set per branch of `if (first)`. */
#include "shadow.h"
#include "joint_pose.h"

void shadow_render_actor_silhouette(Actor *actor)
{
    RwRGBA clear_colour;
    RwV3d camera_at;
    RwV3d scale;
    RwV3d translation;
    RwV3d caster;
    int saved_state;
    RwCamera *camera;
    float width;
    Actor *child;
    Actor *first;
    RwV3d *ps;
    RwV3d *pt;
    RwV3d *dst;
    RwMatrix *projection;
    ShadowState *st;
    RwFrame *frame;
    RwV3d *position;

    clear_colour = *(RwRGBA *)shadow_clear_colour;
    RwCameraClear(shadow_state.camera, &clear_colour, 1);
    if (!RwCameraBeginUpdate(shadow_state.camera))
        return;
    RwRenderStateGet(rwRENDERSTATETEXTURERASTER, &saved_state);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, 0);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, 0);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, rwBLENDZERO);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, rwBLENDONE);
    RwRenderStateSet(rwRENDERSTATEFOGENABLE, 0);
    first = actor->first_child;
    if (first != 0) {
        ps = &scale;
        pt = &translation;
        for (child = first; child != 0; child = *(Actor **)((char *)((ActorList *)&actor->children_head)->link_offset + (int)child + 3)) {
            if (!(child->flags & 8))
                RpClumpRender(child->anim->clump);
        }
    } else {
        ps = &scale;
        pt = &translation;
    }
    st = &shadow_state;
    projection = &st->projection;
    dst = &st->caster_position;
    RpClumpRender(actor->anim->clump);
    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, saved_state);
    RwCameraEndUpdate(shadow_state.camera);
    camera = shadow_state.camera;
    frame = camera->frame;
    camera_at = frame->modelling.at;
    width = camera->view_window_x;
    RwMatrixInvert(projection, &frame->modelling);
    scale.y = -0.5f / width;
    scale.x = -0.5f / width;
    scale.z = 1.0f / (width + 2.0f);
    RwMatrixScale(projection, ps, 2);
    translation.y = 0.5f;
    translation.x = 0.5f;
    translation.z = 0.0f;
    RwMatrixTranslate(projection, pt, 2);
    RwMatrixUpdate(projection);
    if (actor->attach != 0)
        position = actor_target_position(actor->attach);
    else
        position = &actor->pos;
    *dst = caster = *position;
}
