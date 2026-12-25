// z:\rtw\depts\prog\libraries\shared\gamemanager\cStarGame.cpp (only the header's prototype factory so far)
#include "rws/classfactory.h"
#include "cStarGame.h"
#include "gamemanager/cGameManager.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "gameobjectmanager/GOMManager.h"

Fun_Runtime::cClass* cStarGame::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 39) Fun_Runtime::cClass(262, "cStarGame", 0x2C0);
    return s_pClass;
}

// retail 82B20218: static initialiser caching the class descriptor in 830710D4 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cStarGame = cStarGame::StaticCreateClass();

// retail 82B202A8: static initialiser registering the class with the RWS class factory (object 830710C3).
RWS_REGISTERCLASS_FN(cStarGame, cStarGame::MakePrototype, 0x2C0);

// retail 82B202F8: static initialiser registering the class's spawn function with the GOM (object 830710D8).
GOM_REGISTER_SPAWNABLE(cStarGame);

// retail 82B20240: cStarGame inherits cGameManager (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cStarGame_cGameManager(*cStarGame::StaticCreateClass(), *cGameManager::StaticCreateClass());

// retail 82387AD8 (no .pdata)
const Fun_Runtime::cClass& cStarGame::RetClass() const
{
    return *g_pClass_cStarGame;
}

// retail 82387AE8 (no .pdata)
bool cStarGame::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cStarGame->IsA(testClass);
}

// retail 82387BD8 (no .pdata)
const char* cStarGame::RetName() const
{
    return "cStarGame";
}

RWS::CEventId iMsgStarPicked; // retail 830710C4

cStarGame::cStarGame(const RWS::CAttributePacket& attr) // retail 8238CB78
    : cGameManager(attr)
{
    iMsgStarPicked.Register("iMsgStarPicked", "Int32 *");
    LinkMsg(iMsgStarPicked, 0x8000);
    iMsgPlayerDied.Register("iMsgPlayerDied", "Int32 *");
    LinkMsg(iMsgPlayerDied, 0x8000);
}

// retail 8238CC68 (scalar deleting destructor): unlinks the two messages the constructor links.
cStarGame::~cStarGame()
{
    UnLinkMsg(iMsgStarPicked);
    iMsgStarPicked.~CEventId();
    UnLinkMsg(iMsgPlayerDied);
    iMsgPlayerDied.~CEventId();
}

// retail 8238CD98 (vtable +0x138; identical body in cSphereGame, folded by the linker)
void cStarGame::Virtual_138(cNonGameBase* pObject)
{
    cEventHandlerSlotView* pHandler = reinterpret_cast<cEventHandlerSlotView*>(reinterpret_cast<char*>(pObject) + 0x18);
    if (pHandler->Virtual_08())
    {
        int nUniqueID = pHandler->RetUniqueID();
        RWS::CMsg msg(iMsgPlayerDied, 0);
        msg.pData = &nUniqueID;
        msg.nDataSize = 4;
        msg.bSendNetworked = 1;
        msg.nNetCommID = 0;
        RWS::SendMsg(msg);
    }
}

extern Fun_Runtime::cClass* g_pClass_cCharacter; // retail 82E523F0 (cCharacter.cpp)

// retail 8238CD30 (CEventHandler slot +0x14)
void cStarGame::HandleEvents(RWS::CMsg& msg)
{
    cGameManager::HandleEvents(msg);
    if (msg.Id == iMsgStarPicked.pEventId || msg.Id == iMsgPlayerDied.pEventId)
    {
        GOM::FindObjectByUniqueID(*static_cast<int*>(msg.pData), *g_pClass_cCharacter);
    }
}

// retail 82387BE8 (no .pdata): constructs the object in place; null when no memory was given. The prototype goes
// to the attribute-packet constructor (8238CB78) in the second argument.
cNonGameBase* cStarGame::SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem)
{
    if (pMem)
        return new (pMem) cStarGame(*(const RWS::CAttributePacket*)pProto);
    return 0;
}

extern void sub_8238CC68(void* pThis, unsigned nFlags); // retail 8238CC68 (cStarGame scalar deleting destructor)

// retail 82390B20 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cStarGame_Slot0_82390B20(char* pThis, unsigned nFlags)
{
    sub_8238CC68(pThis - 0x18, nFlags);
}

// retail 82390BB0 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void cStarGame_Slot0_82390BB0(char* pThis, unsigned nFlags)
{
    sub_8238CC68(pThis - 0x20, nFlags);
}

// retail 82390BC0 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void cStarGame_Slot0_82390BC0(char* pThis, unsigned nFlags)
{
    sub_8238CC68(pThis - 0x40, nFlags);
}

// retail 82390C18 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x100) tail-calling the scalar deleting destructor
void cStarGame_Slot0_82390C18(char* pThis, unsigned nFlags)
{
    sub_8238CC68(pThis - 0x100, nFlags);
}

// retail 82390CA8 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cStarGame::IsA
bool cStarGame_IsA_82390CA8(char* pThis, const Fun_Runtime::cClass& testClass)
{
    return reinterpret_cast<const cStarGame*>(pThis - 0xCC)->cStarGame::IsA(testClass);
}

// retail 82390CB8 (PROVISIONAL name): secondary vtable - this-adjusting thunk (-0xCC) tail-calling cStarGame::RetClass
const Fun_Runtime::cClass& cStarGame_RetClass_82390CB8(char* pThis)
{
    return reinterpret_cast<const cStarGame*>(pThis - 0xCC)->cStarGame::RetClass();
}
