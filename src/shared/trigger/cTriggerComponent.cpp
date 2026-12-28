// z:\rtw\depts\prog\libraries\shared\trigger\cTriggerComponent.cpp (part)
#include "fundamental/Memory.h"
#include "savegame/cSaveStream.h"

extern char* g_pUnknown82DE40A8; // retail 82DE40A8 (game clock owner; read as ->+0x6C->+4->+0x54F4)

// PROVISIONAL name/layout: the settings block a component A points at (+0x1C).
struct sTriggerComponentData
{
    char m_Unknown00[0x0C];
    unsigned short m_nRequiredCount;  // +0x0C
    char m_Unknown0E[0x34 - 0x0E];
    unsigned short m_nActiveFrames;   // +0x34
    unsigned short m_nTimeLimit;      // +0x36 (units of 300 ticks)
    unsigned char m_bFireOnFirst;     // +0x38
    char m_Unknown39[0x44 - 0x39];
    unsigned short m_nRearmSeconds;   // +0x44
};

struct sTriggerPair { int a, b; }; // PROVISIONAL

#define TRIGGERCOMPONENT_FILE "z:\\rtw\\depts\\prog\\libraries\\shared\\trigger\\cTriggerComponent.cpp"

class cTriggerComponent // PROVISIONAL layout
{
public:
    cTriggerComponent() : m_nType(6), m_nFlags0(0), m_nFlags1(0), m_nMask(0x110), m_nData(0) {}
    virtual ~cTriggerComponent();

    int m_nType;
    unsigned short m_nFlags0;
    unsigned short m_nFlags1;
    int m_nMask;
    int m_nData;

    void Unknown82581AC8(SaveGame::cSaveStream& stream); // retail 82581AC8 PROVISIONAL name: vtable slot 9, save
};

class cTriggerComponentA : public cTriggerComponent // PROVISIONAL name, vtable 820D33BC
{
public:
    cTriggerComponentA() : m_nKind(6), m_nUnknown18(0), m_nUnknown1A(0), m_pUnknown1C(0) {}
    virtual ~cTriggerComponentA();

    int m_nKind;
    unsigned short m_nUnknown18;
    unsigned short m_nUnknown1A;
    void* m_pUnknown1C;

    void Unknown8258AD90(const sTriggerPair* pHit);      // retail 8258AD90 PROVISIONAL name: vtable slot 3, update
    void Unknown8258AEA8();                              // retail 8258AEA8 PROVISIONAL name: vtable slot 4, reset
    void Unknown8258AEE8();                              // retail 8258AEE8 PROVISIONAL name: vtable slot 5
    char* Unknown82593188() const;                       // retail 82593188 PROVISIONAL name: vtable slot 6
    void Unknown82581EB8(char* pData);                   // retail 82581EB8 PROVISIONAL name: vtable slot 7
    void Unknown8258B040(SaveGame::cSaveStream& stream); // retail 8258B040 PROVISIONAL name: vtable slot 9, save
};

class cTriggerComponentB : public cTriggerComponent // PROVISIONAL name, vtable 820D33E8
{
public:
    cTriggerComponentB() : m_bUnknown14(false), m_pUnknown18(0) {}
    virtual ~cTriggerComponentB();

    bool m_bUnknown14;
    void* m_pUnknown18;

    void Unknown82581ED0();                              // retail 82581ED0 PROVISIONAL name: vtable slot 3, update
};

// retail 825821E8. PROVISIONAL name: component factory.
cTriggerComponent* cTriggerComponent_Create_825821E8(void* /*pOwner*/, int nType)
{
    if (nType == 0)
        return new((eMemType)0x22, TRIGGERCOMPONENT_FILE, 0x62) cTriggerComponentA;
    if (nType == 1)
        return new((eMemType)0x22, TRIGGERCOMPONENT_FILE, 0x65) cTriggerComponentB;
    return 0;
}

// retail 82581AC8
void cTriggerComponent::Unknown82581AC8(SaveGame::cSaveStream& stream)
{
    stream.WriteValue(m_nType);
    stream.WriteValue(m_nFlags0);
    stream.WriteValue(m_nFlags1);
}

// retail 82581ED0: counts updates in state 3 up to the data's word at +8, then latches +0x14.
void cTriggerComponentB::Unknown82581ED0()
{
    if ((unsigned)m_nType != 3)
        return;
    if (++m_nFlags0 != *(unsigned short*)((char*)m_pUnknown18 + 8))
        return;
    m_nFlags0 = 0;
    m_bUnknown14 = true;
}

// retail 82581EB8: stores the block given by the pointer 4 bytes past it.
void cTriggerComponentA::Unknown82581EB8(char* pData)
{
    m_pUnknown1C = pData ? pData - 4 : 0;
}

// retail 8258AD90: state 3 counts hits (within the time limit) until the component fires; states 1 and 2 count down.
void cTriggerComponentA::Unknown8258AD90(const sTriggerPair* pHit)
{
    switch ((unsigned int)m_nType)
    {
    case 1:
        if (m_nUnknown18 != 0 && --m_nUnknown18 == 0)
            m_nKind = 0;
        break;
    case 2:
        if (m_nUnknown1A != 0 && --m_nUnknown1A == 0)
            m_nKind = 3;
        break;
    case 3:
    {
        unsigned int nTime = *(unsigned int*)(*(char**)(*(char**)(g_pUnknown82DE40A8 + 0x6C) + 4) + 0x54F4);
        sTriggerComponentData* pData = (sTriggerComponentData*)m_pUnknown1C;
        if (nTime / 300 < pData->m_nTimeLimit)
            return;
        if (++m_nFlags0 != 1 || pData->m_bFireOnFirst == 0)
        {
            if (m_nFlags0 < pData->m_nRequiredCount)
                return;
        }
        m_nUnknown18 = pData->m_nActiveFrames;
        m_nKind = m_nUnknown18 != 0 ? 1 : 0;
        *(sTriggerPair*)&m_nMask = *pHit;
        break;
    }
    }
}

// retail 8258AEA8
void cTriggerComponentA::Unknown8258AEA8()
{
    sTriggerComponentData* pData = (sTriggerComponentData*)m_pUnknown1C;
    unsigned int nType = (unsigned int)m_nType;
    m_nFlags0 = 0;
    m_nFlags1 = 0;
    m_nUnknown18 = pData->m_nActiveFrames;
    m_nUnknown1A = (unsigned short)(pData->m_nRearmSeconds * 60);
    if ((unsigned)nType == 0)
        m_nKind = 3;
}

// retail 8258AEE8
void cTriggerComponentA::Unknown8258AEE8()
{
    if ((unsigned)m_nType != 5)
        m_nKind = 5;
}

// retail 82593188
char* cTriggerComponentA::Unknown82593188() const
{
    return m_pUnknown1C ? (char*)m_pUnknown1C + 4 : 0;
}

// retail 8258B040
void cTriggerComponentA::Unknown8258B040(SaveGame::cSaveStream& stream)
{
    Unknown82581AC8(stream);
    stream.WriteValue(m_nKind);
    stream.WriteValue(m_nUnknown18);
    stream.WriteValue(m_nUnknown1A);
}
