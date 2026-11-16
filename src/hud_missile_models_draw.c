/* hud_missile_models_draw 0x171828: byte for byte the original's (match_check.py: MATCH, 2026-11-09 ).
 * Matched once missile_bright_alpha was declared AT, not AT_ABS (pass 2, batches 047 and 053). one-time setup for
 * the missile HUD: walks the atomics of the missile model (record 373, then record 374) and files each by the name
 * of its first material: "Spinner<n>" into missile_spinners (the first model accepts n up to 12, the second up to 3; the signed test lets n below 1
 * through), "CenterRing", "Pointer", "OuterRing" and "InnerRing" into missile_centre_ring, missile_pointer, missile_outer_ring and missile_inner_ring,
 * "Transparent" and "Opaque" keep the material's colour (+4) in missile_dim_colour and missile_bright_colour and its alpha byte (+7) in
 * missile_dim_alpha and missile_bright_alpha (verified from the words; roles inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "model.h"
#include "renderware.h"
#include "system.h"

OWN(0x40fe48, unsigned char missile_dim_colour[4]);
OWN(0x40fe50, unsigned char missile_bright_colour[4]);

typedef struct { unsigned char c[4]; } Rgba;

void hud_missile_models_draw(void)
{
    void *clump = MODEL_CLUMP(373);
    int index = 0;
    unsigned char *atomic;

    while ((atomic = model_atomic_at(clump, index)) != 0) {
        unsigned char *material;
        char *name;

        index++;
        material = rw_material_list_get_material((void *)&((RpGeometry *)ATOMIC_GEOMETRY(atomic))->materials, 0);
        name = model_name_get(material);

        if (strncasecmp(name, "Spinner", 7) == 0) {
            int n = atoi(name + 7) - 1;

            if (n < 12)
                missile_spinners[n] = material;
        } else if (strcasecmp(name, "CenterRing") == 0) {
            missile_centre_ring = material;
        } else if (strcasecmp(name, "Pointer") == 0) {
            missile_pointer = material;
        } else if (strcasecmp(name, "OuterRing") == 0) {
            missile_outer_ring = material;
        } else if (strcasecmp(name, "InnerRing") == 0) {
            missile_inner_ring = material;
        } else if (strcasecmp(name, "Transparent") == 0) {
            *(Rgba *)missile_dim_colour = *(Rgba *)&((RpMaterial *)material)->color;
            missile_dim_alpha = ((RpMaterial *)material)->color.alpha;
        } else if (strcasecmp(name, "Opaque") == 0) {
            *(Rgba *)missile_bright_colour = *(Rgba *)&((RpMaterial *)material)->color;
            missile_bright_alpha = ((RpMaterial *)material)->color.alpha;
        }
    }
    clump = MODEL_CLUMP(374);
    index = 0;
    while ((atomic = model_atomic_at(clump, index)) != 0) {
        unsigned char *material;
        char *name;

        index++;
        material = rw_material_list_get_material((void *)&((RpGeometry *)ATOMIC_GEOMETRY(atomic))->materials, 0);
        name = model_name_get(material);

        if (strncasecmp(name, "Spinner", 7) == 0) {
            int n = atoi(name + 7) - 1;

            if (n < 3)
                missile_spinners[n] = material;
        } else if (strcasecmp(name, "CenterRing") == 0) {
            missile_centre_ring = material;
        } else if (strcasecmp(name, "Pointer") == 0) {
            missile_pointer = material;
        } else if (strcasecmp(name, "OuterRing") == 0) {
            missile_outer_ring = material;
        } else if (strcasecmp(name, "InnerRing") == 0) {
            missile_inner_ring = material;
        } else if (strcasecmp(name, "Transparent") == 0) {
            *(Rgba *)missile_dim_colour = *(Rgba *)&((RpMaterial *)material)->color;
            missile_dim_alpha = ((RpMaterial *)material)->color.alpha;
        } else if (strcasecmp(name, "Opaque") == 0) {
            *(Rgba *)missile_bright_colour = *(Rgba *)&((RpMaterial *)material)->color;
            missile_bright_alpha = ((RpMaterial *)material)->color.alpha;
        }
    }
}
