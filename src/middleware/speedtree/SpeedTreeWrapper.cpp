// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Xenon\SpeedTreeWrapper.cpp (path tail is a guess)
#include "fundamental/Memory.h"

extern void sub_82720830(void* pRT, float f);
extern void* sub_82720330(void* pMem);
extern void sub_82722250(void* pRT, void* pArg, int a, int b, int c, int d);
extern void sub_82718940(void* pThis);
extern void sub_82718DE0(void* pThis);
extern void sub_82719218(void* pThis);
extern const float Glob_82000A90;
extern const float Glob_82000A94;

#include <stdlib.h>
extern const float Glob_820ED580;

// retail 82718808 (PROVISIONAL name): entry constructor; xyz = Glob_82000A94, +0xC = Glob_820ED580, random 0..9999 at +0x10.
void* SpeedTreeWrapper_EntryCtor_82718808(char* pThis)
{
    int nRand = rand();
    float f = Glob_82000A94;
    *(float*)(pThis + 0) = f;
    pThis[0x12] = 0;
    *(float*)(pThis + 4) = f;
    *(float*)(pThis + 8) = f;
    *(float*)(pThis + 0xC) = Glob_820ED580;
    *(short*)(pThis + 0x10) = (short)(nRand % 10000);
    return pThis;
}

// retail 8271A358: PROVISIONAL name; lazily create the 0xE0-byte helper at +0x1030 and rebuild
void SpeedTreeWrapper_Rebuild_8271A358(char* pThis)
{
    sub_82720830(*(void**)(pThis + 0x10), Glob_82000A90);
    if (*(void**)(pThis + 0x1030) == 0)
    {
        void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Xenon\\SpeedTreeWrapper.cpp", 0x1CD) char[0xE0];
        void* pObj = 0;
        if (pMem != 0)
            pObj = sub_82720330(pMem);
        *(void**)(pThis + 0x1030) = pObj;
    }
    sub_82722250(*(void**)(pThis + 0x10), *(void**)(pThis + 0x1030), 0xF, -1, -1, -1);
    sub_82718940(pThis);
    sub_82718DE0(pThis);
    sub_82719218(pThis);
}

extern void* sub_82723E50(void* pMem);
extern void* Vtbl_82000AF0[];
extern int Glob_82D00688;

// retail 8271A480: PROVISIONAL name; constructor (instance size >= 0x1088)
void* SpeedTreeWrapper_Ctor_8271A480(char* pThis)
{
    *(void***)pThis = Vtbl_82000AF0;
    void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Xenon\\SpeedTreeWrapper.cpp", 0x111) char[0x74];
    void* pRT = 0;
    if (pMem != 0)
        pRT = sub_82723E50(pMem);
    *(void**)(pThis + 0x10) = pRT;
    char* p20 = pThis + 0x20;
    *(void**)p20 = p20 + 0x10;
    float f = Glob_82000A94;
    *(float*)(pThis + 0x1064) = f;
    *(int*)(pThis + 0x1030) = 0;
    *(float*)(pThis + 0x1060) = f;
    *(int*)(pThis + 0x1034) = 0;
    *(float*)(pThis + 0x105C) = f;
    *(int*)(pThis + 0x103C) = 0;
    *(int*)(pThis + 0x1040) = 0;
    *(int*)(pThis + 0x1044) = 0;
    *(int*)(pThis + 0x104C) = 0;
    *(int*)(pThis + 0x1050) = 0;
    *(short*)(pThis + 0x1054) = 0;
    *(int*)(pThis + 0x1058) = 0;
    *(int*)(pThis + 0x1080) = 0;
    Glob_82D00688++;
    *(int*)(pThis + 0x1084) = 0;
    return pThis;
}

extern void* sub_82718808(void* pMem);

// retail 8271A550: PROVISIONAL name; allocate an 0x14-byte entry, copy the 3 floats at +0x105C and append to the pointer list at +0x20
void* SpeedTreeWrapper_AddEntry_8271A550(char* pThis)
{
    void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Xenon\\SpeedTreeWrapper.cpp", 0x352) char[0x14];
    if (pMem == 0)
        return 0;
    float* pEntry = (float*)sub_82718808(pMem);
    if (pEntry != 0)
    {
        pEntry[0] = *(float*)(pThis + 0x105C);
        void** pEnd = *(void***)(pThis + 0x20);
        pEntry[1] = *(float*)(pThis + 0x1060);
        pEntry[2] = *(float*)(pThis + 0x1064);
        if (pEnd != 0)
            *pEnd = pEntry;
        *(void***)(pThis + 0x20) = *(void***)(pThis + 0x20) + 1;
    }
    return pEntry;
}
