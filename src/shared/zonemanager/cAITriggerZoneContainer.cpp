// cAITriggerZoneContainer (header path from retail assert; raw-offset pass, class not modelled)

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
