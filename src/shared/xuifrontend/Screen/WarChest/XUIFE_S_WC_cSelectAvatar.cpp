// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/WarChest/XUIFE_S_WC_cSelectAvatar.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern char Glob_820E61E8[]; // vtables (retail addresses)
extern char Glob_820E681C[];
extern int g_n82DE44A8;      // retail 82DE44A8, instance counter
extern void sub_82695300(void* pThis);
extern void* sub_826119A0(void* pMem, int a);

struct XUIFE_cRefStub
{
    void* m_pVtbl;
    char* m_pObj;
};

// retail 82655A10: PROVISIONAL name; one-shot open: takes a ref on the current selection, or creates a 0xF8-byte one
void XUIFE_S_WC_cSelectAvatar_Open_82655A10(char* pThis)
{
    if (pThis[0x1C] != 0)
        return;
    if (pThis[0xC] != 0)
    {
        XUIFE_cRefStub ref;
        char* p = *(char**)(*(char**)(pThis + 0x10) + 4);
        ref.m_pObj = p;
        if (p != 0)
            ++*(int*)(p + 4);
        *(int*)(pThis + 0x20) = 0;
        ref.m_pVtbl = Glob_820E681C;
        sub_82695300(&ref);
    }
    else
    {
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/WarChest/XUIFE_S_WC_cSelectAvatar.cpp", 0xD6) char[0xF8];
        char* p = 0;
        if (pMem != 0)
            p = (char*)sub_826119A0(pMem, 0);
        XUIFE_cRefStub refNew;
        XUIFE_cRefStub ref;
        refNew.m_pObj = p;
        ref.m_pObj = p;
        if (p != 0)
        {
            ++*(int*)(p + 4);
            ++*(int*)(p + 4);
        }
        *(int*)(pThis + 0x20) = 0;
        ref.m_pVtbl = Glob_820E681C;
        sub_82695300(&ref);
        refNew.m_pVtbl = Glob_820E681C;
        sub_82695300(&refNew);
    }
    pThis[0x1C] = 1;
}

// ---- functional pass: selection handlers (cPlayer sub-object at +0x4C) ----
extern void* sub_8254EF58();                 // SaveGame::cDeviceManager::RetInstance
extern int sub_8268DAB0(void* pMgr);
extern int Linear_8269B820(int hObj, int nShow);
extern void XUIFE_S_WC_cPlayer_Select_82654E28(char* pThis, unsigned nIndex);

// retail 82655F70: PROVISIONAL name; previous avatar; wraps to sub_8268DAB0's value from index 0
int XUIFE_S_WC_cSelectAvatar_SelectPrev_82655F70(char* pThis)
{
    char* pPlayer = *(char**)(pThis + 0x4C);
    int nCur = *(int*)(pPlayer + 0x10);
    int nIdx;
    if (nCur != 0)
        nIdx = nCur - 1;
    else
        nIdx = sub_8268DAB0(sub_8254EF58());
    XUIFE_S_WC_cPlayer_Select_82654E28(pPlayer, nIdx);
    return 0;
}

// retail 82655FD8: PROVISIONAL name; next avatar; wraps to 0
int XUIFE_S_WC_cSelectAvatar_SelectNext_82655FD8(char* pThis)
{
    unsigned nCur = *(unsigned*)(*(char**)(pThis + 0x4C) + 0x10);
    unsigned nMax = (unsigned)sub_8268DAB0(sub_8254EF58());
    unsigned nIdx = nCur + 1;
    if (!(nCur < nMax))
        nIdx = 0;
    XUIFE_S_WC_cPlayer_Select_82654E28(*(char**)(pThis + 0x4C), nIdx);
    return 0;
}

// retail 82656438: PROVISIONAL name; hides the +0x10 element, then caches the selection iterator of the object at
// +0xC (flag at +0x3C, 12 bytes at +0x40) when that object has its valid flag set
int XUIFE_S_WC_cSelectAvatar_CacheSelection_82656438(char* pThis)
{
    Linear_8269B820(*(int*)(*(char**)(pThis + 0x10) + 4), 0);
    char* pObj = *(char**)(pThis + 0xC);
    if (*(unsigned char*)(pObj + 0xD) == 0)
    {
        *(char*)(pThis + 0x3C) = 0;
        return 0;
    }
    int* pSrc = (int*)(pObj + 0x10);
    int* pDst = (int*)(pThis + 0x40);
    pDst[0] = pSrc[0];
    pDst[1] = pSrc[1];
    *(char*)(pThis + 0x3C) = 1;
    pDst[2] = pSrc[2];
    return 0;
}

extern void sub_8261AF98(void* pThis, int nArg);
extern char Glob_820E67FC[];
extern char Glob_820E67F0[];
extern char Glob_820E67F4[];

// retail 82655840: PROVISIONAL name; constructor (virtual base at +4) holding a ref-counted object and a 12-byte value
void* XUIFE_S_WC_cSelectAvatar_Ctor_82655840(char* pThis, char* pRef, int* pValue)
{
    char* pSub = pThis + 0x14;
    *(void**)(pThis + 4) = Glob_820E67FC;
    *(void**)(pThis + 0x24) = Glob_820E61E8;
    *(int*)(pThis + 0x28) = 0;
    ++g_n82DE44A8;
    sub_8261AF98(pThis, 0);
    *(void**)pThis = Glob_820E67F0;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E67F4;
    *(int*)(pThis + 0x10) = 0;
    *(void**)pSub = Glob_820E681C;
    *(int*)(pSub + 4) = 0;
    sub_82695300(pSub);
    char* pObj = *(char**)(pRef + 4);
    if (pObj == 0)
    {
        *(int*)(pSub + 4) = 0;
    }
    else
    {
        *(char**)(pSub + 4) = pObj;
        ++*(int*)(pObj + 4);
    }
    int* pDst = (int*)(pThis + 8);
    pDst[0] = pValue[0];
    pDst[1] = pValue[1];
    *(char*)(pThis + 0x1C) = 0;
    *(char*)(pThis + 0x1D) = 0;
    pDst[2] = pValue[2];
    return pThis;
}

// ---- functional pass: build step and sub-object constructor ----
extern char Glob_820E6040[], Glob_820E3808[];
extern char Glob_820E67E8[], Glob_820E69FC[], Glob_820E6A00[], Glob_820E58FC[], Glob_820E6990[], Glob_820E69D8[], Glob_820E69C4[], Glob_820E68C0[];
extern void* sub_82381650(unsigned size, unsigned align, const char* file, unsigned line); // operator_new
extern void sub_82690830(void* pLocal, void* pEntry);     // retail 82690830
extern void sub_82697740(void* pLocal);                   // retail 82697740
extern void* XUIFE_S_WC_cSelectAvatar_SubCtor2_82655B38(char* pThis, char* pParent, void* pB, char* pC); // retail 82655B38
extern void* XUIFE_S_WC_cSelectAvatar_SubCtor_82656668(char* pThis, char* pParent, void* pB, char* pC);
extern void sub_826908A0(void* pThis, void* pB);          // retail 826908A0
extern void* sub_8261E7B8(void* pMem, int a);             // retail 8261E7B8 (0x50-byte object ctor)
extern void sub_8268D670(void* pThis, void* pObj);        // retail 8268D670
extern void sub_8267F958(void* pThis, void* pOut);        // retail 8267F958
extern void sub_82682EF0(void* pList, void* pWhere, void* pValue); // retail 82682EF0 (std::list::_Insert)
extern void sub_8245A110(void* pThis, void* pValue);      // retail 8245A110
extern void sub_82656958();                               // retail 82656958 (callback stored at +0x1C)

// retail 82655660: PROVISIONAL name; builds the two sub-objects (0x54 and 0x34 bytes) held in refs at +0x3C / +0x54, flagging the entries at +0x6C..+0x70
// that match the selection id at (+0x7C)+0x10; if the +0x7C object is flagged invalid (or not valid) the refs are just reset.
int XUIFE_S_WC_cSelectAvatar_Build_82655660(char* pThis)
{
    if (*(char*)(*(char**)(pThis + 0x7C) + 0xC) != 0 || *(char*)(*(char**)(pThis + 0x7C) + 0xD) == 0)
    {
        sub_82695300(pThis + 0x3C);
        *(int*)(pThis + 0x40) = 0;
        sub_82695300(pThis + 0x54);
        *(int*)(pThis + 0x58) = 0;
        return 0;
    }
    int local[6];
    local[1] = 0;
    local[0] = (int)Glob_820E6040;
    char* pIt = *(char**)(pThis + 0x6C);
    if (*(char**)(pThis + 0x70) != pIt)
    {
        do
        {
            char* pSel = *(char**)(pThis + 0x7C) + 0x10;
            char* pEntry = *(char**)(pIt + 4);
            local[3] = *(int*)(pSel + 4);
            local[4] = *(int*)(pSel + 8);
            if (*(int*)(pEntry + 8) == *(int*)pSel)
            {
                pEntry[0x1D] = 1;
                sub_82690830(local, pIt);
            }
            else
                pEntry[0x1D] = 0;
            pIt += 8;
        } while (*(char**)(pThis + 0x70) != pIt);
    }
    char* pObj = 0;
    char* pMem = (char*)sub_82381650(0x54, 0x34, Glob_820E3808, 0xB3);
    if (pMem != 0)
        pObj = (char*)XUIFE_S_WC_cSelectAvatar_SubCtor2_82655B38(pMem, (char*)*(int*)(pThis + 0x14), pThis + 0x78, pThis + 0xC);
    sub_82695300(pThis + 0x3C);
    *(char**)(pThis + 0x40) = pObj;
    if (pObj != 0)
        ++*(int*)(pObj + 4);
    pObj = 0;
    pMem = (char*)sub_82381650(0x34, 0x34, Glob_820E3808, 0xB4);
    if (pMem != 0)
        pObj = (char*)XUIFE_S_WC_cSelectAvatar_SubCtor_82656668(pMem, (char*)*(int*)(pThis + 0x14), pThis + 0x78, pThis + 0xC);
    sub_82695300(pThis + 0x54);
    *(char**)(pThis + 0x58) = pObj;
    if (pObj != 0)
        ++*(int*)(pObj + 4);
    local[0] = (int)Glob_820E6040;
    sub_82697740(local);
    return 0;
}

// retail 82656668: PROVISIONAL name; constructor of the 0x34-byte sub-object (secondary bases at +8 / +0x10 / +0x28, virtual base at +0x14); creates the 0x50-byte
// helper, sets the selection bit in its flag word and registers itself in the lists of the owner (+0xC) and of the parent (a + 0x6C).
void* XUIFE_S_WC_cSelectAvatar_SubCtor_82656668(char* pThis, char* pParent, void* pB, char* pC)
{
    int local = 0;
    char* pBase = pThis + 8;
    char* pSub = pThis + 0x10;
    *(void**)pThis = Glob_820E67E8;
    *(int*)(pThis + 4) = 0;
    *(int*)(pBase + 4) = 0;
    *(void**)pBase = Glob_820E6040;
    *(void**)(pSub + 4) = Glob_820E69C4;
    *(int*)(pSub + 0x14) = 0;
    *(void**)(pSub + 0x10) = Glob_820E61E8;
    *(void**)pSub = Glob_820E69FC;
    g_n82DE44A8 += 2;
    *(void**)(pSub + *(int*)(*(int*)(pSub + 4) + 4) + 4) = Glob_820E6A00;
    *(void**)pSub = Glob_820E58FC;
    *(void**)(pSub + *(int*)(*(int*)(pSub + 4) + 4) + 4) = Glob_820E6A00;
    *(void**)pSub = Glob_820E6990;
    *(void**)(pSub + *(int*)(*(int*)(pSub + 4) + 4) + 4) = Glob_820E69D8;
    *(void**)(pThis + 0x28) = Glob_820E68C0;
    *(int*)(pThis + 0x2C) = 0;
    *(char**)(pThis + 0x30) = pParent;
    sub_826908A0(pThis + 0x28, pB);
    *(char**)(pSub + 8) = pThis;
    *(void**)(pSub + 0xC) = (void*)&sub_82656958;
    char* pMem = (char*)sub_82381650(0x50, 0x34, Glob_820E3808, 0x18C);
    void* pHelper = pMem ? sub_8261E7B8(pMem, 1) : 0;
    sub_8268D670(pBase, pHelper);
    local = 0;
    int nBit = *(int*)(*(char**)(*(char**)(pC + 4) + 8) + 8);
    char* pOwner = *(char**)(pThis + 0xC);
    *(unsigned*)(pOwner + 0x30) |= (1u << (nBit & 0x3F));
    sub_8267F958(*(char**)(pThis + 0xC) + 0x38, &local);
    pOwner = *(char**)(pThis + 0xC);
    local = (int)pSub;
    sub_82682EF0(pOwner + 0x10, *(void**)(pOwner + 0x14), &local);
    local = *(int*)(pThis + 0xC);
    sub_8245A110(pParent + 0x6C, &local);
    return pThis;
}

// ---- functional pass: 0x54-byte sub-object constructor ----
extern char Glob_820E6814[];
extern void sub_8267DD78(void* pThis, int a);                          // retail 8267DD78
extern char* sub_82690C80(void* pTemp, void* pThis, void* pFn, int a); // retail 82690C80 (builds a delegate in pTemp, returns it)
extern void sub_82655F70();                                            // retail 82655F70 (handler, XUIFE_S_WC_cSelectAvatar_SelectPrev_82655F70)
extern void sub_82655FD8();                                            // retail 82655FD8 (handler, SelectNext)

// retail 82655B38: PROVISIONAL name; constructor of the 0x54-byte sub-object (members at +8 and +0x28 hold 0x50-byte helpers, +0x10 / +0x30 are
// sub-objects with virtual bases, +0x48 is the observer), wiring the two selection handlers. The two delegate temporaries are destroyed inline.
void* XUIFE_S_WC_cSelectAvatar_SubCtor2_82655B38(char* pThis, char* pParent, void* pB, char* pC)
{
    char tmp1[0x30];
    char tmp2[0x30];
    int local;
    char* pBase1 = pThis + 8;
    char* pSub1 = pThis + 0x10;
    char* pBase2 = pThis + 0x28;
    char* pSub2 = pThis + 0x30;
    ++g_n82DE44A8;
    *(void**)pThis = Glob_820E6814;
    *(int*)(pThis + 4) = 0;
    *(void**)pBase1 = Glob_820E6040;
    *(int*)(pBase1 + 4) = 0;
    sub_8267DD78(pSub1, 1);
    *(void**)pBase2 = Glob_820E6040;
    *(int*)(pBase2 + 4) = 0;
    sub_8267DD78(pSub2, 1);
    *(int*)(pThis + 0x4C) = 0;
    *(void**)(pThis + 0x48) = Glob_820E68C0;
    *(char**)(pThis + 0x50) = pParent;
    sub_826908A0(pThis + 0x48, pB);

    char* pRet = sub_82690C80(tmp1, pThis, (void*)&sub_82655F70, 1);
    --g_n82DE44A8;
    *(int*)(pSub1 + 8) = *(int*)(pRet + 8);
    *(void**)tmp1 = Glob_820E69FC;
    *(int*)(pSub1 + 0xC) = *(int*)(pRet + 0xC);
    *(void**)(tmp1 + 4 + *(int*)(*(int*)(tmp1 + 4) + 4)) = Glob_820E6A00;
    *(void**)(tmp1 + 0x10) = Glob_820E61E8;
    char* pMem = (char*)sub_82381650(0x50, 0x34, Glob_820E3808, 0x106);
    void* pHelper = pMem ? sub_8261E7B8(pMem, 1) : 0;
    sub_8268D670(pBase1, pHelper);
    local = (int)pSub1;
    sub_82682EF0(*(char**)(pThis + 0xC) + 0x10, *(void**)(*(char**)(pThis + 0xC) + 0x14), &local);
    local = 4;
    char* pOwner = *(char**)(pThis + 0xC);
    *(unsigned*)(pOwner + 0x30) |= (1u << (*(int*)(*(char**)(*(char**)(pC + 4) + 8) + 8) & 0x3F));
    sub_8267F958(*(char**)(pThis + 0xC) + 0x38, &local);
    local = *(int*)(pThis + 0xC);
    sub_8245A110(pParent + 0x6C, &local);

    pRet = sub_82690C80(tmp2, pThis, (void*)&sub_82655FD8, 1);
    --g_n82DE44A8;
    *(int*)(pSub2 + 8) = *(int*)(pRet + 8);
    *(void**)tmp2 = Glob_820E69FC;
    *(int*)(pSub2 + 0xC) = *(int*)(pRet + 0xC);
    *(void**)(tmp2 + 4 + *(int*)(*(int*)(tmp2 + 4) + 4)) = Glob_820E6A00;
    *(void**)(tmp2 + 0x10) = Glob_820E61E8;
    pMem = (char*)sub_82381650(0x50, 0x34, Glob_820E3808, 0x10D);
    pHelper = pMem ? sub_8261E7B8(pMem, 1) : 0;
    sub_8268D670(pBase2, pHelper);
    local = (int)pSub2;
    sub_82682EF0(*(char**)(pThis + 0x2C) + 0x10, *(void**)(*(char**)(pThis + 0x2C) + 0x14), &local);
    local = 5;
    pOwner = *(char**)(pThis + 0x2C);
    *(unsigned*)(pOwner + 0x30) |= (1u << (*(int*)(*(char**)(*(char**)(pC + 4) + 8) + 8) & 0x3F));
    sub_8267F958(*(char**)(pThis + 0x2C) + 0x38, &local);
    local = *(int*)(pThis + 0x2C);
    sub_8245A110(pParent + 0x6C, &local);
    return pThis;
}

// ---- functional pass: 0xA0-byte sub-object constructor (called by the screen constructor 82654FA0) ----
#include <xtl.h>
#include <xui.h>
#include <string>
extern char Glob_820E6284[], Glob_820E67DC[], Glob_820E67E0[], Glob_820E6C4C[], Glob_820E69CC[], Glob_820E650C[];
extern char* XUIFE_SingletonInstance_82692260();
extern void* sub_82695410(void* pSingleton, HXUIOBJ hChild);
extern void* sub_82382308(void* pOut, const wchar_t* pFormat, ...); // cString::Format (variadic, returns the buffer)
extern int XUIFE_S_WC_cSelectAvatar_CacheSelection_82656438(char* pThis);

// retail 82656048: PROVISIONAL name; constructor (virtual base at +4) of the avatar-selection row object: wires the secondary bases at
// +8 / +0x18, looks up the children "P%d_On" / "P%d_Name" / "P%d_SaveTime" (%d = player index + 1, from pC's selection owner) into
// +0x10 / +0x4C / +0x50, registers itself in the owner's (+0xC) list and runs CacheSelection once
void* XUIFE_S_WC_cSelectAvatar_RowCtor_82656048(char* pThis, char* pParent, void* pB, char* pC)
{
    HXUIOBJ hChild;
    char* pSub6 = pThis + 0x18;
    ++g_n82DE44A8;
    *(void**)(pThis + 4) = Glob_820E6284;
    *(void**)(pThis + 0x54) = Glob_820E61E8;
    *(int*)(pThis + 0x58) = 0;
    sub_8261AF98(pThis, 0);
    *(void**)pThis = Glob_820E67DC;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E67E0;
    *(void**)(pThis + 8) = Glob_820E68C0;
    *(int*)(pThis + 0xC) = 0;
    *(void**)(pThis + 0x1C) = Glob_820E6C4C;
    *(void**)(pThis + 0x30) = Glob_820E61E8;
    *(int*)(pThis + 0x34) = 0;
    *(void**)pSub6 = Glob_820E69FC;
    ++g_n82DE44A8;
    *(void**)(pSub6 + *(int*)(*(int*)(pThis + 0x1C) + 4) + 4) = Glob_820E6A00;
    *(void**)pSub6 = Glob_820E58FC;
    *(void**)(pSub6 + *(int*)(*(int*)(pThis + 0x1C) + 4) + 4) = Glob_820E6A00;
    *(void**)pSub6 = Glob_820E69CC;
    *(void**)(pSub6 + *(int*)(*(int*)(pThis + 0x1C) + 4) + 4) = Glob_820E650C;
    *(int*)(pThis + 0x48) = 0;
    sub_826908A0(pThis + 8, pB);
    pThis[0x3C] = 0;
    unsigned nValue = *(unsigned*)(*(char**)(*(char**)(pC + 4) + 8) + 8) + 1;
    __declspec(align(8)) char aStr[sizeof(std::wstring)];
    std::wstring* pStr = (std::wstring*)sub_82382308(aStr, L"P%d_On", nValue);
    XuiElementGetChildById(*(HXUIOBJ*)(pParent + 4), pStr->c_str(), &hChild);
    *(void**)(pThis + 0x10) = sub_82695410(XUIFE_SingletonInstance_82692260(), hChild);
    pStr->~basic_string();
    pStr = (std::wstring*)sub_82382308(aStr, L"P%d_Name", nValue);
    XuiElementGetChildById(*(HXUIOBJ*)(*(char**)(pThis + 0x10) + 4), pStr->c_str(), &hChild);
    *(void**)(pThis + 0x4C) = sub_82695410(XUIFE_SingletonInstance_82692260(), hChild);
    pStr->~basic_string();
    pStr = (std::wstring*)sub_82382308(aStr, L"P%d_SaveTime", nValue);
    XuiElementGetChildById(*(HXUIOBJ*)(*(char**)(pThis + 0x10) + 4), pStr->c_str(), &hChild);
    *(void**)(pThis + 0x50) = sub_82695410(XUIFE_SingletonInstance_82692260(), hChild);
    pStr->~basic_string();
    *(char**)(pSub6 + 8) = pThis;
    *(int*)(pSub6 + 0x14) = 0;
    *(int*)(pSub6 + 0x10) = 0;
    *(void**)(pSub6 + 0xC) = (void*)&XUIFE_S_WC_cSelectAvatar_CacheSelection_82656438;
    int local = (int)pSub6;
    char* pOwner = *(char**)(pThis + 0xC);
    sub_82682EF0(pOwner + 0x24, *(void**)(pOwner + 0x28), &local);
    XUIFE_S_WC_cSelectAvatar_CacheSelection_82656438(pThis);
    return pThis;
}
