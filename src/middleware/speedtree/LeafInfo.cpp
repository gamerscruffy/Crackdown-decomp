// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Source\LeafInfo.cpp (part; PROVISIONAL layout)
// Owner evidence: allocation-assert path string of retail 8273B7A8.
#include "fundamental/Memory.h"

extern void sub_82740100(void* pRandom);                          // retail 82740100 (random generator constructor, 0x50 stack object)
extern float sub_8273FF68(void* pRandom, float fMin, float fMax); // retail 8273FF68 (random float in range)
extern void SaveGameSpew(void* pRandom);                          // retail SaveGameSpew (random generator destructor body)
extern const float Glob_82000A94;
extern const float Glob_82000A90;
extern const float Glob_82001C00;

#define LEAF_FILE "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\LeafInfo.cpp"

// retail 8273B7A8 (PROVISIONAL name): allocates the per-leaf tables for nCount frames.
// +0x2C count of random values, +0x30 count of tables, results at +0x34 (nCount), +0x38 (table pointers), +0x3C, +0x40.
void LeafInfo_AllocTables_8273B7A8(char* pThis, int nCount)
{
    *(int*)(pThis + 0x34) = nCount;
    *(float**)(pThis + 0x40) = new ((eMemType)0x3E, LEAF_FILE, 0x4F) float[*(unsigned*)(pThis + 0x2C)];
    char aRandom[0x40];
    sub_82740100(aRandom);
    float fLo = Glob_82000A94;
    for (int i = 0; i < *(int*)(pThis + 0x2C); i++)
        (*(float**)(pThis + 0x40))[i] = sub_8273FF68(aRandom, fLo, Glob_82001C00);

    float* pFrames = new ((eMemType)0x3E, LEAF_FILE, 0x5E) float[(unsigned)nCount * 16];
    *(float**)(pThis + 0x3C) = pFrames;
    for (int n = nCount * 2; n > 0; n--)
    {
        float fOne = Glob_82000A90;
        pFrames[0] = fLo;
        pFrames[1] = fOne;
        pFrames[2] = fOne;
        pFrames[3] = fOne;
        pFrames[4] = fOne;
        pFrames[5] = fLo;
        pFrames[6] = fLo;
        pFrames[7] = fLo;
        pFrames += 8;
    }

    *(float***)(pThis + 0x38) = new ((eMemType)0x3E, LEAF_FILE, 0x6F) float*[*(unsigned*)(pThis + 0x30)];
    int nFloats = *(int*)(pThis + 0x2C) * nCount * 32;
    for (int t = 0; t < *(int*)(pThis + 0x30); t++)
    {
        (*(float***)(pThis + 0x38))[t] = new ((eMemType)0x3E, LEAF_FILE, 0x7A) float[(unsigned)nFloats];
        for (int k = 0; k < nFloats; k++)
            (*(float***)(pThis + 0x38))[t][k] = fLo;
    }
    SaveGameSpew(aRandom);
}
