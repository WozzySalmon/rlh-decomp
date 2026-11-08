/* shadow_render_actor_silhouette 0x153a68: clears the shadow camera and renders the actor's model and its visible attached children into it (all lighting, texturing and blending off), builds shadow_state.projection from the camera's frame (inverse, scaled by -0.5 / view width and 1 / (view width + 2), shifted by 0.5), and records the actor's target position (or its position) as the caster's. */
#include "shadow.h"
#include "joint_pose.h"

void shadow_render_actor_silhouette(Actor *actor)
{
    unsigned int clear_colour[3];
    int saved_state;
    RwV3d scale;
    RwV3d translation;
    RwCamera *camera;
    float width;
    Actor *child;
    RwV3d *position;

    clear_colour[0] = shadow_clear_colour[0];
    clear_colour[1] = shadow_clear_colour[1];
    clear_colour[2] = shadow_clear_colour[2];
    RwCameraClear(shadow_state.camera, clear_colour, 1);
    if (!RwCameraBeginUpdate(shadow_state.camera))
        return;
    RwRenderStateGet(1, &saved_state);
    RwRenderStateSet(1, 0);
    RwRenderStateSet(6, 0);
    RwRenderStateSet(8, 0);
    RwRenderStateSet(11, 1);
    RwRenderStateSet(10, 2);
    RwRenderStateSet(14, 0);
    for (child = actor->first_child; child != 0; child = child->next_child) {
        if (!(child->flags & 8))
            RpClumpRender(child->anim->clump);
    }
    RpClumpRender(actor->anim->clump);
    RwRenderStateSet(1, saved_state);
    RwCameraEndUpdate(shadow_state.camera);
    camera = shadow_state.camera;
    RwMatrixInvert(&shadow_state.projection, &camera->frame->modelling);
    width = camera->view_window_x;
    scale.x = -0.5f / width;
    scale.y = -0.5f / width;
    scale.z = 1.0f / (width + 2.0f);
    RwMatrixScale(&shadow_state.projection, &scale, 2);
    translation.x = 0.5f;
    translation.y = 0.5f;
    translation.z = 0.0f;
    RwMatrixTranslate(&shadow_state.projection, &translation, 2);
    RwMatrixUpdate(&shadow_state.projection);
    if (actor->attach != 0)
        position = actor_target_position(actor->attach);
    else
        position = &actor->pos;
    shadow_state.caster_position = *position;
}
