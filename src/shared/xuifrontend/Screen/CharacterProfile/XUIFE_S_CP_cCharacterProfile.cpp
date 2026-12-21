// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/CharacterProfile/XUIFE_S_CP_cCharacterProfile.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern char Glob_820E61E8[]; // vtables (retail addresses)
extern char Glob_820E681C[];
extern int g_n82DE44A8;      // retail 82DE44A8, instance counter
extern void sub_82695300(void* pThis);
extern char Glob_820E68F4[];
extern char Glob_820E691C[];
extern char Glob_820E68EC[];
extern void sub_82627528(void* pThis, int a, void* pB, int c);
extern void* XUIFE_SingletonInstance_82690DD8();
extern void* sub_82630780(void* pMem, void* pB, int c);

// retail 8262EDA0: PROVISIONAL name; screen constructor (virtual base at +0x4) holding a ref to the 0x20-byte tab set
void* XUIFE_S_CP_cCharacterProfile_Ctor_8262EDA0(char* pThis, int a, void* pB)
{
    char* pRef = pThis + 0x8C;
    char* pChild = 0;
    *(void**)(pThis + 4) = Glob_820E68F4;
    *(void**)(pThis + 0x94) = Glob_820E61E8;
    *(int*)(pThis + 0x98) = 0;
    ++g_n82DE44A8;
    sub_82627528(pThis, a, pB, 0);
    *(void**)pThis = Glob_820E691C;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E68EC;
    *(void**)pRef = Glob_820E681C;
    *(int*)(pRef + 4) = 0;
    *(int*)(pThis + 0x88) = *(int*)((char*)XUIFE_SingletonInstance_82690DD8() + 8);
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/CharacterProfile/XUIFE_S_CP_cCharacterProfile.cpp", 0x29) char[0x20];
    if (pMem != 0)
        pChild = (char*)sub_82630780(pMem, pB, *(int*)(pThis + 0x88));
    sub_82695300(pRef);
    *(char**)(pRef + 4) = pChild;
    if (pChild != 0)
        ++*(int*)(pChild + 4);
    return pThis;
}
