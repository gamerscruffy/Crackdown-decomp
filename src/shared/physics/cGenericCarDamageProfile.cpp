// z:\rtw\depts\prog\libraries\shared\physics\cGenericCarDamageProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cGenericCarDamageProfile.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/GOMManager.h"

extern Fun_Runtime::cClass* g_pClass_cProp; // retail 830A771C (cProp.cpp)

// retail 824B2528 (no .pdata)
const char* cGenericCarDamageProfile::RetName() const
{
    return "cGenericCarDamageProfile";
}

// retail 82B2B6C8: static initialiser registering the class with the RWS class factory (object 8309E1D7).
RWS_REGISTERCLASS(cGenericCarDamageProfile, 0x5C);

extern float g_f82072008; // retail 82072008
extern void sub_8213BFF8(void* pThis, int bBuilt, int nNewSize); // retail 8213BFF8 (std::string::_Tidy)
class cGenericCarDamageProfile;
extern cGenericCarDamageProfile* g_pGenericCarDamageProfile; // retail 82DE3F20 (PROVISIONAL name)
// Retail vtable 820B3594; the class's own virtuals are not decompiled, so one stands in to give it a vtable.
struct sHandler_824B2460 : public RWS::CAttributeHandler
{
    int m_n18, m_n1c;
    char m_Str20[0x1c]; // std::string
    char m_Str3c[0x1c]; // std::string
    float m_f58;
    virtual void Virtual_08() {}
    __forceinline sHandler_824B2460() : m_n18(0), m_n1c(0)
    {
        sub_8213BFF8(m_Str20, 0, 0);
        sub_8213BFF8(m_Str3c, 0, 0);
        m_f58 = g_f82072008;
        g_pGenericCarDamageProfile = (cGenericCarDamageProfile*)this;
    }
};
RWS::CAttributeHandler* cGenericCarDamageProfile::MakeNew(const RWS::CAttributePacket& attr) // retail 824B2460
{
    return new((eMemType)0x10, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cGenericCarDamageProfile.h", 0x25) sHandler_824B2460;
}

// retail 824B25D8
void cGenericCarDamageProfile::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cGenericCarDamageProfile";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
        {
            const char* pName = reinterpret_cast<const char*>(cursor.m_pEntry->m_Data);
            {
                Fun_Runtime::cStringc sName(pName);
                m_Name20 = sName;
            }
            m_pPrototype18 = GOM::g_pGameObjectManager->FindPrototype(pName, *g_pClass_cProp);
            break;
        }
        case 1:
        {
            const char* pName = reinterpret_cast<const char*>(cursor.m_pEntry->m_Data);
            {
                Fun_Runtime::cStringc sName(pName);
                m_Name3C = sName;
            }
            m_pPrototype1C = GOM::g_pGameObjectManager->FindPrototype(pName, *g_pClass_cProp);
            break;
        }
        case 2:
            m_f58 = SwapFloat(cursor.m_pEntry->m_Data) * 0.01f;
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

extern void sub_8213B6D8(void* pThis, int bBuilt, int nNewSize); // retail 8213B6D8 (std::string::_Tidy)
extern void sub_8270E458(void* pThis); // retail 8270E458 (attribute handler base cleanup)
extern char Vtbl_820B3594[]; // retail 820B3594
extern char Vtbl_82075144[]; // retail 82075144 (RWS::CAttributeHandler)

// retail 824B2538: scalar deleting destructor.
void* cGenericCarDamageProfile_DeletingDtor(void* pThis, unsigned int nFlags)
{
    char* p = (char*)pThis;
    *(void**)p = Vtbl_820B3594;
    sub_8213B6D8(p + 0x3c, 1, 0);
    sub_8213B6D8(p + 0x20, 1, 0);
    *(void**)p = Vtbl_82075144;
    sub_8270E458(p + 0x8);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}
