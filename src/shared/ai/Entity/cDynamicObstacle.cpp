// cDynamicObstacle (shared/ai/Entity/cDynamicObstacle.cpp), raw-offset style; class layout not yet modelled.
#include <xtl.h>

extern const float Glob_820722DC; // 0.0f

// retail 82160F20: refresh obstacle extents from the entity's bounds (entity vtbl+0x164 fills min/max)
void cDynamicObstacle_UpdateExtents_82160F20(char* pThis, char* pEntity)
{
    if (*(int*)(pEntity + 0x98) == 0)
        return;
    float bounds[8]; // [0..2] min, [4..6] max (0x50/0x60 on retail stack)
    bounds[0] = Glob_820722DC; bounds[1] = Glob_820722DC; bounds[2] = Glob_820722DC;
    bounds[4] = Glob_820722DC; bounds[5] = Glob_820722DC; bounds[6] = Glob_820722DC;
    ((void (*)(void*, void*))(*(void***)pEntity)[0x164 / 4])(pEntity, bounds);
    float sx = bounds[4] - bounds[0];
    float sy = bounds[5] - bounds[1];
    float sz = bounds[6] - bounds[2];
    *(float*)(pThis + 0x7C) = sx;
    *(float*)(pThis + 0x80) = sy;
    *(float*)(pThis + 0x84) = sz;
    *(float*)(*(char**)(pThis + 0x6C) + 4) = sx;
    *(float*)(*(char**)(pThis + 0x74) + 4) = *(float*)(pThis + 0x80);
    *(float*)(*(char**)(pThis + 0x70) + 4) = *(float*)(pThis + 0x84);
}
