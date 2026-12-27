// cAITriggerZoneContainer (header path from retail assert; raw-offset pass, class not modelled)
#include <string.h>
#include <string>
#include "fundamental/cString.h"

struct sPhantomResult
{
    char m_bOk;
};

// the Havok phantom: only the third virtual is used here
class cTriggerPhantom
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual sPhantomResult Release();
};

extern char* g_p82DE44FC;    // retail 82DE44FC, the container instance

extern void* sub_8269F8D8(char* pThis);               // retail 8269F8D8 (cAITriggerZone constructor)
extern void* sub_824E9FA0(void* pPhantom);           // retail 824E9FA0 (trigger phantom base constructor)
extern char Vtbl_820E7E18[];                         // retail 820E7E18 (trigger phantom vtable)

// retail 8269EFA0: PROVISIONAL name; constructs 0x640 zones (stride 0xB0), 255 phantoms (+0x44E10, stride 0x290) and the phantom free stack (+0x6DB80).
void* sub_8269EFA0(char* pThis)
{
    char* pZone = pThis;
    for (int i = 0x63F; i >= 0; --i, pZone += 0xB0)
        sub_8269F8D8(pZone);
    *(short*)(pThis + 0x44C00) = 0;
    *(int*)(pThis + 0x44E04) = 0;
    *(int*)(pThis + 0x44E08) = 0;
    char* pPhantomBegin = pThis + 0x44E10;
    char* pPhantom = pPhantomBegin;
    for (int i = 0xFE; i >= 0; --i)
    {
        pPhantom = (char*)sub_824E9FA0(pPhantom);
        *(char**)pPhantom = Vtbl_820E7E18;
        pPhantom += 0x290;
    }
    memset(pThis + 0x44C04, 0, 0x200);
    char** ppFree = (char**)(pThis + 0x6DB80);
    for (char* p = pPhantomBegin; p != pThis + 0x6DB80; p += 0x290)
        *ppFree++ = p;
    *(unsigned char*)(pThis + 0x6DF7C) = 0xFF;
    return pThis;
}

// retail 8269F3E0: PROVISIONAL name; returns the zone's phantom to the free stack and unlinks the zone
void cAITriggerZoneContainer_Remove_8269F3E0(char* /*pThis*/, char* pZone)
{
    char* pContainer = g_p82DE44FC;
    unsigned char& nFree = *(unsigned char*)(pContainer + 0x6DF7C);
    ((char**)(pContainer + 0x6DB80))[nFree] = *(char**)(pZone + 0xA4);
    ++nFree;
    *(int*)(*(char**)(pZone + 0xA4) + 0x280) = 0;
    (*(cTriggerPhantom**)(pZone + 0xA4))->Release();

    char* pNext = *(char**)(pZone + 0x98);
    *(char**)(pZone + 0xA4) = 0;
    if (pNext != 0)
        *(char**)(pNext + 0x9C) = *(char**)(pZone + 0x9C);

    char** ppHead = (char**)(pContainer + 0x44E04);
    if (pZone == *ppHead)
        *ppHead = *(char**)(pZone + 0x98);
    else if (*(char**)(pZone + 0x9C) != 0)
        *(char**)(*(char**)(pZone + 0x9C) + 0x98) = *(char**)(pZone + 0x98);

    char** ppIter = (char**)(pContainer + 0x44E08);
    if (pZone == *ppIter)
    {
        char* p = *(char**)(pZone + 0x98);
        if (p == 0)
            p = *ppHead;
        *ppIter = p;
    }
    *(char**)(pZone + 0x98) = 0;
    *(char**)(pZone + 0x9C) = 0;
}

extern __int64 g_aZero_8306F480[2]; // retail 8306F480

// retail 8269F1C8 - PROVISIONAL name: takes the next zone of the pool (limit 0x640), names it and links it into the 128-bucket FNV hash
void* sub_8269F1C8(void* pManager, const void* pEntryData)
{
    char* pContainer = g_p82DE44FC;
    unsigned short* pCount = (unsigned short*)(pContainer + 0x44C00);
    unsigned short nIndex = *pCount;
    if (nIndex >= 0x640)
        return 0;
    char* pZone = pContainer + nIndex * 0xB0;
    *pCount = (unsigned short)(nIndex + 1);
    ((__int64*)(pZone + 0x80))[0] = g_aZero_8306F480[0];
    ((__int64*)(pZone + 0x80))[1] = g_aZero_8306F480[1];
    *(char*)(pZone + 0x90) = 0;
    *(int*)(pZone + 0x98) = 0;
    *(int*)(pZone + 0x9C) = 0;
    *(int*)(pZone + 0x94) = 0;
    *(int*)(pZone + 0xA0) = 0;
    unsigned int nHash = 0x811C9DC5;
    for (const unsigned char* pc = (const unsigned char*)pEntryData; *pc; ++pc)
        nHash = (nHash * 0x1000193) ^ *pc;
    *(unsigned int*)(pZone + 0xA0) = nHash;
    *(std::string*)(pZone + 0x1C) = *(const std::string*)&Fun_Runtime::cStringc((const char*)pEntryData);
    char** ppBucket = (char**)(pContainer + 0x44C04) + (nHash & 0x7F);
    *(char**)(pZone + 0x94) = *ppBucket;
    *ppBucket = pZone;
    return pZone;
}
