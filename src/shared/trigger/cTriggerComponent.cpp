// z:\rtw\depts\prog\libraries\shared\trigger\cTriggerComponent.cpp (part)
#include "fundamental/Memory.h"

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
};

class cTriggerComponentB : public cTriggerComponent // PROVISIONAL name, vtable 820D33E8
{
public:
    cTriggerComponentB() : m_bUnknown14(false), m_pUnknown18(0) {}
    virtual ~cTriggerComponentB();

    bool m_bUnknown14;
    void* m_pUnknown18;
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
