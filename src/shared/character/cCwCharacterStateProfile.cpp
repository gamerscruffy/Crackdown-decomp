// z:\rtw\depts\prog\libraries\shared\character\ccwcharacterstateprofile.h (.cpp name assumed; part: only HandleAttributes)
#include "rws/attributes.h"
#include "rws/message.h"
#include "fundamental/cString.h"
#include "animation/cAnimationProfile.h"
#include "animation/cAnimActions.h"

extern void RegisterAndLinkMsg(void* pLinks, void* pEvent, const char* pName, const char* pType); // retail 82710430

class cCwCharacterStateProfile
{
public:
    const char* RetName() const; // retail 82297658 (non-virtual here: the base chain is unmodelled)
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 8229DA68 (non-virtual here: the base chain is unmodelled)
};

// retail 82297658 (no .pdata)
const char* cCwCharacterStateProfile::RetName() const
{
    return "cCwCharacterStateProfile";
}

// retail 8229DA68. Attribute 0 names the profile and links its "return me" message; 2..46 fill +0x100..+0x1B0.
void cCwCharacterStateProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = reinterpret_cast<char*>(this);
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cCwCharacterStateProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        const char* pData = reinterpret_cast<const char*>(cursor.m_pEntry->m_Data);
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            *(Fun_Runtime::cStringc*)(p + 0x1b4) = Fun_Runtime::cStringc(pData);
            RegisterAndLinkMsg(p + 0x18, p + 0x1d0, pData, "return cCwCharacterStateProfile*");
            break;
        case 2:
            *(cAnimationProfile**)(p + 0x100) =
                reinterpret_cast<cAnimationProfile*>(g_pAnimRateGlobals)->RequestProfile(pData);
            break;
        case 3:
            *(float*)(p + 0x104) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 4:
            *(float*)(p + 0x108) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 5:
            *(float*)(p + 0x10C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 6:
            *(float*)(p + 0x110) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 7:
            *(float*)(p + 0x114) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 8:
            *(float*)(p + 0x118) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 9:
            *(float*)(p + 0x11C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 10:
            *(float*)(p + 0x120) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 11:
            *(cAnimationProfile**)(p + 0x124) =
                reinterpret_cast<cAnimationProfile*>(g_pAnimRateGlobals)->RequestProfile(pData);
            break;
        case 12:
            *(float*)(p + 0x128) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 13:
            *(float*)(p + 0x12C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 14:
            *(float*)(p + 0x130) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 15:
            *(float*)(p + 0x134) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 16:
            *(float*)(p + 0x138) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 17:
            *(float*)(p + 0x13C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 18:
            *(float*)(p + 0x140) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 19:
            *(float*)(p + 0x144) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 20:
            *(cAnimationProfile**)(p + 0x148) =
                reinterpret_cast<cAnimationProfile*>(g_pAnimRateGlobals)->RequestProfile(pData);
            break;
        case 21:
            *(float*)(p + 0x14C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 22:
            *(float*)(p + 0x150) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 23:
            *(float*)(p + 0x154) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 24:
            *(float*)(p + 0x158) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 25:
            *(float*)(p + 0x15C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 26:
            *(float*)(p + 0x160) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 27:
            *(float*)(p + 0x164) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 28:
            *(float*)(p + 0x168) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 29:
            *(cAnimationProfile**)(p + 0x16C) =
                reinterpret_cast<cAnimationProfile*>(g_pAnimRateGlobals)->RequestProfile(pData);
            break;
        case 30:
            *(float*)(p + 0x170) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 31:
            *(float*)(p + 0x174) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 32:
            *(float*)(p + 0x178) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 33:
            *(float*)(p + 0x17C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 34:
            *(float*)(p + 0x180) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 35:
            *(float*)(p + 0x184) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 36:
            *(float*)(p + 0x188) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 37:
            *(float*)(p + 0x18C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 38:
            *(cAnimationProfile**)(p + 0x190) =
                reinterpret_cast<cAnimationProfile*>(g_pAnimRateGlobals)->RequestProfile(pData);
            break;
        case 39:
            *(float*)(p + 0x194) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 40:
            *(float*)(p + 0x198) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 41:
            *(float*)(p + 0x19C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 42:
            *(float*)(p + 0x1A0) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 43:
            *(float*)(p + 0x1A4) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 44:
            *(float*)(p + 0x1A8) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 45:
            *(float*)(p + 0x1AC) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 46:
            *(float*)(p + 0x1B0) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

// ---- destructor body (retail 8229D9D8; called by DeletingDtor_8229D970) ----
// Symbol name kept so that the existing deleting destructor links against it.
extern void sub_827101E0(void* pHandler, void* pId); // retail 827101E0 (cEventHandler::UnLinkMsg)
extern void sub_82710028(void* pId);                 // retail 82710028 (RWS::CEventId::~CEventId)
extern void sub_8213BFF8(void* pStr, int bFree, int nSize); // retail 8213BFF8 (std::string::_Tidy)
extern void sub_82398E60(void* pThis);               // retail 82398E60 (cNonGameBase::~cNonGameBase)
extern char Vtbl_8208A588[]; // retail 8208A588
extern char Vtbl_8208A68C[]; // retail 8208A68C
extern char Vtbl_8208A6A4[]; // retail 8208A6A4
extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_8208A6BC[]; // retail 8208A6BC

void Dtor_8229D9D8(void* pThis)
{
    char* p = (char*)pThis;
    *(char**)p = Vtbl_8208A588;
    *(char**)(p + 0x18) = Vtbl_8208A68C;
    *(char**)(p + 0x20) = Vtbl_8208A6A4;
    *(char**)(p + 0x34) = Vtbl_820A15F4;
    *(char**)(p + 0x40) = Vtbl_8208A6BC;
    sub_827101E0(p + 0x18, p + 0x1d0);
    sub_82710028(p + 0x1d0);
    sub_8213BFF8(p + 0x1b4, 1, 0);
    sub_82398E60(pThis);
}

// retail 8229E550 (no .pdata): if *pQuery equals the id at +0x1B8, stores the base object (this-0x18) into pQuery[1]
void cCwCharacterStateProfile_MatchId_8229E550(char* pThis, int* pQuery)
{
    if (static_cast<unsigned int>(pQuery[0]) != *reinterpret_cast<unsigned int*>(pThis + 0x1B8))
        return;
    pQuery[1] = reinterpret_cast<int>(pThis - 0x18);
}

// retail 822C1680 (PROVISIONAL name; vtable 8208A588 slot 5): stores the word at 82E508B8 into *pOut.
extern int g_nRetOk_82E508B8; // retail 82E508B8
void cCwCharacterStateProfile_Slot5_822C1680(int* pOut)
{
    *pOut = g_nRetOk_82E508B8;
}
