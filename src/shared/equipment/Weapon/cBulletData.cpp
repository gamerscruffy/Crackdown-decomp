// z:\rtw\depts\prog\libraries\shared\equipment\weapon\cBulletData.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cBulletData.h"
#include "rws/attributes.h"
#include "fundamental/cString.h"
#include "fundamental/inplace.h"
#include "rws/eventhandler.h"
#include "rws/message.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include "fundamental/Memory.h"

// retail 82B1E490: static initialiser registering the class with the RWS class factory (object 8306BC86).
RWS_REGISTERCLASS(cBulletData, 0xAC);

extern char Vtbl_82080E3C[]; // retail 82080E3C
extern char Vtbl_8209B08C[]; // retail 8209B08C
extern char Vtbl_8209B0C0[]; // retail 8209B0C0

extern void sub_82710028(void* pId);                             // retail 82710028: releases an event id
extern void sub_8236F798(const char* szName, cBulletData* pData); // retail 8236F798

// retail 8236A0C0
cBulletData::cBulletData(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    *(int*)(p + 0x4) = 0;
    *(int*)(p + 0x8) = 0;
    *(int*)(p + 0xC) = 0;
    *(int*)(p + 0x10) = 0;
    *(int*)(p + 0x14) = 0;
    *(char**)(p + 0x18) = Vtbl_82080E3C;
    *(int*)(p + 0x1C) = 1;
    *(float*)(p + 0x20) = 0.0f;
    *(char**)(p + 0x0) = Vtbl_8209B08C;
    *(float*)(p + 0x24) = 0.0f;
    *(char**)(p + 0x18) = Vtbl_8209B0C0;
    *(float*)(p + 0x28) = 0.0f;
    *(float*)(p + 0x2C) = 0.0f;
    *(float*)(p + 0x30) = 0.0f;
    *(float*)(p + 0x34) = 0.0f;
    *(float*)(p + 0x38) = 0.0f;
    *(float*)(p + 0x3C) = 0.0f;
    *(float*)(p + 0x40) = 0.0f;
    *(bool*)(p + 0x44) = false;
    *(bool*)(p + 0x45) = false;
    *(bool*)(p + 0x46) = false;
    *(bool*)(p + 0x47) = false;
    *(bool*)(p + 0x68) = false;
    *(bool*)(p + 0x69) = false;
    *(bool*)(p + 0x6A) = false;
    *(int*)(p + 0x7C) = -1;
    *(float*)(p + 0x48) = 0.0f;
    *(float*)(p + 0x4C) = 0.0f;
    *(float*)(p + 0x50) = 0.0f;
    *(float*)(p + 0x54) = 0.0f;
    *(float*)(p + 0x58) = 0.0f;
    *(float*)(p + 0x5C) = 0.0f;
    *(float*)(p + 0x6C) = 0.0f;
    *(float*)(p + 0x70) = 0.0f;
    *(float*)(p + 0x74) = 0.0f;
    *(float*)(p + 0x78) = 0.0f;
    new (p + 0x80, kInPlace) Fun_Runtime::cString();
    *(int*)(p + 0x9C) = -1;
    *(int*)(p + 0xA0) = 0;
    *(short*)(p + 0xA4) = 0;
    *(short*)(p + 0xA6) = 0;
    *(int*)(p + 0xA8) = 0;
    *(int*)(p + 0x60) = -1;
    *(int*)(p + 0x64) = -1;
}

// retail 8236A388
void cBulletData::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cBulletData";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
        {
            RWS::CEventId* pId = (RWS::CEventId*)(p + 0xA0);
            ((RWS::CEventHandler*)(p + 0x18))->UnLinkMsg(*pId);
            sub_82710028(pId);
            pId->Register((const char*)&cursor.m_pEntry->m_Data, "cBulletData*");
            if (pId->pEventId != RWS::g_pNotAValidMessage)
                RWS::CEventHandler::LinkMsgToEventHandler((RWS::CEventHandler*)(p + 0x18), *pId, 0);
            *(const char**)(p + 0xA8) = (const char*)&cursor.m_pEntry->m_Data;
            break;
        }
        case 1:
            *(float*)(p + 0x20) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 2:
            *(float*)(p + 0x24) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 3:
            *(float*)(p + 0x28) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 4:
            *(float*)(p + 0x2C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 5:
            *(float*)(p + 0x30) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 6:
            *(unsigned char*)(p + 0x47) = static_cast<unsigned char>(SwapU32(cursor.m_pEntry->m_Data));
            break;
        case 7:
            *(float*)(p + 0x34) = -SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 8:
            *(float*)(p + 0x38) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 13:
            *(float*)(p + 0x40) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 9:
            *(bool*)(p + 0x44) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 10:
            *(bool*)(p + 0x45) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 11:
            *(float*)(p + 0x3C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 12:
            *(bool*)(p + 0x46) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 14:
            *(float*)(p + 0x6C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 15:
            *(float*)(p + 0x70) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 16:
            *(float*)(p + 0x74) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 17:
            *(float*)(p + 0x78) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 18:
            *(int*)(p + 0x7C) = VFX::cParticleEffectManager::ms_pInstance->RetEffectId((const char*)cursor.m_pEntry->m_Data);
            break;
        case 19:
            *(Fun_Runtime::cString*)(p + 0x80) = Fun_Runtime::cString((const char*)cursor.m_pEntry->m_Data);
            break;
        case 20:
            *(bool*)(p + 0x6A) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 21:
            *(float*)(p + 0x5C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 22:
            *(bool*)(p + 0x68) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 23:
            *(unsigned int*)(p + 0x64) = SwapU32(cursor.m_pEntry->m_Data);
            break;
        case 24:
            *(float*)(p + 0x48) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 25:
            *(float*)(p + 0x4C) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 26:
            *(float*)(p + 0x50) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 27:
            *(bool*)(p + 0x69) = SwapU32(cursor.m_pEntry->m_Data) != 0;
            break;
        case 28:
            *(unsigned int*)(p + 0x60) = SwapU32(cursor.m_pEntry->m_Data);
            break;
        case 29:
            *(float*)(p + 0x54) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        case 30:
            *(float*)(p + 0x58) = SwapFloat(cursor.m_pEntry->m_Data);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(
            reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    sub_8236F798(*(const char**)(p + 0xA8), this);
}

extern void sub_827101E0(void* pHandler, void* pMsg); // retail 827101E0 (cEventHandler::UnLinkMsg)
extern void sub_8213BFF8(void* pThis, int bBuilt, int nNewSize); // retail 8213BFF8 (std::string::_Tidy)
extern void sub_8270E458(void* pThis); // retail 8270E458 (attribute handler base cleanup)
extern char Vtbl_8209B08C[]; // retail 8209B08C
extern char Vtbl_8209B0C0[]; // retail 8209B0C0
extern char Vtbl_82080E3C[]; // retail 82080E3C (RWS::CEventHandler)
extern char Vtbl_82075144[]; // retail 82075144 (RWS::CAttributeHandler)

// retail 8236A1C8: scalar deleting destructor.
void* cBulletData_DeletingDtor(void* pThis, unsigned int nFlags)
{
    char* p = (char*)pThis;
    *(void**)p = Vtbl_8209B08C;
    *(void**)(p + 0x18) = Vtbl_8209B0C0;
    sub_827101E0(p + 0x18, p + 0xa0);
    ((RWS::CEventId*)(p + 0xa0))->~CEventId();
    sub_8213BFF8(p + 0x80, 1, 0);
    *(void**)(p + 0x18) = Vtbl_82080E3C;
    *(void**)p = Vtbl_82075144;
    sub_8270E458(p + 0x8);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

// retail 8236A270 (no .pdata): if *pQuery equals the id at +0x88, stores the base object (this-0x18) into pQuery[1]
void cBulletData_MatchId_8236A270(char* pThis, int* pQuery)
{
    if (static_cast<unsigned int>(pQuery[0]) != *reinterpret_cast<unsigned int*>(pThis + 0x88))
        return;
    pQuery[1] = reinterpret_cast<int>(pThis - 0x18);
}

#include "fundamental/cString.h"
extern void sub_82370668(void* pResult, void* pMap, void* pPair); // map<cString,int>::insert
extern void sub_82370488(void* pVector, void* pValue);            // vector push_back
extern char g_BulletMap_8306BCD4[];
extern char g_BulletVector_8306D7C8[];

extern void sub_82370860(void* pResult, void* pMap, void* pKey); // retail 82370860: map<cString,int>::find(result, map, key)

// retail 8236A290 - PROVISIONAL name
void cBulletData::ResolveSlotIndex()
{
    char* p = (char*)this;
    const unsigned short* pWide;
    if (*(unsigned int*)(p + 0x98) < 8)
        pWide = (const unsigned short*)(p + 0x84);
    else
        pWide = *(const unsigned short**)(p + 0x84);
    char szName[100];
    unsigned int n = 0;
    while (*pWide != 0 && n < 99)
    {
        szName[n] = (char)*pWide;
        ++pWide;
        ++n;
    }
    szName[n] = 0;
    char* pFound;
    {
        Fun_Runtime::cString key(szName);
        sub_82370860(&pFound, g_BulletMap_8306BCD4, &key);
    }
    if (pFound != *(char**)(g_BulletMap_8306BCD4 + 4))
        *(int*)(p + 0x9C) = *(int*)(pFound + 0x28);
    else
        *(int*)(p + 0x9C) = -1;
}

// retail 8236F798 - PROVISIONAL name: register bullet data by name in the first free slot (or the name's old slot).
void sub_8236F798(const char* szName, cBulletData* pData)
{
    cBulletData* pValue = pData;
    char* pVec = g_BulletVector_8306D7C8;
    unsigned int nFree = 0;
    cBulletData** pBegin = *(cBulletData***)(pVec + 4);
    cBulletData** pEnd = *(cBulletData***)(pVec + 8);
    while (pBegin != 0 && nFree < (unsigned int)(pEnd - pBegin) && pBegin[nFree] != 0)
        ++nFree;
    struct sPair
    {
        sPair(const char* sz, int n) : m_Name(sz), m_nIndex(n) {}
        Fun_Runtime::cString m_Name;
        int m_nIndex;
    };
    struct sResult
    {
        char* pNode;
        bool bInserted;
    } result;
    {
        sPair pair(szName, nFree);
        sub_82370668(&result, g_BulletMap_8306BCD4, &pair);
    }
    if (!result.bInserted)
    {
        unsigned int nIndex = *(unsigned int*)(result.pNode + 0x28);
        (*(cBulletData***)(pVec + 4))[nIndex] = pData;
        return;
    }
    pBegin = *(cBulletData***)(pVec + 4);
    if (nFree == (pBegin ? (unsigned int)(*(cBulletData***)(pVec + 8) - pBegin) : 0))
        sub_82370488(pVec, &pValue);
    else
        pBegin[nFree] = pData;
}

const char* cBulletData::RetName() const
{
    return "cBulletData";
}

extern void sub_8236A1C8(void* pThis, unsigned nFlags); // retail 8236A1C8 (cBulletData scalar deleting destructor)

// retail 8236B830 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cBulletData_Slot0_8236B830(char* pThis, unsigned nFlags)
{
    sub_8236A1C8(pThis - 0x18, nFlags);
}
