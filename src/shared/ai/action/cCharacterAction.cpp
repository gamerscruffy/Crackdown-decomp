// z:\rtw\depts\prog\libraries\shared\ai\action\ccharacteraction.cpp (source_paths.txt:319)
#include <new>
#include "ai/action/cCharacterAction.h"
#include "network/cNetRoleObject.h"

extern char Glob_8207C6A0[]; // vtable +0 (retail address)
extern char Glob_8207C6B0[]; // vtable +0x10 (cNetRoleObject slot)
extern char Glob_82D1D800[]; // attribute descriptors passed to 82A11BA8
extern char Glob_82D1D914[];
extern char Glob_82D1DA28[];
extern char Glob_82DED2DC[];
extern char Glob_82DED3F0[];
extern char Glob_82DED504[];
extern char Glob_82DED618[];
extern float Glob_820722DC;
extern float Glob_82BAAE94; // 82BAAE84 + 0x10
extern void sub_82A11E98(void* pThis);
extern void sub_8213E4F8(void* pThis);
extern char* sub_82A11BA8(void* pThis, void* pDesc);
extern void* sub_82185520(unsigned int nSize); // pool allocate

namespace AI
{

// retail 8215CFC0 (factory): allocate 0x180 bytes, construct when the allocation succeeded
cCharacterAction* CreateAiNode_8215CFC0()
{
    void* p = sub_82185520(0x180);
    if (p)
        return new (p) cCharacterAction();
    return 0;
}

// retail 8215D008
cCharacterAction::cCharacterAction()
{
    char* pThis = (char*)this;
    sub_82A11E98(pThis);
    char* pNet = pThis + 0x10;
    new (pNet) Network::cNetRoleObject();
    *(void**)pThis = Glob_8207C6A0;
    *(void**)pNet = Glob_8207C6B0;
    sub_8213E4F8(pThis + 0x70);
    float f0 = Glob_820722DC;
    char** pCursor = (char**)(pThis + 0x130);
    *(float*)(pThis + 0x160) = f0;
    *(float*)(pThis + 0x164) = f0;
    *(float*)(pThis + 0x168) = f0;
    *pCursor = pThis + 0x140;
    *(float*)(pThis + 0x16C) = f0;
    char* a = sub_82A11BA8(pThis, Glob_82D1D800);
    *(char**)(pThis + 0x120) = a;
    a[4] = 1;
    *(float*)(a + 8) = Glob_82BAAE94;
    a = sub_82A11BA8(pThis, Glob_82D1D914);
    *(char**)(pThis + 0x124) = a;
    *(float*)(a + 0xC) = Glob_82BAAE94;
    a[4] = 1;
    a = sub_82A11BA8(pThis, Glob_82D1DA28);
    *(char**)(pThis + 0x128) = a;
    *(float*)(a + 8) = Glob_82BAAE94;
    a[4] = 1;

    char* descs[4] = { Glob_82DED2DC, Glob_82DED3F0, Glob_82DED504, Glob_82DED618 };
    for (int i = 0; i < 4; ++i)
    {
        char* r = sub_82A11BA8(pThis, descs[i]);
        char** cur = (char**)*pCursor;
        if (cur)
            *(char**)cur = r;
        *pCursor = (char*)(*pCursor) + 4;
    }
}

} // namespace AI
