// z:\rtw\depts\prog\libraries\shared\live\Achievements/cAchievementSet.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern void sub_8213BFF8(void* pStr, int bFree, int nZero); // std::string::_Tidy
extern void cAchievement_CopyFrom_82445360(char* pThis, const char* pOther);
extern void sub_82694B20(void* pDst, const void* pSrc);
extern void sub_8244B230(void* pList, void* pRef);
extern void sub_8245A110(int pList, void* pListener);
void sub_82440028(char* pThis);
extern char Vtbl_820ACBF8[];
extern char Vtbl_820ACC0C[];
extern char Vtbl_820AC9D8[];
extern char Vtbl_820ACE24[];
extern void RefPtr_Release_8245B9B8(void* pRef);

// retail 8243FE70: PROVISIONAL name; copies pOther into a new ref-counted achievement, adds it and registers the set's listener
void cAchievementSet_AddCopy_8243FE70(char* pThis, char* pOther)
{
    char* pNew = new((eMemType)0x40, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\Achievements/cAchievementSet.cpp", 0x1C) char[0xA0];
    if (pNew)
    {
        *(int*)(pNew + 4) = 0;
        *(void**)pNew = Vtbl_820ACBF8;
        sub_8213BFF8(pNew + 0xC, 0, 0);
        sub_8213BFF8(pNew + 0x28, 0, 0);
        sub_8213BFF8(pNew + 0x48, 0, 0);
        *(int*)(pNew + 0x70) = 0;
        cAchievement_CopyFrom_82445360(pNew, pOther);
        char* pSub = pNew + 0x78;
        char* pSrc = pOther + 0x78;
        *(void**)pNew = Vtbl_820ACC0C;
        *(void**)pSub = Vtbl_820AC9D8;
        sub_82694B20(pSub + 4, pSrc + 4);
        sub_82694B20(pSub + 0x14, pSrc + 0x14);
    }
    struct { void* vtbl; char* ptr; } ref;
    ref.ptr = pNew;
    ref.vtbl = Vtbl_820ACE24;
    if (pNew)
        ++*(int*)(pNew + 4);
    sub_8244B230(pThis + 8, &ref);
    ref.vtbl = Vtbl_820ACE24;
    RefPtr_Release_8245B9B8(&ref);
    char* pListener = pThis + 0x18;
    *(char**)&ref = pListener;
    *(char**)(pListener + 4) = pThis;
    *(void**)(pListener + 8) = (void*)sub_82440028;
    sub_8245A110(*(int*)(*(int*)(pThis + 0x10) - 4) + 0x7C, &ref);
}

// retail 82406F48: vtable 820ACC0C slot 3 - calls the function pointer at +8 with the value at +4 (PROVISIONAL name)
void cAchievementSet_Slot3_82406F48(char* pThis)
{
    typedef void (*tFn)(void*);
    ((tFn)*(void**)(pThis + 8))(*(void**)(pThis + 4));
}

// retail 82440028 (PROVISIONAL name): listener delegate target - forwards to slot 1 of the sub-object at +0x24
void sub_82440028(char* pThis)
{
    char* pSub = pThis + 0x24;
    (*(void (**)(char*))(*(char**)pSub + 4))(pSub);
}
