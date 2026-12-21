// z:\rtw\depts\prog\libraries\shared\activitymanager\WorldMap/cSpawnPointContainer.cpp (part)
#include "fundamental/Memory.h"

class cSpawnPoint;

// retail 82137120 - PROVISIONAL name: add a spawn point to its 87x87 world-grid cell (8-byte cells: array, count).
void sub_82137120(void* pContainer, cSpawnPoint* pSpawnPoint)
{
    char* c = (char*)pContainer;
    const float* pPos = (const float*)((char*)pSpawnPoint + 0x10);
    float x = (pPos[0] + 200.0f) * *(float*)(c + 0xF214);
    float z = (pPos[2] + 4200.0f) * *(float*)(c + 0xF218);
    x = x >= 0.0f ? x : 0.0f;
    z = z >= 0.0f ? z : 0.0f;
    x = x - 87.0f >= 0.0f ? 87.0f : x;
    z = z - 87.0f >= 0.0f ? 87.0f : z;
    int nIndex = (unsigned char)(__int64)x * 0x58 + (unsigned char)(__int64)z;
    char* pCell = c + nIndex * 8;
    unsigned char nCount = (unsigned char)pCell[4];
    void* pArray;
    if (nCount == 0)
        pArray = Fun_Runtime::FunMalloc(4, 0, (eMemType)3, false, Fun_Runtime::eMemCtorType_None,
            "z:\\rtw\\depts\\prog\\libraries\\shared\\activitymanager\\WorldMap/cSpawnPointContainer.cpp", 0x55);
    else
        pArray = Fun_Runtime::FunRealloc(*(void**)pCell, (nCount + 1) * 4, 0, Fun_Runtime::eMemCtorType_None,
            "z:\\rtw\\depts\\prog\\libraries\\shared\\activitymanager\\WorldMap/cSpawnPointContainer.cpp", 0x5A);
    *(void**)pCell = pArray;
    ((cSpawnPoint**)pArray)[(unsigned char)pCell[4]] = pSpawnPoint;
    ++pCell[4];
}
