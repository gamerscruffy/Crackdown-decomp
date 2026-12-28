// z:\rtw\depts\prog\libraries\shared\physics\cSixWheelerProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "fundamental/Memory.h"
#include "physics/vehiclepartnames.h"
#include "cSixWheelerProfile.h"
#include "fundamental/cString.h"
#include "rws/message.h"
#include "fundamental/cSafeDeletablePointer.h"

// retail 824B1360 (no .pdata)
const char* cSixWheelerProfile::RetName() const
{
    return "cSixWheelerProfile";
}

// retail 82B2B628: static initialiser registering the class with the RWS class factory (object 8309E1D5).
RWS_REGISTERCLASS(cSixWheelerProfile, 0x950);

extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_820B84F8[]; // retail 820B84F8
extern char Vtbl_820B8608[]; // retail 820B8608
extern char Vtbl_820B8620[]; // retail 820B8620
extern char Vtbl_820B8638[]; // retail 820B8638
extern char Glob_8207047C[]; // retail 8207047C (float)
struct sRaw_824B12A0 { char b[0x950]; };
extern void* sub_824ABFE8(void* pMem, const RWS::CAttributePacket& attr); // retail 824ABFE8
RWS::CAttributeHandler* cSixWheelerProfile::MakeNew(const RWS::CAttributePacket& attr) // retail 824B12A0
{
    void* pMem = new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cSixWheelerProfile.h", 47) sRaw_824B12A0;
    if (pMem)
    {
        sub_824ABFE8(pMem, attr);
        float f0 = *(float*)Glob_8207047C;
        *(int*)pMem = (int)Vtbl_820B84F8;
        *(int*)((char*)pMem + 0x18) = (int)Vtbl_820B8608;
        *(int*)((char*)pMem + 0x20) = (int)Vtbl_820B8620;
        *(int*)((char*)pMem + 0x34) = (int)Vtbl_820A15F4;
        *(int*)((char*)pMem + 0x40) = (int)Vtbl_820B8638;
        *(volatile int*)((char*)pMem + 0x944) = 0;
        *(volatile short*)((char*)pMem + 0x948) = 0;
        *(volatile short*)((char*)pMem + 0x94a) = 0;
        *(volatile float*)((char*)pMem + 0x77c) = f0;
        return (RWS::CAttributeHandler*)pMem;
    }
    return 0;
}

extern void sub_824AC390(void* pThis, const RWS::CAttributePacket& attr); // retail 824AC390 (cLandVehicleProfile attribute handler)

// retail 824B14C0
void cSixWheelerProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cSixWheelerProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0: *(bool*)(p + 0x79E) = SwapU32(&cursor.m_pEntry->m_Data) != 0; break;
        case 1: *(float*)(p + 0x77C) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 2: *(float*)(p + 0x930) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 3: *(float*)(p + 0x934) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 4: *(float*)(p + 0x93C) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 5: *(float*)(p + 0x938) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        case 6: *(float*)(p + 0x940) = SwapFloat(&cursor.m_pEntry->m_Data); break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    sub_824AC390(this, attr);
    // Sends the message stored at +0x944 with the profile name (string at +0x330) as its data.
    RWS::CMsg msg(*(RWS::CEventId*)(p + 0x944), 0);
    msg.pData = (void*)((Fun_Runtime::cString*)(p + 0x330))->c_str();
    msg.nNetCommID = 0;
    RWS::SendMsg(msg);
}

extern void Dtor_824AC2D8(void* pThis); // retail 824AC2D8 (base destructor)

// retail 824B1370: cSixWheelerProfile scalar deleting destructor (compiler-generated; the base chain is not modelled yet).
void* cSixWheelerProfile_DeletingDtor(void* pThis, unsigned int nFlags)
{
    *(void**)pThis = Vtbl_820B84F8;
    *(void**)((char*)pThis + 0x18) = Vtbl_820B8608;
    *(void**)((char*)pThis + 0x20) = Vtbl_820B8620;
    *(void**)((char*)pThis + 0x34) = Vtbl_820A15F4;
    *(void**)((char*)pThis + 0x40) = Vtbl_820B8638;
    ((RWS::CEventId*)((char*)pThis + 0x944))->~CEventId();
    Dtor_824AC2D8(pThis);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

// retail 824B1778: derives the two drive-mode flags from the attribute byte at +0x79E
void cSixWheelerProfile_UpdateDriveFlags_824B1778(char* pThis)
{
    unsigned char bFlag = *reinterpret_cast<unsigned char*>(pThis + 0x79E);
    *reinterpret_cast<unsigned char*>(pThis + 0x79C) = 0;
    *reinterpret_cast<unsigned char*>(pThis + 0x79D) = 0;
    if (bFlag != 0)
        *reinterpret_cast<unsigned char*>(pThis + 0x79C) = 1;
    else
        *reinterpret_cast<unsigned char*>(pThis + 0x79D) = 1;
}

extern unsigned char sub_824E74C8(void* pThis, float* pVec);        // retail 824E74C8
void cSixWheelerProfile_TrackContact_824F2A40(char* pThis, unsigned long long nKey);            // retail 824F2A40
extern long long* sub_8213BD00(long long* pOut, void* pObj, int nArg); // retail 8213BD00

// One of the 20 tracked-contact entries at cSixWheelerProfile+0x60 (PROVISIONAL name).
struct cSixWheelerContact
{
    Fun_Runtime::cSafeDeletablePointer<Fun_Runtime::cSafeDeletable> m_pObject; // +0x00
    unsigned char m_nFrames;                                                   // +0x10
};

// retail 824F2A40 - PROVISIONAL name (owner: only called by slot 23 below): refreshes the entry that already tracks the
// object, else puts it in the first free entry.
void cSixWheelerProfile_TrackContact_824F2A40(char* pThis, unsigned long long nKey)
{
    char* pObj = reinterpret_cast<char*>(static_cast<unsigned int>(nKey));
    cSixWheelerContact* aContact = reinterpret_cast<cSixWheelerContact*>(pThis + 0x60);
    bool bFound = false;
    for (int i = 0; i < 20; ++i)
    {
        Fun_Runtime::cSafeDeletable* pTarget = reinterpret_cast<Fun_Runtime::cSafeDeletable*>(pObj ? pObj + 0x20 : 0);
        if (aContact[i].m_pObject.m_pPtr == pTarget)
        {
            bFound = true;
            aContact[i].m_nFrames = 6;
            break;
        }
    }
    if (bFound)
        return;
    for (int i = 0; i < 20; ++i)
    {
        char* pUsed = reinterpret_cast<char*>(aContact[i].m_pObject.m_pPtr);
        if (pUsed == 0 || pUsed - 0x20 == 0)
        {
            aContact[i].m_pObject = Fun_Runtime::cSafeDeletablePointer<Fun_Runtime::cSafeDeletable>(
                reinterpret_cast<Fun_Runtime::cSafeDeletable*>(pObj ? pObj + 0x20 : 0));
            aContact[i].m_nFrames = 6;
            return;
        }
    }
}

// retail 824F25D0 (PROVISIONAL name; vtable slot 23): when the flag at +0x200 is set, picks one of the two sub-objects of pEvent (the one that is not the owner's virtual-0x260 result), looks its key up and, when sub_824E74C8 accepts the position pEvent+0xC, forwards the key to cSixWheelerProfile_TrackContact_824F2A40.
void cSixWheelerProfile_Slot23_824F25D0(char* pThis, char** pEvent)
{
    if (*(unsigned char*)(pThis + 0x200) == 0)
        return;
    char* pOwner = *(char**)(pThis + 4);
    char* pA = (char*)pEvent[0];
    char* pB = (char*)pEvent[1];
    char* pObjA = pA + *(int*)(pA + 0x10);
    char* pObjB = pB + *(int*)(pB + 0x10);
    typedef char* (*tFn)(char*);
    char* pSelf = (*(tFn**)pOwner)[0x260 / 4](pOwner);
    char* pPick = pObjB;
    if (pObjA != pSelf)
        pPick = pObjA;
    long long nKeyBuf;
    long long nKey = *sub_8213BD00(&nKeyBuf, pPick, 0);
    float* pSrc = (float*)pEvent[3];
    float aVec[3];
    aVec[0] = pSrc[0];
    aVec[1] = pSrc[1];
    aVec[2] = pSrc[2];
    if (sub_824E74C8(pThis + 0x10, aVec) != 0)
        cSixWheelerProfile_TrackContact_824F2A40(pThis, (unsigned long long)nKey);
}

// retail 824F2BD0 (PROVISIONAL name; vtable slot 22): when the flag at +0x200 is set and sub_824E74C8 accepts the position pEvent[4], stores 0xA00 into the halfword at +4 of pEvent[5].
void cSixWheelerProfile_Slot22_824F2BD0(char* pThis, char** pEvent)
{
    if (*(unsigned char*)(pThis + 0x200) == 0)
        return;
    // ORIGINAL BUG: the two chain walks below (following the +0xC links of pEvent[0] to their end) have no effect on the result.
    char* pLink = *(char**)(pEvent[0] + 0xC);
    while (pLink)
        pLink = *(char**)(pLink + 0xC);
    pLink = *(char**)(pEvent[0] + 0xC);
    while (pLink)
        pLink = *(char**)(pLink + 0xC);
    char* pOwner = *(char**)(pThis + 4);
    typedef void (*tFn)(char*);
    (*(tFn**)pOwner)[0x260 / 4](pOwner);
    float* pSrc = (float*)pEvent[4];
    float aVec[3];
    aVec[0] = pSrc[0];
    aVec[1] = pSrc[1];
    aVec[2] = pSrc[2];
    if (sub_824E74C8(pThis + 0x10, aVec) != 0)
        *(unsigned short*)(pEvent[5] + 4) = 0xA00;
}

extern void sub_824B1370(void* pThis, unsigned nFlags); // retail 824B1370 (cSixWheelerProfile scalar deleting destructor)

// retail 824F1D50 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cSixWheelerProfile_Slot0_824F1D50(char* pThis, unsigned nFlags)
{
    sub_824B1370(pThis - 0x18, nFlags);
}

// retail 824F1E18 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void cSixWheelerProfile_Slot0_824F1E18(char* pThis, unsigned nFlags)
{
    sub_824B1370(pThis - 0x20, nFlags);
}

// retail 824F1E30 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void cSixWheelerProfile_Slot0_824F1E30(char* pThis, unsigned nFlags)
{
    sub_824B1370(pThis - 0x40, nFlags);
}
