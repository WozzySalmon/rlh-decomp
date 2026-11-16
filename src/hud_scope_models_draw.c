/* hud_scope_models_draw 0x170a48: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * one-time setup for the scope HUD: walks the atomics of the scope model (record 372) and files each by the
 * name of its first material: "BearingMat<n>" (n = 1 to 12; the signed test lets n below 1 through) into scope_bearing_materials, and the atomic's geometry
 * always into scope_bearing_geometry; "PowerMat<n>" (1 to 8, unsigned test) into scope_power_materials, geometry into scope_power_geometry; "CenterRingMat" into
 * scope_ring_geometry and scope_ring_material; "Transparent" and "Opaque" keep the material's colour (+4) in scope_transparent_colour and
 * scope_opaque_colour (verified from the words; roles inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "model.h"
#include "renderware.h"
#include "system.h"

OWN(0x40fdc4, int scope_power_geometry);
OWN(0x40fdc8, int scope_bearing_geometry);
OWN(0x40fdcc, int scope_ring_geometry);
OWN(0x40fdd0, unsigned char scope_transparent_colour[4]);
OWN(0x40fdd8, unsigned char scope_opaque_colour[4]);

typedef struct { unsigned char c[4]; } Rgba;

void hud_scope_models_draw(void)
{
    void *clump = MODEL_CLUMP(372);
    int index = 0;
    unsigned char *atomic;

    while ((atomic = model_atomic_at(clump, index)) != 0) {
        void *geometry;
        unsigned char *material;
        char *name;

        index++;
        geometry = ATOMIC_GEOMETRY(atomic);
        material = rw_material_list_get_material((void *)&((RpGeometry *)geometry)->materials, 0);
        name = model_name_get(material);

        if (strncasecmp(name, "BearingMat", 10) == 0) {
            int n = atoi(name + 10) - 1;

            if (n < 12)
                scope_bearing_materials[n] = material;
            scope_bearing_geometry = (int)geometry;
        } else if (strncasecmp(name, "PowerMat", 8) == 0) {
            unsigned int n = atoi(name + 8) - 1;

            if (n < 8)
                scope_power_materials[n] = material;
            scope_power_geometry = (int)geometry;
        } else if (strcasecmp(name, "CenterRingMat") == 0) {
            scope_ring_geometry = (int)geometry;
            scope_ring_material = material;
        } else if (strcasecmp(name, "Transparent") == 0) {
            *(Rgba *)scope_transparent_colour = *(Rgba *)&((RpMaterial *)material)->color;
        } else if (strcasecmp(name, "Opaque") == 0) {
            *(Rgba *)scope_opaque_colour = *(Rgba *)&((RpMaterial *)material)->color;
        }
    }
}
