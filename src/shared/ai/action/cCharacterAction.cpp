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
extern char Glob_82053BEC[]; // vtable of the attribute-table base built by sub_82A11E98
extern char Glob_8207B734[]; // vtable of the safe-pointer link node
extern char* sub_82A11C18(); // retail 82A11C18: returns the static table singleton (82D1F700)
extern void sub_8213E580(void* p);
extern void* sub_82185520(unsigned int nSize); // pool allocate
// retail 82A11E98: attribute-table base constructor; count taken from the singleton (+0x400), zeroed slot array
void* sub_82A11E98(void* pThis)
{
    char* p = reinterpret_cast<char*>(pThis);
    *reinterpret_cast<char**>(p) = Glob_82053BEC;
    int nCount = *reinterpret_cast<int*>(sub_82A11C18() + 0x400);
    *reinterpret_cast<int*>(p + 4) = nCount;
    if (nCount != 0)
    {
        unsigned int nSize = (unsigned int)nCount > 0x3FFFFFFFu ? 0xFFFFFFFFu : (unsigned int)nCount * 4;
        *reinterpret_cast<void**>(p + 8) = sub_82185520(nSize);
        for (int i = 0; i < *reinterpret_cast<int*>(p + 4); ++i)
            reinterpret_cast<int**>(p + 8)[0][i] = 0;
    }
    else
        *reinterpret_cast<int*>(p + 8) = 0;
    return pThis;
}
// retail 8213E4F8: zeroes a block of floats (+0..+0x58), two safe-pointer link nodes (+0x90/+0xA0), then calls 8213E580
void* sub_8213E4F8(void* pThis)
{
    char* p = reinterpret_cast<char*>(pThis);
    float f0 = Glob_820722DC;
    *reinterpret_cast<float*>(p + 0x00) = f0;
    *reinterpret_cast<float*>(p + 0x04) = f0;
    *reinterpret_cast<float*>(p + 0x08) = f0;
    *reinterpret_cast<int*>(p + 0x9C) = 0;
    *reinterpret_cast<float*>(p + 0x10) = f0;
    *reinterpret_cast<float*>(p + 0x14) = f0;
    *reinterpret_cast<float*>(p + 0x18) = f0;
    *reinterpret_cast<float*>(p + 0x20) = f0;
    *reinterpret_cast<char**>(p + 0x90) = Glob_8207B734;
    *reinterpret_cast<float*>(p + 0x24) = f0;
    *reinterpret_cast<int*>(p + 0xAC) = 0;
    *reinterpret_cast<float*>(p + 0x28) = f0;
    *reinterpret_cast<char**>(p + 0xA0) = Glob_8207B734;
    *reinterpret_cast<float*>(p + 0x50) = f0;
    *reinterpret_cast<float*>(p + 0x54) = f0;
    *reinterpret_cast<float*>(p + 0x58) = f0;
    sub_8213E580(p);
    return pThis;
}
// retail 82A11BA8 (PROVISIONAL): instantiates the attribute described by pDesc (index +4, factory +8) into the table (count +4,
// slots +8) of pThis and returns it; null when the index is out of range or there is no factory
char* sub_82A11BA8(void* pThis, void* pDesc)
{
    char* pSelf = reinterpret_cast<char*>(pThis);
    char* pEntry = reinterpret_cast<char*>(pDesc);
    int nIndex = *reinterpret_cast<int*>(pEntry + 4);
    if (nIndex >= 0 && nIndex < *reinterpret_cast<int*>(pSelf + 4))
    {
        char* (*pFactory)(void*) = *reinterpret_cast<char* (**)(void*)>(pEntry + 8);
        if (pFactory != 0)
        {
            char* pResult = pFactory(pThis);
            reinterpret_cast<char**>(*reinterpret_cast<char**>(pSelf + 8))[nIndex] = pResult;
            return pResult;
        }
    }
    return 0;
}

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

extern double sub_8213E918(void* p, unsigned char n);
extern unsigned char g_b835AA628; // retail 835AA628

// retail 8215D7A0: vtable 8207C6B0 slot 3 (PROVISIONAL name): state checksum into the running double sum at +0x38, step count at +0x4A.
void cCharacterAction_Slot3_8215D7A0(char* pThis)
{
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);
    *pCount = *pCount + 1;
    *pSum = *(float*)(*(char**)(pThis + 0x118) + 8) + *pSum;
    *pCount = *pCount + 1;
    *pSum = *(float*)(*(char**)(pThis + 0x110) + 8) + *pSum;
    *pCount = *pCount + 1;
    *pSum = *(float*)(*(char**)(pThis + 0x114) + 0xC) + *pSum;
    double dSub = sub_8213E918(pThis + 0x60, g_b835AA628);
    *pSum = dSub + *pSum;
    *pCount = *pCount + 1;

    for (void** ppItem = (void**)(pThis + 0x130); ppItem != *(void***)(pThis + 0x120); ++ppItem)
    {
        typedef double (*tSum)(void*);
        double dItem = (*(tSum**)*ppItem)[0xC / 4](*ppItem);
        *pSum = dItem + *pSum;
        *pCount = *pCount + 1;
    }
}
