// z:\rtw\depts\prog\libraries\shared\activitymanager\cactivitymanager.cpp (part)
#include "activitymanager/cActivityManager.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cManagerBase.h"
#include "gameobjectmanager/cSpawner.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "fundamental/Matrix.h"
#include "fundamental/Memory.h"
#include "fundamental/cRandGen.h"
#include "commandprocessor/cCommandProcessor.h"
#include "commandprocessor/cConsoleCommand.h"

extern void** sub_821CFDC0(void* pResult, void* pList, void* pNode); // retail 821CFDC0 (std::list erase), declared only

// retail 821313B0 - PROVISIONAL name: true when any entry of the manager's +0x108 list has a +0x14 link whose object
// (link - 8) answers slot 1 with the same value as the argument's +0x18 sub-object.
int sub_821313B0(void* pUnused, char* pObject)
{
    using Activity::cActivityManager;
    char* pMgr = (char*)&cActivityManager::RetActivityManager();
    int* pNode = **(int***)(pMgr + 0x108);
    for (;;)
    {
        pMgr = (char*)&cActivityManager::RetActivityManager();
        if (*(int**)(pMgr + 0x108) == pNode)
            break;
        int nLink = pNode[5];
        if (nLink != 0 && nLink != 0x20)
        {
            void* pSubA = pObject + 0x18;
            int nA = ((int (*)(void*))(*(void***)pSubA)[1])(pSubA);
            void* pSubB = (void*)(nLink - 8);
            int nB = ((int (*)(void*))(*(void***)pSubB)[1])(pSubB);
            if (nB == nA)
                return 1;
        }
        pNode = (int*)*pNode;
    }
    return 0;
}

extern cRandGen g_RandGen_82DE6D34;             // retail 82DE6D34
extern void* sub_82391F58(void* pGOM, void* pSpawner); // retail 82391F58 (GOM::cGameObjectManager::Spawn)
extern void* g_pUnknown82DE267C;                 // retail 82DE267C (game object manager)
extern float g_f8206F3D4;                        // retail 8206F3D4

// retail 82133268 - PROVISIONAL name: if nothing is spawned yet (+0x34) and a prototype is set (+0x30), builds a 4x4
// matrix from the quaternion at +0x20 and the position at +0x10 (VMX in retail), fills a spawn request and spawns it,
// storing the result at +0x34. Returns the spawned object.
void* sub_82133268(void* pObj, int nArg)
{
    char* p = (char*)pObj;
    if (*(void**)(p + 0x34) == 0 && *(void**)(p + 0x30) != 0)
    {
        float* q = (float*)(p + 0x20);
        float x = q[0], y = q[1], z = q[2], w = q[3];
        float m[16];
        m[0] = 1.0f - 2.0f * (y * y + z * z);
        m[1] = 2.0f * (x * y + z * w);
        m[2] = 2.0f * (x * z - y * w);
        m[3] = 0.0f;
        m[4] = 2.0f * (x * y - z * w);
        m[5] = 1.0f - 2.0f * (x * x + z * z);
        m[6] = 2.0f * (y * z + x * w);
        m[7] = 0.0f;
        m[8] = 2.0f * (x * z + y * w);
        m[9] = 2.0f * (y * z - x * w);
        m[10] = 1.0f - 2.0f * (x * x + y * y);
        m[11] = 0.0f;
        float* pos = (float*)(p + 0x10);
        m[12] = pos[0];
        m[13] = pos[1];
        m[14] = pos[2];
        m[15] = pos[3];
        struct { int a; void* proto; float* mtx; int b; int c; int d; float f; char e0; char e1; } req;
        req.a = 0;
        req.proto = *(void**)(p + 0x30);
        req.mtx = m;
        req.b = 0;
        req.c = *(unsigned char*)(p + 0x42);
        req.d = nArg;
        req.f = (float)*(unsigned char*)(p + 0x43) * g_f8206F3D4;
        req.e0 = 0;
        req.e1 = 0;
        void* pNew = sub_82391F58(g_pUnknown82DE267C, &req);
        if (pNew)
            *(void**)(p + 0x34) = pNew;
    }
    return *(void**)(p + 0x34);
}

// retail 82133510 - PROVISIONAL name: gated by flags at +0x41 (bits 6 and 7 both set => nothing), then a 1-in-N random
// roll (N = ((flags >> 1) & 7) + 1); on success, when flag bit 0 is set, creates the object from +0x38 and notifies it
// through virtual 0x4C.
void* sub_82133510(char* p)
{
    unsigned char nFlags = *(unsigned char*)(p + 0x41);
    if ((nFlags & 0x40) == 0 || (nFlags & 0x80) == 0)
    {
        unsigned int nOdds = ((nFlags >> 1) & 7) + 1;
        if (nOdds != 1 && g_RandGen_82DE6D34.Rand(nOdds) != 0)
            return 0;
        if ((*(unsigned char*)(p + 0x41) & 1) == 0)
            return 0;
        void** pResult = (void**)sub_82133268(p, *(int*)(p + 0x38));
        if (pResult)
            ((void (*)(void*, void*))(*(void***)pResult)[0x4C / 4])(pResult, p);
        return pResult;
    }
    return 0;
}

extern void sub_825B9078(void* pObj, int nArg); // retail 825B9078, declared only
extern void sub_825B90F8(void* pObj, int nArg); // retail 825B90F8, declared only
extern Fun_Runtime::cClass* g_pClass_cProp;      // retail 830A771C (cProp.cpp)

// retail 82134620 - PROVISIONAL name: spawns via 82133510 and, when the result is a cProp, installs the two objects held
// at +0x50/+0x54 into its slots (+0x6D4 + 4*i), activating each (and re-activating when the prop's +0x190 equals
// +0x198 * +0x194).
void* sub_82134620(char* p)
{
    char* pProp = (char*)sub_82133510(p);
    if (pProp != 0)
    {
        void* pSub = pProp + 0x34;
        if (((char (*)(void*, int))(*(void***)pSub)[1])(pSub, (int)g_pClass_cProp) != 0)
        {
            for (unsigned int i = 0; (int)i < 2; i++)
            {
                void* pItem = *(void**)(p + 0x50 + i * 4);
                if (pItem != 0)
                {
                    int nOff = ((i & 0xFF) + 0x1B5) * 4;
                    *(void**)(pProp + nOff) = pItem;
                    sub_825B9078(pItem, 1);
                    if (*(float*)(pProp + 400) == *(float*)(pProp + 0x198) * *(float*)(pProp + 0x194))
                        sub_825B90F8(*(void**)(pProp + nOff), 1);
                }
            }
        }
    }
    return pProp;
}

extern Fun_Runtime::cClass* g_pClass_cTrafficLight; // retail 830A7A7C (cTrafficLight.cpp)
extern void** g_ppUnknownBegin_82DF3D7C;                // retail 82DF3D7C (begin of an array of listener pointers)
extern void** g_ppUnknownEnd_82DF3D80;                  // retail 82DF3D80 (end of the same array)
extern void sub_821CE150(void* pListener, long long nValue); // retail 821CE150, declared only

// retail 821341D0 - PROVISIONAL name: spawns via 82134620 and, when the result is a cTrafficLight, copies the 8 bytes at
// +0x60 into its +0x840, mirrors +0x848 into +0x84C, and notifies every registered listener with the same value.
void sub_821341D0(char* p)
{
    char* pLight = (char*)sub_82134620(p);
    if (pLight != 0)
    {
        void* pSub = pLight + 0x34;
        if (((char (*)(void*, int))(*(void***)pSub)[1])(pSub, (int)g_pClass_cTrafficLight) != 0)
        {
            *(long long*)(pLight + 0x840) = *(long long*)(p + 0x60);
            *(int*)(pLight + 0x84C) = *(int*)(pLight + 0x848);
            void** pEnd = g_ppUnknownEnd_82DF3D80;
            long long nValue = *(long long*)(p + 0x60);
            for (void** pIt = g_ppUnknownBegin_82DF3D7C; pEnd != pIt; pIt++)
                sub_821CE150(*pIt, nValue);
        }
    }
}

// retail 82137270 - PROVISIONAL name: releases a 0x58 x 0x58 table of 8-byte entries (pointer array at +0, count byte at
// +4): every non-null element is deleted through virtual 8 (arg 1), then the array itself is freed; finally the
// trailing fields at +0xF200..+0xF210 are cleared.
void sub_82137270(char* pThis)
{
    for (unsigned int i = 0; i < 0x58; i = (i + 1) & 0xFF)
    {
        for (unsigned int j = 0; j < 0x58; j = (j + 1) & 0xFF)
        {
            char* pEntry = pThis + (i * 0x58 + j) * 8;
            if (*(unsigned char*)(pEntry + 4) != 0)
            {
                void** pIt = *(void***)pEntry;
                void** pEnd = pIt + *(unsigned char*)(pEntry + 4);
                for (; pIt != pEnd; pIt++)
                {
                    void** pObj = (void**)*pIt;
                    if (pObj)
                    {
                        ((void (*)(void*, int))(*(void***)pObj)[8 / 4])(pObj, 1);
                        *pIt = 0;
                    }
                }
                if (*(void**)pEntry)
                {
                    Fun_Runtime::cMemoryBlock block(*(void**)pEntry, Fun_Runtime::eMemCtorType_None);
                    block.Deallocate();
                }
                *(void**)pEntry = 0;
                *(unsigned char*)(pEntry + 4) = 0;
            }
        }
    }
    *(int*)(pThis + 0xF200) = 0;
    *(int*)(pThis + 0xF204) = 0;
    *(int*)(pThis + 0xF208) = 0;
    *(int*)(pThis + 0xF20C) = 0;
    *(short*)(pThis + 0xF210) = 0;
}

// retail 82137B68 - PROVISIONAL name: erase from the +4 list every node whose +0x14 is zero
void sub_82137B68(void* pSlot)
{
    char* p = (char*)pSlot;
    char* pNode = **(char***)(p + 8);
    while (pNode != *(char**)(p + 8))
    {
        if (*(int*)(pNode + 0x14) == 0)
        {
            char* pErase = pNode;
            pNode = *(char**)pNode;
            void* pResult;
            sub_821CFDC0(&pResult, p + 4, pErase);
        }
        else
            pNode = *(char**)pNode;
    }
}
void ClearFlag8C(int p);               // retail 82137C10

// retail 82131198: the factory for the prototype's class builds the object, which then gets streaming priorities.
void Activity::cActivityManager::Unknown82131198(GOM::cSpawner& spawner)
{
    if (spawner.m_pPrototype != 0)
    {
        int nFactory = GOM::g_pGameObjectManager->RetFactoryIndex(*spawner.m_pPrototype->m_pClass);
        GOM::g_pGameObjectManager->m_Factories[nFactory]->Virtual_2C(spawner);
    }

    cNonGameBase* pObject = spawner.m_pObject;
    if (pObject != 0 && m_bUnknown509)
    {
        float fRenderPriority;
        float fPriority;
        Unknown821348D8(pObject, &fRenderPriority, &fPriority);

        spawner.m_pObject->m_fUnknownE4 = fPriority;
        GOM::cObjectPrototype* pPrototype = spawner.m_pObject->m_pPrototype;
        if (pPrototype != 0 && !(pPrototype->m_fStreamingPriority - fPriority >= 0.0f))
            pPrototype->m_fStreamingPriority = fPriority;

        spawner.m_pObject->m_fUnknownE8 = fRenderPriority;
        pPrototype = spawner.m_pObject->m_pPrototype;
        if (pPrototype != 0 && !(pPrototype->m_fRenderStreamingPriority - fRenderPriority >= 0.0f))
            pPrototype->m_fRenderStreamingPriority = fRenderPriority;
    }
}

// retail 821323C0: of the live objects of cls's spawnable base whose m_UnknownE0 is zero, the one with the lowest
// Virtual_D4 value. ORIGINAL BUG: the object list is used without a null check.
cNonGameBase* Activity::cActivityManager::Unknown821323C0(const Fun_Runtime::cClass& cls)
{
    ::cNonGameBase* pVictim = 0;
    const Fun_Runtime::cClass* pBase = GOM::g_pGameObjectManager->SpawnableBaseClassOf(cls);
    cManagerBase::tObjectList* pObjects =
        GOM::g_pGameObjectManager->RetObjectList(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass);
    for (cManagerBase::tObjectList::iterator it = pObjects->begin(); it != pObjects->end(); ++it)
    {
        ::cNonGameBase* pObject = *it;
        if (pObject->m_UnknownE0 == 0 && (pVictim == 0 || !(pObject->Virtual_D4() > pVictim->Virtual_D4())))
            pVictim = pObject;
    }
    return pVictim;
}

// retail 821348D8 (PROVISIONAL name): the streaming priorities of an object: its position (the +0x20 sub-object's vslot 0xC
// when its vslot 0xB0 answers true, otherwise zero) feeds Unknown821349D8 together with the object's m_UnknownE0.
void Activity::Unknown821348D8(::cNonGameBase* pObject, float* pRenderPriority, float* pPriority)
{
    Fun_Runtime::Vec3 vPosition = g_vZero8306F480;
    typedef unsigned char (*tSlotB0)(::cNonGameBase*);
    if ((*reinterpret_cast<tSlotB0**>(pObject))[0xB0 / 4](pObject))
    {
        void* pSub = reinterpret_cast<char*>(pObject) + 0x20;
        typedef Fun_Runtime::Vec3 (*tSlotC)(void*);
        vPosition = (*reinterpret_cast<tSlotC**>(pSub))[0xC / 4](pSub);
    }
    Unknown821349D8(vPosition, pObject->m_UnknownE0, pRenderPriority, pPriority);
}

// retail 82134978: the streaming priority of what the spawner would build. ORIGINAL BUG: m_pLocation is used without
// a null check.
float GOM::cSpawner::Unknown82134978()
{
    float fPriority = 0.0f;
    float fRenderPriority;
    Fun_Runtime::Vec3 vPosition = m_pLocation->GetPos();
    Activity::Unknown821349D8(vPosition, m_nUnknown10, &fRenderPriority, &fPriority);
    return fPriority;
}

extern float g_f82071A84_Far;   // retail 82071A84 (start value for the nearest-distance search)
extern float g_f82074648_Scale; // retail 82074648
extern float g_f82074644_Third; // retail 82074644
extern float g_f82BAAC30_One;   // retail 82BAAC30
extern float g_f8207047C_Half;  // retail 8207047C
extern char* g_pPlayer1_82DE3F3C; // retail 82DE3F3C (first local player object, link at +0x124)
extern char* g_pPlayer2_82DE3F40; // retail 82DE3F40 (second local player object)

// retail 821349D8 (PROVISIONAL name): the streaming priorities of a position: squared distance to the nearest local player
// (player two is only considered when player one exists), mapped through a linear falloff, combined with an importance term.
void Activity::Unknown821349D8(const Fun_Runtime::Vec3& vPosition, int nImportance, float* pRenderPriority, float* pPriority)
{
    const float* pV = reinterpret_cast<const float*>(&vPosition);
    float fNearest = g_f82071A84_Far;
    float fFirst = fNearest;
    if (g_pPlayer1_82DE3F3C != 0)
    {
        char* pLink = *reinterpret_cast<char**>(g_pPlayer1_82DE3F3C + 0x124);
        const float* pP = reinterpret_cast<const float*>((pLink != 0 ? pLink - 0x20 : 0) + 0x140);
        float dx = pV[0] - pP[0], dy = pV[1] - pP[1], dz = pV[2] - pP[2];
        fFirst = dx * dx + dy * dy + dz * dz;
        fNearest = fFirst;
        if (g_pPlayer2_82DE3F40 != 0)
        {
            char* pLink2 = *reinterpret_cast<char**>(g_pPlayer2_82DE3F40 + 0x124);
            const float* pQ = reinterpret_cast<const float*>((pLink2 != 0 ? pLink2 - 0x20 : 0) + 0x140);
            float ex = pV[0] - pQ[0], ey = pV[1] - pQ[1], ez = pV[2] - pQ[2];
            float fSecond = ex * ex + ey * ey + ez * ez;
            if (fSecond - fNearest < 0.0f)
                fNearest = fSecond;
        }
    }
    float fA = g_f82BAAC30_One - fNearest * g_f82074648_Scale;
    float fB = g_f82BAAC30_One - fFirst * g_f82074648_Scale;
    if (!(fA >= 0.0f)) fA = 0.0f;
    if (!(fB >= 0.0f)) fB = 0.0f;
    *pRenderPriority = fB;
    *pPriority = (g_f82BAAC30_One - (float)nImportance * g_f82074644_Third + fA) * g_f8207047C_Half;
}

extern Fun_Runtime::cClass* g_pClass_cAiPlayer; // retail 82DEC6BC (cAiPlayer.cpp)
extern "C" double cos(double);
extern "C" double sin(double);
extern float g_f8206F3B4_Step;  // retail 8206F3B4
extern float g_f82BAAC48_Limit; // retail 82BAAC48
extern float g_af82BAAC1C[];    // retail 82BAAC1C

// retail 82139178 (PROVISIONAL name sub_): leftover debug pass. Queries the position of every cAiPlayer (result unused), then for each of
// the manager's slot controllers (array at manager+0x260, byte count at +0x268) calls vslot 5 and burns a cos/sin loop whose results are unused.
void sub_82139178()
{
    cManagerBase::tObjectList* pList = GOM::g_pGameObjectManager->RetObjectList(*g_pClass_cAiPlayer);
    for (cManagerBase::tObjectList::iterator it = pList->begin(); it != pList->end(); ++it)
    {
        char aResult[0x40];
        void* pSub = reinterpret_cast<char*>(*it) + 0x20;
        typedef void (*tSlotC)(void*, void*);
        (*reinterpret_cast<tSlotC**>(pSub))[0xC / 4](aResult, pSub);
    }
    if (Activity::cActivityManager::ms_pActivityManager == 0)
        Activity::cActivityManager::ActivityManagerMissing();
    char* pBase = reinterpret_cast<char*>(Activity::cActivityManager::ms_pActivityManager) + 0x120;
    void** pCur = reinterpret_cast<void**>(pBase + 0x140);
    void** pEnd = reinterpret_cast<void**>(pBase + (*reinterpret_cast<unsigned char*>(pBase + 0x148) + 0x50) * 4);
    for (; pCur != pEnd; ++pCur)
    {
        typedef void (*tSlot5)(void*);
        (*reinterpret_cast<tSlot5**>(*pCur))[0x14 / 4](*pCur);
        float fAngle = g_af82BAAC1C[4];
        float fStep = g_f82BAAC48_Limit * g_f8206F3B4_Step;
        volatile double dSink;
        while (fAngle < g_f82BAAC48_Limit)
        {
            dSink = cos(fAngle);
            dSink = sin(fAngle);
            fAngle += fStep;
            dSink = cos(fAngle);
            dSink = sin(fAngle);
        }
    }
}

// retail 82138170: sets one slot's maximum and drops the objects above it.
#pragma inline_depth(0)
void Activity::cPersistenceSlots::SetMaximum(unsigned int nMaximum, int nSlot)
{
    sSlot* pSlot = &m_aSlots[nSlot];
    sub_82137B68(pSlot);
    int nExcess = pSlot->m_nCount - (int)nMaximum;
    pSlot->m_nMaximum = nMaximum;
    if (nExcess > 0)
    {
        unsigned int nRemaining = nExcess;
        do
        {
            ClearFlag8C((int)pSlot);
        } while (--nRemaining != 0);
    }
}
#pragma inline_depth()

// retail 821300D0: forgets a held object.
void Activity::cPersistenceController::RemovePersistingObject(cNonGameBase* pObject)
{
    std::map<int, cNonGameBase*>::iterator it = m_Objects.find((int)pObject->RetUniqueID());
    if (it != m_Objects.end())
        m_Objects.erase(it);
}

extern void* sub_821309C0(void* pThis);  // retail 821309C0: cActivityManager constructor (declared only)
extern void Activity_RegisterConsoleCommands_82138FC8(char* p);   // retail 82138FC8, defined below; run on the member at +0x2914

Activity::cActivityManager* Activity::cActivityManager::ms_pActivityManager; // retail 82DE2338

// retail 821324A8: despite the header's name this builds the manager (callers test ms_pActivityManager first).
void Activity::cActivityManager::ActivityManagerMissing()
{
    void* pMem = new((eMemType)3, "z:\\rtw\\depts\\prog\\libraries\\shared\\activitymanager\\cActivityManager.cpp", 0x391) char[0x2CC0];
    cActivityManager* pManager = 0;
    if (pMem)
        pManager = (cActivityManager*)sub_821309C0(pMem);
    ms_pActivityManager = pManager;
    Activity_RegisterConsoleCommands_82138FC8((char*)pManager + 0x2914);
    char aBuffer[16];
    typedef void (*tSlot40)(void*, cActivityManager*);
    ((tSlot40)(*(void***)pManager)[0x40 / 4])(aBuffer, pManager);
}

extern int sub_8213A2F8(void* pList, int nCount);             // retail 8213A2F8: allocates a list sentinel node
extern void sub_82138170(void* pSet, unsigned int nMaximum, int nSlot); // retail 82138170 (cPersistenceSlots::SetMaximum)
extern char Vtbl_82074DB4[];                                  // retail 82074DB4
extern char Vtbl_82074DA8[];                                  // retail 82074DA8
extern char Vtbl_82074DA4[];                                  // retail 82074DA4

extern float g_f820709BC; // retail 820709BC
// retail 821381E8 - PROVISIONAL name: constructs one persistence set (vtable 82074DA8): two list slots of 0x14 bytes each
// (vtable 82074DA4, a sentinel node from 8213A2F8) and a default float at +0x2C. The name the caller passes is ignored.
void cActivityManager_PersistenceSetCtor_821381E8(void* pSetRaw, const wchar_t* pName)
{
    char* pSet = (char*)pSetRaw;
    *(char**)pSet = Vtbl_82074DA8;
    char* pSlot = pSet + 4;
    int* pNodeField = (int*)(pSet + 0x10);
    for (int i = 1; i >= 0; i--)
    {
        *(char**)pSlot = Vtbl_82074DA4;
        int pNode = sub_8213A2F8(pNodeField - 2, 1);
        if (pNode != 0)
            *(int*)pNode = pNode;
        if ((int*)(pNode + 4) != 0)
            *(int*)(pNode + 4) = pNode;
        pNodeField[-1] = pNode;
        pNodeField[0] = 0;
        pSlot += 0x14;
        pNodeField[1] = 0;
        pNodeField += 5;
    }
    *(float*)(pSet + 0x2C) = g_f820709BC;
}

// retail 821379C0 - PROVISIONAL name: persistence slot clean-up: clears the byte at +0xAC of every linked object (link - 0x20) in
// the slot's list, then clears the list (821398F8).
extern void sub_821398F8(void* pList); // retail 821398F8 (std::list::clear)
void sub_821379C0(void* pSlot)
{
    int* pHead = *(int**)((char*)pSlot + 8);
    for (int* pNode = (int*)*pHead; pHead != pNode; pNode = (int*)*pNode)
    {
        int nLink = pNode[5];
        if (nLink != 0 && nLink != 0x20)
            *(char*)(nLink - 0x20 + 0xAC) = 0;
    }
    sub_821398F8((char*)pSlot + 4);
}
extern void sub_8253EFC8(void* pList); // retail 8253EFC8 (std::list<...>::clear)
extern char Vtbl_820A1B44[];            // retail 820A1B44
// retail 821380C0 - PROVISIONAL name: persistence set destructor body: runs the slot clean-up over the three slots, then
// clears and frees both list slots (reverse order) and resets the vtable to the base 820A1B44.
void cActivityManager_PersistenceSetDtor_821380C0(char* pThis)
{
    char* pSlot = pThis + 4;
    char* pEnd = pSlot + 0x28;
    *(char**)pThis = Vtbl_82074DA8;
    while (pSlot != pEnd)
    {
        sub_821379C0(pSlot);
        pSlot += 0x14;
    }
    char* pField = pThis + 0x2C + 8;
    char* pObj = pThis + 0x2C - 0x14;
    for (int i = 1; i >= 0; i--)
    {
        pField -= 0x14;
        *(char**)pObj = Vtbl_82074DA4;
        sub_8253EFC8(pField - 4);
        void* pNode = *(void**)pField;
        if (pNode)
        {
            Fun_Runtime::cMemoryBlock block(pNode, Fun_Runtime::eMemCtorType_ArrayNew);
            block.Deallocate();
        }
        *(void**)pField = 0;
        pObj -= 0x14;
    }
    *(char**)pThis = Vtbl_820A1B44;
}

// retail 82137D60 - PROVISIONAL name: constructs the persistence settings block (sPersistenceSettings): the "Vehicle" and
// "SpecialVehicle" sets plus a third set built in place from two list slots, then sets the default maxima
char* cActivityManager_PersistenceSettingsCtor_82137D60(char* pThis)
{
    *(char**)pThis = Vtbl_82074DB4;
    char* pSet0 = pThis + 4;
    cActivityManager_PersistenceSetCtor_821381E8(pSet0, L"Vehicle");
    char* pSet1 = pThis + 0x34;
    cActivityManager_PersistenceSetCtor_821381E8(pSet1, L"SpecialVehicle");
    char* pSet2 = pThis + 0x64;
    *(char**)pSet2 = Vtbl_82074DA8;
    char* pSlot = pThis + 0x68;
    int* pNodeField = (int*)(pThis + 0x74);
    for (int i = 1; i >= 0; i--)
    {
        *(char**)pSlot = Vtbl_82074DA4;
        int pNode = sub_8213A2F8(pNodeField - 2, 1);
        if (pNode != 0)
            *(int*)pNode = pNode;
        if ((int*)(pNode + 4) != 0)
            *(int*)(pNode + 4) = pNode;
        pNodeField[-1] = pNode;
        pNodeField[0] = 0;
        pSlot += 0x14;
        pNodeField[1] = 0;
        pNodeField += 5;
    }
    *(float*)(pThis + 0x90) = 0.2f;
    sub_82138170(pSet0, 2, 0);
    sub_82138170(pSet0, 2, 1);
    sub_82138170(pSet1, 1, 0);
    sub_82138170(pSet1, 0, 1);
    sub_82138170(pSet2, 0xF, 0);
    sub_82138170(pSet2, 0xF, 1);
    return pThis;
}

// ---- debug console command registration (retail 82138FC8; run on the member at cActivityManager+0x2914 by the manager constructor path) ----
extern void sub_82321728(void* pMgr, const void* pName, void* pCallback, int a, const void* pHelp, const void* pArgs, int b, int c); // Cmd::cConsoleCommand::Add
extern void sub_821303E8(void* pMgr, const void* pName, const void* pHelp, const void* pArgs, int a); // retail 821303E8, declared only (registers the enable%s/disable%s command pair)
extern char Glob_82074AA8[], Glob_82074A74[], Glob_82074420[], Glob_82074AF4[], Glob_82074AC4[];
extern char Glob_82074B40[], Glob_82074B0C[], Glob_82074B58[], Glob_82065E90[], Glob_82074B70[];
extern char Glob_82074B94[], Glob_82074BA8[], Glob_82074BBC[], Glob_82074BCC[];
extern void sub_82138728();
extern void sub_821388E8();
extern void sub_82138828();
extern void sub_82138A30();
extern void sub_82138AA0();
extern void sub_82299000(...); // retail 82299000 SaveGameSpew: stripped debug-log stub (blr); args vary by caller

// PROVISIONAL name: registers the Activity debug console commands (nonphy_target, nonphy_type, nonphy_uid, stresstest, activity_testtype, avoffset, avsetrad, avtest, spawnpoints) on the object p
void Activity_RegisterConsoleCommands_82138FC8(char* p)
{
    sub_82321728(p + 0x04, Glob_82074AA8, (void*)sub_82138728, (int)p, Glob_82074A74, Glob_82074420, 0, 0);
    sub_82321728(p + 0x24, Glob_82074AF4, (void*)sub_821388E8, (int)p, Glob_82074AC4, Glob_82074420, 0, 0);
    sub_82321728(p + 0x44, Glob_82074B40, (void*)sub_82138828, (int)p, Glob_82074B0C, Glob_82074420, 0, 0);
    sub_82321728(p + 0x64, Glob_82074B58, (void*)sub_82299000, (int)p, Glob_82065E90, Glob_82074420, 0, 0);
    sub_82321728(p + 0x84, Glob_82074B70, (void*)sub_82299000, (int)p, Glob_82065E90, Glob_82074420, 0, 0);
    sub_82321728(p + 0x164, Glob_82074B94, (void*)sub_82138A30, (int)p, Glob_82065E90, Glob_82074420, 0, 0);
    sub_82321728(p + 0x144, Glob_82074BA8, (void*)sub_82138AA0, (int)p, Glob_82065E90, Glob_82074420, 0, 0);
    sub_82321728(p + 0x184, Glob_82074BBC, (void*)sub_82299000, (int)p, Glob_82065E90, Glob_82074420, 0, 0);
    sub_821303E8(p + 0x204, Glob_82074BCC, Glob_82065E90, Glob_82074420, 0);
}

extern void sub_82130F60(void* pCommandPair); // retail 82130F60 (enable%s/disable%s pair teardown), declared only

// retail 821309C0 - PROVISIONAL name: cActivityManager constructor (raw-offset pass; the class layout is not modelled)
extern void sub_823989F8(void* pThis);                        // retail 823989F8 (cNonGameBase::cNonGameBase)
extern void sub_82139D20(void* pThis);                        // retail 82139D20
namespace Activity { extern void sub_82134BB0(void* pThisRaw); }   // retail 82134BB0 (defined below in namespace Activity)
extern void sub_82138B78(void* pThis);                        // retail 82138B78
extern double sub_82AB5FD0(double dValue);                    // retail 82AB5FD0
extern char Vtbl_82074DD0[];                                  // retail 82074DD0
extern char Vtbl_82074ED4[];                                  // retail 82074ED4
extern char Vtbl_82074EEC[];                                  // retail 82074EEC
extern char Vtbl_820A15F4[];                                  // retail 820A15F4
extern char Vtbl_82074F04[];                                  // retail 82074F04
extern char Vtbl_82074F1C[];                                  // retail 82074F1C
extern char Vtbl_820A1B44[];                                  // retail 820A1B44
extern char Vtbl_82074D6C[];                                  // retail 82074D6C
extern char Vtbl_8207B734[];                                  // retail 8207B734
extern float g_f82BAAC08;                                     // retail 82BAAC08
extern char* g_p82DE2340;                                     // retail 82DE2340 (PROVISIONAL name): 0x58-entry table of 0x2C0-byte records
void* sub_821309C0(void* pThis)
{
    char* p = (char*)pThis;
    sub_823989F8(p);
    *(char**)(p + 0x100) = Vtbl_820A1B44;
    *(char**)(p + 0x00) = Vtbl_82074DD0;
    *(char**)(p + 0x18) = Vtbl_82074ED4;
    *(char**)(p + 0x20) = Vtbl_82074EEC;
    *(char**)(p + 0x34) = Vtbl_820A15F4;
    *(char**)(p + 0x40) = Vtbl_82074F04;
    *(char**)(p + 0x100) = Vtbl_82074F1C;
    sub_82139D20(p + 0x104);

    // list sentinel node
    int* pNode = (int*)sub_8213A2F8(p + 0x111, 1);
    pNode[0] = 0;
    pNode[1] = 0;
    pNode[2] = 0;
    ((char*)pNode)[0x15] = 0;
    ((char*)pNode)[0x14] = 1;
    *(int**)(p + 0x114) = pNode;
    ((char*)pNode)[0x15] = 1;
    (*(int**)(p + 0x114))[1] = (int)*(int**)(p + 0x114);
    (*(int**)(p + 0x114))[0] = (int)*(int**)(p + 0x114);
    (*(int**)(p + 0x114))[2] = (int)*(int**)(p + 0x114);
    *(int*)(p + 0x118) = 0;

    // two 0xA0-byte records at +0x120
    char* pRec = p + 0x120;
    for (int i = 1; i >= 0; i--)
    {
        Activity::sub_82134BB0(pRec);
        *(char**)pRec = Vtbl_82074D6C;
        pRec += 0xA0;
    }
    *(char*)(p + 0x268) = 0;
    *(char*)(p + 0x269) = 0;
    for (int i = 0; i < 2; i++)
        *(int*)(p + 0x134 + i * 0xA0) = i;

    cActivityManager_PersistenceSettingsCtor_82137D60(p + 0x270);

    *(int*)(p + 0x304) = 0;
    int* pSlot = (int*)(p + 0x308);
    for (int i = 0x1F; i >= 0; i--)
    {
        pSlot[3] = 0;
        *(char**)pSlot = Vtbl_8207B734;
        pSlot += 4;
    }
    *(char*)(p + 0x508) = 0;
    *(char*)(p + 0x509) = 0;
    int* pEntry = (int*)(p + 0x50C);
    for (int i = 0xFF; i >= 0; i--)
    {
        pEntry[3] = 0;
        *(char**)pEntry = Vtbl_8207B734;
        pEntry[7] = 0;
        pEntry[4] = (int)Vtbl_8207B734;
        pEntry += 8;
    }
    *(char*)(p + 0x290E) = 0;
    *(int*)(p + 0x2910) = 0;
    sub_82138B78(p + 0x2914);
    *(int*)(p + 0x304) = *(int*)(p + 0x114);

    char* pTable = new((eMemType)3, "z:\\rtw\\depts\\prog\\libraries\\shared\\activitymanager\\cActivityManager.cpp", 0x55) char[0xF21C];
    if (!pTable)
    {
        g_p82DE2340 = 0;
    }
    else
    {
        *(int*)(pTable + 0xF214) = 0x3CA3D70A;
        *(int*)(pTable + 0xF218) = 0x3CA3D70A;
        for (unsigned int n = 0; n < 0x58; n++)
            memset(pTable + n * 0x2C0, 0, 0x2C0);
        *(int*)(pTable + 0xF200) = 0;
        *(int*)(pTable + 0xF204) = 0;
        *(int*)(pTable + 0xF208) = 0;
        *(int*)(pTable + 0xF20C) = 0;
        *(short*)(pTable + 0xF210) = 0;
        double dResult = sub_82AB5FD0((double)(float)((double)g_f82BAAC08 * 0.019999999552965164));
        g_p82DE2340 = pTable;
        *(unsigned char*)(pTable + 0xF212) = (unsigned char)(long long)dResult;
    }

    int* pLink = (int*)(p + 0x250C);
    int* pRecord = (int*)(p + 0x50C);
    for (int i = 0; i < 0x100; i++)
    {
        *pLink++ = (int)pRecord;
        pRecord += 8;
    }
    *(short*)(p + 0x290C) = 0;
    return p;
}

namespace Activity
{
extern char Vtbl_82459DA8Ptr[]; // retail 82459DA8 vtable (0x820E5958 slot)
// retail 82130D18 - PROVISIONAL name: destructor body of a 0x20-byte record holding two weak-link nodes (at +0x00 and +0x10);
// each is unlinked from its list when linked (+0x0C), then its vtable is reset to the base (820E5958).
void sub_82130D18(void* pRecord)
{
    int* p = (int*)pRecord;
    p[4] = (int)Vtbl_8207B734;
    if (p[7] != 0)
    {
        *(int*)(p[6] + 4) = p[5];
        *(int*)(p[5] + 8) = p[6];
    }
    p[4] = (int)Vtbl_82459DA8Ptr;
    p[0] = (int)Vtbl_8207B734;
    if (p[3] != 0)
    {
        *(int*)(p[2] + 4) = p[1];
        *(int*)(p[1] + 8) = p[2];
    }
    p[0] = (int)Vtbl_82459DA8Ptr;
}
}

// retail 82130D90 PROVISIONAL name: unregisters the Activity console commands registered by
// Activity_RegisterConsoleCommands_82138FC8 (reverse order; the pair at +0x204 goes through 82130F60).
void Activity_UnregisterConsoleCommands_82130D90(char* p)
{
    static const int s_aBefore[] = { 0x388, 0x368, 0x348, 0x328 };
    static const int s_aAfter[] = { 0x1E4, 0x1C4, 0x1A4, 0x184, 0x164, 0x144, 0x124, 0x104, 0xE4, 0xC4, 0xA4, 0x84, 0x64, 0x44, 0x24, 0x04 };
    int i;
    for (i = 0; i < 4 && Cmd::g_pCommandProcessor; ++i)
        Cmd::g_pCommandProcessor->RemoveCommand((Cmd::cConsoleCommand*)(p + s_aBefore[i]));
    sub_82130F60(p + 0x204);
    for (i = 0; i < 16 && Cmd::g_pCommandProcessor; ++i)
        Cmd::g_pCommandProcessor->RemoveCommand((Cmd::cConsoleCommand*)(p + s_aAfter[i]));
}

namespace Activity
{
// retail 82130FD0 - PROVISIONAL name: cActivityManager destructor body (raw-offset pass)
// sub_82137270 is defined above (global scope, line ~173)
extern void Activity_UnregisterConsoleCommands_82130D90(void* pThis);
extern void sub_82130D18(void* pRecord);                      // retail 82130D18
extern void Linear_82137EF8(void* pSettings);                 // retail 82137EF8
extern void sub_82134D80(void* pRecord);                      // retail 82134D80 (defined below)
extern void ContainerClear_8244A670(void* pContainer);        // retail 8244A670
extern void sub_821398F8(void* pList);                        // retail 821398F8 (std::list::clear)
extern void sub_82398E60(void* pThis);                        // retail 82398E60 (cNonGameBase::~cNonGameBase)
extern char Vtbl_82459DA8Ptr[];                               // retail 82459DA8 vtable (0x820E5958 slot)
void sub_82130FD0(void* pThis)
{
    char* p = (char*)pThis;
    char* pTable = g_p82DE2340;
    *(char**)(p + 0x00) = Vtbl_82074DD0;
    *(char**)(p + 0x18) = Vtbl_82074ED4;
    *(char**)(p + 0x20) = Vtbl_82074EEC;
    *(char**)(p + 0x34) = Vtbl_820A15F4;
    *(char**)(p + 0x40) = Vtbl_82074F04;
    *(char**)(p + 0x100) = Vtbl_82074F1C;
    if (pTable != 0)
    {
        sub_82137270(pTable);
        ::operator delete(pTable);
        g_p82DE2340 = 0;
    }
    Activity_UnregisterConsoleCommands_82130D90(p + 0x2914);
    char* pEntry = p + 0x250C;
    for (int i = 0xFF; i >= 0; i--)
    {
        pEntry -= 0x20;
        sub_82130D18(pEntry);
    }
    int* pSlot = (int*)(p + 0x508);
    for (int i = 0x1F; i >= 0; i--)
    {
        int* pPrev = pSlot - 4;
        *(char**)pPrev = Vtbl_8207B734;
        if (pSlot[-1] != 0)
        {
            *(int*)(pSlot[-2] + 4) = pSlot[-3];
            *(int*)(pSlot[-3] + 8) = pSlot[-2];
        }
        *(char**)pPrev = Vtbl_82459DA8Ptr;
        pSlot = pPrev;
    }
    Linear_82137EF8(p + 0x270);
    char* pRec = p + 0x260;
    for (int i = 1; i >= 0; i--)
    {
        pRec -= 0xA0;
        *(char**)pRec = Vtbl_82074D6C;
        sub_82134D80(pRec);
    }
    ContainerClear_8244A670(p + 0x110);
    sub_821398F8(p + 0x104);
    if (*(char**)(p + 0x108) != 0)
        ::operator delete(*(char**)(p + 0x108));
    *(int*)(p + 0x108) = 0;
    *(char**)(p + 0x100) = Vtbl_820A1B44;
    sub_82398E60(p);
}

// retail 82131698 - PROVISIONAL name: ordering predicate over two list entries; an entry without a linked object (+0x1C / +0xC
// null, or +0xC == 0x20) sorts last, otherwise the linked objects' vslot 0xD4 floats are compared (a < b)
bool sub_82131698(char* pA, char* pB)
{
    typedef float (*tGetKey)(void*);
    int nLinkA = *(int*)(pA + 0xC);
    if (*(int*)(pA + 0x1C) == 0 || nLinkA == 0 || nLinkA == 0x20)
        return false;
    int nLinkB = *(int*)(pB + 0xC);
    if (*(int*)(pB + 0x1C) == 0 || nLinkB == 0 || nLinkB == 0x20)
        return true;
    char* pObjA = (char*)nLinkA - 0x20;
    char* pObjB = (char*)nLinkB - 0x20;
    float fA = ((tGetKey)(*(int**)pObjA)[0xD4 / 4])(pObjA);
    float fB = ((tGetKey)(*(int**)pObjB)[0xD4 / 4])(pObjB);
    return fA < fB;
}

// retail 82135A48 - PROVISIONAL name: writes the position (a 16-byte vector, zero when unavailable) of the object linked at
// entry +0x24, going through its +0x104 link when that one's +0x1551 bit 4 is clear, else its +0x15CC object
extern int g_n830A33AC;                                       // retail 830A33AC (class id)
int* sub_82135A48(int* pOut, char* pEntry)
{
    pOut[0] = 0;
    pOut[1] = 0;
    pOut[2] = 0;
    int nLink = *(int*)(pEntry + 0x24);
    if (nLink == 0 || nLink == 0x20)
        return pOut;
    char* pBase = (char*)nLink - 0x20;
    typedef char (*tIsA)(void*, int);
    char* pSub = pBase + 0x34;
    if (((tIsA)(*(int**)pSub)[4 / 4])(pSub, g_n830A33AC) == 0)
        return pOut;
    nLink = *(int*)(pEntry + 0x24);
    if (nLink == 0 || nLink == 0x20)
        return pOut;
    int* pObject = (int*)(nLink - 0x20);
    int nTarget = *(int*)(nLink + 0x104);
    char* pTarget = nTarget == 0 ? 0 : (char*)nTarget - 0x20;
    if ((*(unsigned char*)(pTarget + 0x1551) & 0x10) == 0)
    {
        if (nTarget == 0 || nTarget == 0x20)
            return pOut;
    }
    else
    {
        char* pHolder = nTarget == 0 ? 0 : (char*)nTarget - 0x20;
        pObject = *(int**)(pHolder + 0x15CC);
    }
    typedef int* (*tGetPos)(void*);
    int* pPos = (int*)((unsigned int)((tGetPos)(*(int**)pObject)[0xBC / 4])(pObject) & 0xFFFFFFF0);
    int* pDst = (int*)((unsigned int)pOut & 0xFFFFFFF0);
    int a = pPos[1], b = pPos[2], c = pPos[3];
    pDst[0] = pPos[0];
    pDst[1] = a;
    pDst[2] = b;
    pDst[3] = c;
    return pOut;
}

// retail 82131B48 - PROVISIONAL name: assigns two weak-ref objects to the next free entry of the manager's 0x100-entry link array
// (+0x250C, index short at +0x290C); falls back to cResourceHelper_Unknown_82132538 when the busy flag is set or the array is full.
extern int cResourceHelper_Unknown_82132538(char* pThis, char* pParam);
void sub_82131B48(char* pThis, char* pObjA, char* pObjB)
{
    struct sRecord
    {
        void* m_pVtbl;
        char* m_pNext;
        char* m_pLink;
        char* m_pNode;
    } recB, recA;
    if (*(char*)(pThis + 0x290E) == 0)
    {
        unsigned short nIdx = *(unsigned short*)(pThis + 0x290C);
        if (nIdx != 0x100)
        {
            char* pEntry = *(char**)(pThis + (nIdx + 0x943) * 4);
            *(unsigned short*)(pThis + 0x290C) = nIdx + 1;
            if (pObjB != 0)
            {
                recB.m_pNode = pObjB + 4;
                recB.m_pNext = *(char**)(pObjB + 8);
                *(void**)(pObjB + 8) = &recB;
                *(void**)(recB.m_pNext + 8) = &recB;
            }
            if (*(int*)(pEntry + 0x1C) != 0)
            {
                *(int*)(*(int*)(pEntry + 0x18) + 4) = *(int*)(pEntry + 0x14);
                *(int*)(*(int*)(pEntry + 0x14) + 8) = *(int*)(pEntry + 0x18);
            }
            *(char**)(pEntry + 0x1C) = pObjB;
            if (pObjB != 0)
            {
                *(char**)(pEntry + 0x18) = pObjB + 4;
                *(int*)(pEntry + 0x14) = *(int*)(pObjB + 8);
                *(char**)(pObjB + 8) = pEntry + 0x10;
                *(char**)(*(int*)(pEntry + 0x14) + 8) = pEntry + 0x10;
                *(char**)(recB.m_pNode + 4) = recB.m_pNext;
                *(char**)(recB.m_pNext + 8) = recB.m_pNode;
            }
            char* pNodeA = pObjA ? pObjA + 0x20 : 0;
            if (pNodeA != 0)
            {
                recA.m_pNode = pNodeA + 4;
                recA.m_pNext = *(char**)(pNodeA + 8);
                *(void**)(pNodeA + 8) = &recA;
                *(void**)(recA.m_pNext + 8) = &recA;
            }
            if (*(int*)(pEntry + 0xC) != 0)
            {
                *(int*)(*(int*)(pEntry + 8) + 4) = *(int*)(pEntry + 4);
                *(int*)(*(int*)(pEntry + 4) + 8) = *(int*)(pEntry + 8);
            }
            *(char**)(pEntry + 0xC) = pNodeA;
            if (pNodeA == 0)
                return;
            *(char**)(pEntry + 8) = pNodeA + 4;
            *(int*)(pEntry + 4) = *(int*)(pNodeA + 8);
            *(char**)(pNodeA + 8) = pEntry;
            *(char**)(*(int*)(pEntry + 4) + 8) = pEntry;
            *(char**)(recA.m_pNode + 4) = recA.m_pNext;
            *(char**)(recA.m_pNext + 8) = recA.m_pNode;
            return;
        }
    }
    cResourceHelper_Unknown_82132538(pObjA, pObjB);
}

// retail 82131FB8 - PROVISIONAL name: queues an object in the manager's 0x20-entry weak-ref table (+0x308, 0x10 bytes each, count at
// +0x508); when the flag at +0x290E is set the object is handed straight to the resource helper instead.
extern void cResourceHelper_Update_821327D8(char* pThis);
void sub_82131FB8(char* pThis, char* pObject)
{
    struct sRecord
    {
        void* m_pVtbl;
        char* m_pNext;
        char* m_pLink;
        char* m_pNode;
    } rec;
    if (*(char*)(pThis + 0x290E) != 0)
    {
        cResourceHelper_Update_821327D8(pObject);
        return;
    }
    if (*(unsigned char*)(pThis + 0x508) < 0x20)
    {
        char* pNode = pObject ? pObject + 0x20 : 0;
        if (pNode != 0)
        {
            rec.m_pLink = pNode + 4;
            rec.m_pNext = *(char**)(pNode + 8);
            *(void**)(pNode + 8) = &rec;
            *(void**)(rec.m_pNext + 8) = &rec;
        }
        char* pSlot = pThis + (unsigned int)*(unsigned char*)(pThis + 0x508) * 0x10;
        *(unsigned char*)(pThis + 0x508) = *(unsigned char*)(pThis + 0x508) + 1;
        if (*(int*)(pSlot + 0x314) != 0)
        {
            *(int*)(*(int*)(pSlot + 0x310) + 4) = *(int*)(pSlot + 0x30C);
            *(int*)(*(int*)(pSlot + 0x30C) + 8) = *(int*)(pSlot + 0x310);
        }
        *(char**)(pSlot + 0x314) = pNode;
        if (pNode != 0)
        {
            *(char**)(pSlot + 0x310) = pNode + 4;
            *(int*)(pSlot + 0x30C) = *(int*)(pNode + 8);
            *(char**)(pNode + 8) = pSlot + 0x308;
            *(char**)(*(int*)(pSlot + 0x30C) + 8) = pSlot + 0x308;
            *(char**)(rec.m_pLink + 4) = rec.m_pNext;
            *(char**)(rec.m_pNext + 8) = rec.m_pLink;
        }
    }
}

// retail 82132248 - PROVISIONAL name: resets the per-object priority limits of the factory's object list (+0x1C/+0x20 = global default) and
// clamps the negative render/priority values of every streamed object.
extern void* g_pUnknown82DE267C;
extern int g_n82C3E590;
extern int sub_82393000(void* pManager);
extern int* sub_8213BD68(void* pManager);
void sub_82132248()
{
    char* pManager = (char*)g_pUnknown82DE267C;
    int nFactory = sub_82393000(pManager);
    int nDefault = g_n82C3E590;
    if (nFactory >= 0)
    {
        int* pFactory = *(int**)(*(int*)(pManager + 0x2C094) + nFactory * 4);
        for (int* pIt = *(int**)((char*)pFactory + 0x28); *(int**)((char*)pFactory + 0x2C) != pIt; pIt++)
        {
            *(int*)(*pIt + 0x1C) = nDefault;
            *(int*)(*pIt + 0x20) = nDefault;
        }
    }
    int* pList = sub_8213BD68(pManager);
    int* pEnd = *(int**)((char*)pList + 8);
    float fRenderPriority = 0.0f;
    float fPriority = 0.0f;
    for (int* pIt = *(int**)((char*)pList + 4); pEnd != pIt; pIt++)
    {
        Activity::Unknown821348D8((::cNonGameBase*)*pIt, &fRenderPriority, &fPriority);
        char* pAttr = (char*)*(int*)(*pIt + 0x98);
        *(int*)(*pIt + 0xE4) = 0;
        if (pAttr != 0)
        {
            float f = *(float*)(pAttr + 0x1C);
            if (f < 0.0f)
                f = fPriority;
            *(float*)(pAttr + 0x1C) = f;
        }
        pAttr = (char*)*(int*)(*pIt + 0x98);
        *(int*)(*pIt + 0xE8) = 0;
        if (pAttr != 0)
        {
            float f = *(float*)(pAttr + 0x20);
            if (f < 0.0f)
                f = fRenderPriority;
            *(float*)(pAttr + 0x20) = f;
        }
    }
}

// retail 821314D0 - PROVISIONAL name: flushes the manager (sets the busy flag +0x290E, releases the per-slot records and the
// objects, drains the +0x304 queue, then re-requests resources of the +0x250C entries and updates the queued helpers)
extern char g_Object82DE5224[];                               // retail 82DE5224
extern void sub_8213CB58(void* pObject);                      // retail 8213CB58
extern void sub_821352A8(int nSlot);                          // retail 821352A8
extern void sub_82132248();                                    // retail 82132248 (def takes no args; retail caller r3/r4 setup is not modelled)
extern void sub_824578F8(void* pIter);                        // retail 824578F8 (list erase)
extern void cResourceHelper_Unknown_82132DD0();
extern int cResourceHelper_Unknown_82132538(char* pThis, char* pParam);
void sub_821314D0(char* pThis)
{
    *(char*)(pThis + 0x290E) = 1;
    sub_8213CB58(g_Object82DE5224);
    unsigned char nCount = *(unsigned char*)(pThis + 0x268);
    for (int* pSlot = (int*)(pThis + 0x260); pSlot != (int*)(pThis + 0x260 + nCount * 4); pSlot++)
        sub_821352A8(*pSlot);
    ((Activity::cActivityManager*)pThis)->Unknown82131318();
    cResourceHelper_Unknown_82132DD0();
    int* pQueue = (int*)(pThis + 0x304);
    int* pEnd = *(int**)(pThis + 0x114);
    if (pEnd == (int*)*pQueue)
        *pQueue = *pEnd;
    if (pEnd != (int*)*pQueue)
    {
        sub_82132248();
        sub_824578F8(pQueue);
    }
    unsigned short nLinks = *(unsigned short*)(pThis + 0x290C);
    for (int* pLink = (int*)(pThis + 0x250C); pLink != (int*)(pThis + (nLinks + 0x943) * 4); pLink++)
    {
        char* pEntry = (char*)*pLink;
        int* pHelper = *(int**)(pEntry + 0xC);
        if (pHelper != 0 && pHelper != (int*)0x20)
        {
            int* pObj = *(int**)(pEntry + 0x1C);
            if (pObj != 0)
            {
                typedef int (*tSlot)(void*, void*);
                char aTemp[16];
                int nTemp = ((tSlot)(*(int**)pHelper)[0xC / 4])(pHelper, aTemp);
                if (((char (*)(void*, int))(*(int**)pObj)[0x10 / 4])(pObj, nTemp) != 0)
                {
                    int nLink = *(int*)(pEntry + 0xC);
                    char* pHelperBase = nLink == 0 ? 0 : (char*)nLink - 0x20;
                    cResourceHelper_Unknown_82132538(pHelperBase, *(char**)(pEntry + 0x1C));
                }
            }
        }
    }
    unsigned char nQueued = *(unsigned char*)(pThis + 0x508);
    *(unsigned short*)(pThis + 0x290C) = 0;
    for (char* pRef = pThis + 0x308; pRef < pThis + 0x308 + nQueued * 0x10; pRef += 0x10)
    {
        if (*(int*)(pRef + 0xC) != 0 && *(int*)(pRef + 0xC) != 0x20)
            cResourceHelper_Update_821327D8(pRef);
    }
    *(unsigned char*)(pThis + 0x508) = 0;
    *(char*)(pThis + 0x290E) = 0;
}

// retail 821350F0 - PROVISIONAL name: sets/clears flag bit 1 (+0x88) of an activity record; when it turns on, every object in the
// record's list (sentinel at +0x74) gets the record's index bit (+0xF0) and is linked into the manager's slot array; when it turns off the
// bits are cleared and the objects with a pending flag (+0xBB bit 1) are notified (vslot 0x7C).
void sub_821350F0(char* pThis, int bEnable)
{
    bEnable &= 0xFF;
    unsigned char nFlags = *(unsigned char*)(pThis + 0x88);
    if (bEnable == 0)
        *(unsigned char*)(pThis + 0x88) = nFlags & 0xFD;
    else
        *(unsigned char*)(pThis + 0x88) = nFlags | 2;
    if (Activity::cActivityManager::ms_pActivityManager == 0)
        Activity::cActivityManager::ActivityManagerMissing();
    char* pManager = (char*)Activity::cActivityManager::ms_pActivityManager;
    int* pIter;
    if (((nFlags >> 1) & 1) == 0)
    {
        if (bEnable != 0)
        {
            int* pSentinel = *(int**)(pThis + 0x74);
            pIter = (int*)*pSentinel;
            while (pSentinel != pIter)
            {
                char* pObject = (char*)pIter[4];
                *(unsigned int*)(pObject + 0xF0) |= 1u << (*(unsigned int*)(pThis + 0x14) & 0x3F);
                sub_82131B48(pManager, (char*)pIter[4], pThis);
                sub_824578F8(&pIter);
                pSentinel = *(int**)(pThis + 0x74);
            }
        }
    }
    else if (bEnable == 0)
    {
        int* pSentinel = *(int**)(pThis + 0x74);
        pIter = (int*)*pSentinel;
        while (pSentinel != pIter)
        {
            unsigned int nBits = *(unsigned int*)((char*)pIter[4] + 0xF0);
            unsigned int nMask = 1u << (*(unsigned int*)(pThis + 0x14) & 0x3F);
            if ((nBits & nMask) != 0)
                *(unsigned int*)((char*)pIter[4] + 0xF0) = nBits & ~nMask;
            int* pObject = (int*)pIter[4];
            if (pObject[0x3C] == 0 && (*((unsigned char*)pObject + 0xBB) & 2) != 0)
            {
                typedef void (*tNotify)(void*);
                ((tNotify)(*(int**)pObject)[0x7C / 4])(pObject);
            }
            sub_824578F8(&pIter);
            pSentinel = *(int**)(pThis + 0x74);
        }
    }
}

// retail 82134E10 - PROVISIONAL name: initialises an activity record's weak link to an object (+0x18..+0x24), marks it type 9 and enables it.
extern char Vtbl_82459DA8[];
void sub_82134E10(char* pThis, char* pObject, int bEnable, char bFlag)
{
    struct sRecord
    {
        void* m_pVtbl;
        char* m_pNext;
        char* m_pLink;
        char* m_pNode;
    } rec;
    char* pNode = pObject ? pObject + 0x20 : 0;
    if (pNode != 0)
    {
        rec.m_pNode = pNode + 4;
        rec.m_pNext = *(char**)(pNode + 8);
        *(void**)(pNode + 8) = &rec;
        *(void**)(rec.m_pNext + 8) = &rec;
    }
    if (*(int*)(pThis + 0x24) != 0)
    {
        *(int*)(*(int*)(pThis + 0x20) + 4) = *(int*)(pThis + 0x1C);
        *(int*)(*(int*)(pThis + 0x1C) + 8) = *(int*)(pThis + 0x20);
    }
    *(char**)(pThis + 0x24) = pNode;
    if (pNode != 0)
    {
        *(char**)(pThis + 0x20) = pNode + 4;
        *(int*)(pThis + 0x1C) = *(int*)(pNode + 8);
        *(char**)(pNode + 8) = pThis + 0x18;
        *(char**)(*(int*)(pThis + 0x1C) + 8) = pThis + 0x18;
        *(char**)(rec.m_pNode + 4) = rec.m_pNext;
        *(char**)(rec.m_pNext + 8) = rec.m_pNode;
    }
    *(unsigned char*)(pThis + 0x88) = 9;
    rec.m_pVtbl = Vtbl_82459DA8;
    sub_821350F0(pThis, bEnable);
    if (bFlag == 0)
        *(unsigned char*)(pThis + 0x88) &= 0xFB;
    else
        *(unsigned char*)(pThis + 0x88) |= 4;
    if (Activity::cActivityManager::ms_pActivityManager == 0)
        Activity::cActivityManager::ActivityManagerMissing();
    *(int*)(pThis + 0x8C) = **(int**)((char*)Activity::cActivityManager::ms_pActivityManager + 0x114);
}

// retail 82134F80 - PROVISIONAL name: detaches an activity record from its objects: notifies every entry of the set at +0x74, drops the
// slot references of the set at +0x80 (count byte +0x40, mask +0x3C) and empties both sets.
extern void sub_82399F18(char* pObject, char* pRecord, int nParam);
extern void sub_82457488(void* pTree, int pNode);
void sub_82134F80(char* pThis)
{
    int* pSentinel = *(int**)(pThis + 0x74);
    int* pIter = (int*)*pSentinel;
    while (pSentinel != pIter)
    {
        char* pObject = (char*)pIter[4];
        if (pObject != 0)
            sub_82399F18(pObject, pThis, 0);
        sub_824578F8(&pIter);
        pSentinel = *(int**)(pThis + 0x74);
    }
    pSentinel = *(int**)(pThis + 0x80);
    pIter = (int*)*pSentinel;
    while (pSentinel != pIter)
    {
        unsigned int nIndex = *(unsigned int*)(pThis + 0x14);
        char* pObject = (char*)pIter[4];
        *(char*)(pObject + 0x40) = *(char*)(pObject + 0x40) - 1;
        *(unsigned int*)(pObject + 0x3C) = *(unsigned int*)(pObject + 0x3C) & ~(1u << (nIndex & 0x3F));
        sub_824578F8(&pIter);
        pSentinel = *(int**)(pThis + 0x80);
    }
    sub_82457488(pThis + 0x70, *(int*)(*(int*)(pThis + 0x74) + 4));
    *(int*)(*(int*)(pThis + 0x74) + 4) = *(int*)(pThis + 0x74);
    *(int*)(pThis + 0x78) = 0;
    **(int**)(pThis + 0x74) = *(int*)(pThis + 0x74);
    *(int*)(*(int*)(pThis + 0x74) + 8) = *(int*)(pThis + 0x74);
    sub_82457488(pThis + 0x7C, *(int*)(*(int*)(pThis + 0x80) + 4));
    *(int*)(*(int*)(pThis + 0x80) + 4) = *(int*)(pThis + 0x80);
    *(int*)(pThis + 0x84) = 0;
    **(int**)(pThis + 0x80) = *(int*)(pThis + 0x80);
    *(int*)(*(int*)(pThis + 0x80) + 8) = *(int*)(pThis + 0x80);
    *(unsigned char*)(pThis + 0x88) &= 0xF7;
}

// retail 82134BB0 - PROVISIONAL name: constructor of the 0xA0-byte per-slot record held at manager +0x120
extern int sub_8213A6F8(void* pList);                         // retail 8213A6F8: allocates a list sentinel node
extern char Vtbl_82074D34[];                                  // retail 82074D34
extern char Vtbl_820E62D4[];                                  // retail 820E62D4
extern char g_b82BAA3B7;                                      // retail 82BAA3B7
void sub_82134BB0(void* pThisRaw)
{
    int* pThis = (int*)pThisRaw;
    int* pSub = pThis + 1;
    pThis[4] = 0;
    *(char**)pSub = Vtbl_820E62D4;
    pThis[2] = (int)pSub;
    pThis[3] = (int)pSub;
    *(char**)pThis = Vtbl_82074D34;
    pThis[5] = 0;
    pThis[9] = 0;
    *(char**)(pThis + 6) = Vtbl_8207B734;
    pThis[0xC] = 0x3F800000;
    pThis[0xD] = 0;
    pThis[0xE] = 0;
    pThis[0x10] = 0;
    pThis[0x11] = 0x3F800000;
    pThis[0x12] = 0;
    pThis[0x14] = 0;
    pThis[0x15] = 0;
    pThis[0x16] = 0x3F800000;
    pThis[0x18] = 0;
    pThis[0x19] = 0;
    pThis[0x1A] = 0;

    int* pNode = (int*)sub_8213A2F8((char*)pThis + 0x71, 1);
    pNode[0] = 0;
    pNode[1] = 0;
    pNode[2] = 0;
    ((char*)pNode)[0x15] = 0;
    ((char*)pNode)[0x14] = 1;
    pThis[0x1D] = (int)pNode;
    ((char*)pNode)[0x15] = 1;
    *(int*)(pThis[0x1D] + 4) = pThis[0x1D];
    *(int*)pThis[0x1D] = pThis[0x1D];
    *(int*)(pThis[0x1D] + 8) = pThis[0x1D];
    pThis[0x1E] = 0;

    int nNode2 = sub_8213A6F8(pThis + 0x1F);
    pThis[0x20] = nNode2;
    *(char*)(nNode2 + 0x15) = 1;
    bool bFlag = g_b82BAA3B7 != 0;
    *(int*)(pThis[0x20] + 4) = pThis[0x20];
    *(int*)pThis[0x20] = pThis[0x20];
    *(int*)(pThis[0x20] + 8) = pThis[0x20];
    pThis[0x21] = 0;
    *(unsigned char*)(pThis + 0x22) = (unsigned char)((-(int)bFlag & 2) | 1);
    pThis[0x23] = 0;
    *(char*)(pThis + 0x24) = 0;
}

// retail 82134D80 - PROVISIONAL name: destructor body of the 0xA0-byte per-slot record held at manager +0x120
extern void sub_82382F38(void* pThis);                        // retail 82382F38 (base destructor body)
void sub_82134D80(void* pThisRaw)
{
    int* pThis = (int*)pThisRaw;
    *(char**)pThis = Vtbl_82074D34;
    ContainerClear_8244A670(pThis + 0x1F);
    ContainerClear_8244A670(pThis + 0x1C);
    *(char**)(pThis + 6) = Vtbl_8207B734;
    if (pThis[9] != 0)
    {
        *(int*)(pThis[8] + 4) = pThis[7];
        *(int*)(pThis[7] + 8) = pThis[8];
    }
    *(char**)(pThis + 6) = Vtbl_82459DA8Ptr;
    sub_82382F38(pThis);
}

// retail 82136180 (PROVISIONAL name): as IsPositionInside, but skips the volume pointer equal to pExclude.
bool cPersistenceController::IsPositionInsideExcept(const Fun_Runtime::Vec3& vPosition, const void* pExclude)
{
    typedef bool (*tContains)(void* pVolume, const Fun_Runtime::Vec3* pPosition);
    char* pThis = (char*)this;
    void** pEntry = (void**)(pThis + 0x140);
    void** pEnd = (void**)(pThis + (pThis[0x148] + 0x50) * 4);
    while (pEntry != pEnd)
    {
        void* pVolume = *pEntry;
        if (pVolume != pExclude && (*(tContains*)(*(char**)pVolume + 0xC))(pVolume, &vPosition))
            return true;
        pEntry++;
    }
    return false;
}

// retail 82136200 (PROVISIONAL name): true when any of the volume pointers at +0x140 (count byte at +0x148) answers its vtable slot +0x0C with true.
bool cPersistenceController::IsPositionInside(const Fun_Runtime::Vec3& vPosition)
{
    typedef bool (*tContains)(void* pVolume, const Fun_Runtime::Vec3* pPosition);
    char* pThis = (char*)this;
    void** pEntry = (void**)(pThis + 0x140);
    void** pEnd = (void**)(pThis + (pThis[0x148] + 0x50) * 4);
    while (pEntry != pEnd)
    {
        void* pVolume = *pEntry;
        if ((*(tContains*)(*(char**)pVolume + 0xC))(pVolume, &vPosition))
            return true;
        pEntry++;
    }
    return false;
}


// retail 82137F58 (PROVISIONAL name): runs the slot clean-up 821379C0 over the slot arrays of the three sets (order 0, 2, 1 as retail).
void sPersistenceSettings::DestroySlots()
{
    char* pThis = (char*)this;
    char* pSlot;
    for (pSlot = pThis + 0x08; pSlot != pThis + 0x30; pSlot += 0x14)
        sub_821379C0(pSlot);
    for (pSlot = pThis + 0x68; pSlot != pThis + 0x90; pSlot += 0x14)
        sub_821379C0(pSlot);
    for (pSlot = pThis + 0x38; pSlot != pThis + 0x60; pSlot += 0x14)
        sub_821379C0(pSlot);
}
}

namespace Activity
{
// retail 821319D0 (PROVISIONAL name): std::set<unsigned int> find at +0x110 (head node +0x114, nodes: left +0, parent +4, right +8, key +0xC, isnil byte +0x15); true when the class id is in the set.
bool cActivityManager::Unknown821319D0(const Fun_Runtime::cClass& rClass)
{
    char* pHead = *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x114);
    unsigned int nKey = *reinterpret_cast<const unsigned int*>(&rClass);
    char* pBound = pHead;
    char* pNode = *reinterpret_cast<char**>(pHead + 4);
    while (*reinterpret_cast<unsigned char*>(pNode + 0x15) == 0)
    {
        if (*reinterpret_cast<unsigned int*>(pNode + 0xC) < nKey)
        {
            pNode = *reinterpret_cast<char**>(pNode + 8);
        }
        else
        {
            pBound = pNode;
            pNode = *reinterpret_cast<char**>(pNode);
        }
    }
    char* pResult = pHead;
    if (pBound != pHead && !(nKey < *reinterpret_cast<unsigned int*>(pBound + 0xC)))
        pResult = pBound;
    return pResult != *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0x114);
}

void cActivityManager::Unknown82131A88(::cNonGameBase* pObject, unsigned int nFlags)
{
    const Fun_Runtime::cClass* pClass = pObject->m_pSpawnableClass;
    if (pClass == 0)
        pClass = &Fun_Runtime::cClass::ms_NullClass;
    if (Unknown821319D0(*pClass))
    {
        if ((nFlags & 0x1E) != 0 && (pObject->m_nNGBFlags & 2) != 0)
            pObject->LeaveRenderableState();
        if ((nFlags & 1) != 0 && (pObject->m_nNGBFlags & 1) != 0)
            pObject->Virtual_68();
    }
}
}

extern char g_Vtbl_8207B734[]; // retail 8207B734: vtable of the stack link record built by Unknown82131278
extern void sub_8252D768(void* pList, void* pWhere, void* pRecord); // retail 8252D768 (list insert)

// retail 821378F0 - PROVISIONAL name: adds an object to a persistence slot. Prunes dead nodes, evicts one entry when the slot is
// already at its maximum (+0xC count vs +0x10), marks the object (+0xAC = 1) and inserts a stack link record on the object's ring (+0x20)
// at the front of the slot's list (+4) for the duration of the insert.
void cPersistenceSlot_AddObject_821378F0(char* pSlot, char* pObject)
{
    struct sRecord
    {
        void* m_pVtbl;
        char* m_pNext;
        char* m_pLink;
        char* m_pNode;
    } rec;
    sub_82137B68(pSlot);
    if (*(int*)(pSlot + 0xC) == *(int*)(pSlot + 0x10))
        ClearFlag8C((int)pSlot);
    char* pNode = pObject + 0x20;
    *(char*)(pObject + 0xAC) = 1;
    rec.m_pVtbl = g_Vtbl_8207B734;
    rec.m_pNode = pNode;
    if (pNode != 0)
    {
        char* pLink = pNode + 4;
        rec.m_pLink = pLink;
        rec.m_pNext = *(char**)(pLink + 4);
        *(void**)(pLink + 4) = &rec;
        *(void**)(rec.m_pNext + 8) = &rec;
    }
    sub_8252D768(pSlot + 4, **(void***)(pSlot + 8), &rec);
    if (rec.m_pNode != 0)
    {
        *(char**)(rec.m_pLink + 4) = rec.m_pNext;
        *(char**)(rec.m_pNext + 8) = rec.m_pLink;
    }
}

extern bool sub_824DDD18(void* pThis);                  // retail 824DDD18
// retail 82137A40 - PROVISIONAL name: erases from the slot's list (+4, head sentinel at +8) the first node that refers to the object's
// ring node (object + 0x20, or null for a null object).
void cPersistenceSlot_Remove_82137A40(char* pSlot, char* pObject)
{
    char* pHead = *(char**)(pSlot + 8);
    char* pNode = *(char**)pHead;
    while (pNode != pHead)
    {
        char* pKey = pObject ? pObject + 0x20 : 0;
        if (*(char**)(pNode + 0x14) == pKey)
        {
            void* aResult[1];
            sub_821CFDC0(aResult, pSlot + 4, pNode);
            return;
        }
        pNode = *(char**)pNode;
    }
}

// retail 82137AE8 - PROVISIONAL name: true when the slot's list (head sentinel at +8) holds a node referring to the object's ring node.
bool cPersistenceSlot_Contains_82137AE8(char* pSlot, char* pObject)
{
    char* pHead = *(char**)(pSlot + 8);
    char* pNode = *(char**)pHead;
    while (pNode != pHead)
    {
        char* pKey = pObject ? pObject + 0x20 : 0;
        if (*(char**)(pNode + 0x14) == pKey)
            return true;
        pNode = *(char**)pNode;
    }
    return false;
}

// retail 82138280 - PROVISIONAL name: offers an object to a persistence set (vtable 82074DA8; slots at +4 and +0x18, default float +0x2C).
// Objects whose +0xC40 sub-object has a link at +0xBC are skipped when 824DDD18 is false and virtual 0xC4 is true. Mode 0 stores into slot 0;
// mode 1 stores into slot 1 only when the object's float +0x180 reaches the set's +0x2C and slot 0 does not accept it; others do nothing.
void cPersistenceSet_Offer_82138280(char* pSet, char* pObject, unsigned int nMode)
{
    char* pLink = *(char**)(*(char**)(pObject + 0xC40) + 0xBC);
    if (pLink != 0 && pLink - 0x20 != 0)
    {
        typedef bool (*tVirt)(void*);
        if (!sub_824DDD18(pObject) && (*(tVirt**)pObject)[0xC4 / 4](pObject))
            return;
    }
    char* pSlot1 = pSet + 0x18;
    cPersistenceSlot_Remove_82137A40(pSlot1, pObject);
    if (nMode >= 1)
    {
        if (nMode != 1)
            return;
        if (*(float*)(pObject + 0x180) < *(float*)(pSet + 0x2C))
            return;
        if (cPersistenceSlot_Contains_82137AE8(pSet + 4, pObject))
            return;
        cPersistenceSlot_AddObject_821378F0(pSlot1, pObject);
        return;
    }
    char* pSlot0 = pSet + 4;
    cPersistenceSlot_Remove_82137A40(pSlot0, pObject);
    cPersistenceSlot_AddObject_821378F0(pSlot0, pObject);
}

// retail 82137C80 - PROVISIONAL name: total cost of a persistence slot: its count (+0xC) plus virtual 1 of the sub-object (+0x18) of
// every object (node +0x14 minus 0x20) in its list (head sentinel at +8).
float cPersistenceSlot_GetTotalCost_82137C80(char* pSlot)
{
    float fTotal = (float)*(unsigned int*)(pSlot + 0xC);
    char* pHead = *(char**)(pSlot + 8);
    char* pNode = *(char**)pHead;
    while (pNode != pHead)
    {
        char* pRef = *(char**)(pNode + 0x14);
        if (pRef != 0 && pRef - 0x20 != 0)
        {
            char* pSub = pRef - 0x20 + 0x18;
            typedef int (*tVirt)(void*);
            fTotal += (float)(*(tVirt**)pSub)[1](pSub);
        }
        pNode = *(char**)pNode;
    }
    return fTotal;
}

extern double SumEntries14(int p); // retail 82138360
extern const float g_fOne_820722DC;

// retail 82137FE0 (PROVISIONAL name): total cost of all persistence slots: the three slots at +0x68 (stride 0x14, via
// GetTotalCost) plus the two 0x28-byte entry groups at +0x34 and +0x4.
float cActivityManager_GetTotalPersistenceCost_82137FE0(char* pThis)
{
    char* pSlot = pThis + 0x68;
    char* pEnd = pSlot + 0x28;
    float fTotal = g_fOne_820722DC;
    while (pSlot != pEnd)
    {
        fTotal = cPersistenceSlot_GetTotalCost_82137C80(pSlot) + fTotal;
        pSlot += 0x14;
    }
    float fA = (float)SumEntries14((int)(pThis + 0x34));
    float fB = (float)SumEntries14((int)(pThis + 0x4));
    return (fA + fB) + fTotal;
}

namespace Activity
{
// retail 82131278 (PROVISIONAL name): inserts the object into the list at +0x104. Builds a stack record that links itself
// into the object's ring at +0x24 for the duration of the call, then unlinks. Returns 1.
int cActivityManager::Unknown82131278(char* pObject)
{
    struct sRecord
    {
        void* m_pVtbl;     // +0x00
        char* m_pNext;     // +0x04
        char* m_pLink;     // +0x08
        char* m_pNode;     // +0x0C
    } rec;
    char* pNode = pObject ? pObject + 0x20 : 0;
    rec.m_pVtbl = g_Vtbl_8207B734;
    rec.m_pNode = pNode;
    if (pNode != 0)
    {
        char* pLink = pNode + 4;
        rec.m_pLink = pLink;
        rec.m_pNext = *(char**)(pLink + 4);
        *(void**)(pLink + 4) = &rec;
        *(void**)(rec.m_pNext + 8) = &rec;
    }
    char* pThis = (char*)this;
    sub_8252D768(pThis + 0x104, *(void**)(pThis + 0x108), &rec);
    if (rec.m_pNode != 0)
    {
        *(char**)(rec.m_pLink + 4) = rec.m_pNext;
        *(char**)(rec.m_pNext + 8) = rec.m_pLink;
    }
    return 1;
}
}

extern void sub_821398F8(void* pList); // retail 821398F8 (std::list::clear)

namespace Activity
{
// retail 82131318 (PROVISIONAL name): deletes every game object still held by the list at +0x104, then clears the list.
void cActivityManager::Unknown82131318()
{
    char* pThis = (char*)this;
    char* pEnd = *(char**)(pThis + 0x108);
    for (char** pNode = *(char***)pEnd; pNode != (char**)pEnd; pNode = (char**)*pNode)
    {
        char* pMember = pNode[5];
        if (pMember != 0)
        {
            ::cNonGameBase* pObject = (::cNonGameBase*)(pMember - 0x20);
            if (pObject != 0 && *(int*)((char*)pObject + 0xE0) != 0)
            {
                GOM::g_pGameObjectManager->DeleteGameObject(pObject);
            }
        }
    }
    sub_821398F8(pThis + 0x104);
}
}

// retail 8213A6F8: allocates one 0x18-byte list sentinel node (contiguous block, memory type 3, attribute word 0x53) and marks it as the nil node.
int sub_8213A6F8(void* /*pList*/)
{
    Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(0x18, 4, (eMemType)3, 0x53));
    if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    char* pNode = (char*)block.MemoryUser() + 0x18;
    if (pNode != 0)
        *(int*)pNode = 0;
    if (pNode + 4 != 0)
        *(int*)(pNode + 4) = 0;
    if (pNode + 8 != 0)
        *(int*)(pNode + 8) = 0;
    pNode[0x15] = 0;
    pNode[0x14] = 1;
    return (int)pNode;
}

// retail 8213A7D0 (PROVISIONAL name): allocates nCount 16-byte list nodes through a contiguous cMemoryBlock (attribute word 0x53,
// memory type nMemType) and returns the user pointer past the 0x18-byte block header. The second argument is unused.
void* sub_8213A7D0(int nCount, int /*nUnused*/, int nMemType)
{
    Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(nCount << 4, 0x10, (eMemType)nMemType, 0x53));
    if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    return (char*)block.MemoryUser() + 0x18;
}

// retail 8213AE10: vtable 82074DD0 slot 4 - clears *pOut and returns 0 (PROVISIONAL name)
int cActivityManager_Slot4_8213AE10(void* pThis, int* pOut)
{
    *pOut = 0;
    return 0;
}

// retail 8213AE20: vtable 82074DD0 slot 3 - clears both out values and returns 0 (PROVISIONAL name)
int cActivityManager_Slot3_8213AE20(void* pThis, int nArg, int* pOutA, int* pOutB)
{
    *pOutA = 0;
    *pOutB = 0;
    return 0;
}

// retail 82131488 (PROVISIONAL name; vtable 82074ED4 slot 5): message handler; when flag +0x4F1 is set and the message id matches 831A4680 forwards to 82131758 with the base (this-0x18), otherwise sets the flag if the id matches 8307106C.
extern int g_831A4680; // retail 831A4680 (message id)
extern int g_8307106C; // retail 8307106C (message id)
extern void sub_82131758(char* pBase, int* pMsgId); // retail 82131758
void cActivityManager_Slot5_82131488(char* pThis, int* pMsgId)
{
    if (pThis[0x4F1] != 0 && g_831A4680 == *pMsgId)
    {
        sub_82131758(pThis - 0x18, pMsgId);
        return;
    }
    if (g_8307106C == *pMsgId)
        pThis[0x4F1] = 1;
}

// retail 8213ABA8 (PROVISIONAL name; secondary vtable 82074F04 at +0x40, slot 12): this-adjusting thunk (-0x40) to the scalar deleting destructor DeletingDtor_82130CB0
extern void* DeletingDtor_82130CB0(void* pThis, unsigned nFlags);
void* cActivityManager_Slot12_8213ABA8(char* pThis, unsigned nFlags)
{
    return DeletingDtor_82130CB0(pThis - 0x40, nFlags);
}
void* cActivityManager_Slot0_8213AB78(char* pThis, unsigned nFlags)
{
    return DeletingDtor_82130CB0(pThis - 0x18, nFlags);
}
void* cActivityManager_Slot0_8213ABA0(char* pThis, unsigned nFlags)
{
    return DeletingDtor_82130CB0(pThis - 0x20, nFlags);
}
void* cActivityManager_Slot0_8213ABB0(char* pThis, unsigned nFlags)
{
    return DeletingDtor_82130CB0(pThis - 0x100, nFlags);
}

// retail 821320E8: secondary vtable 82074F04 (at +0x40) slot 3 (PROVISIONAL name): state checksum, folds members into the running
// double sum at +0x38 and counts the steps in the u16 at +0x4A. pThis is the +0x40 base.
void cActivityManager_Slot3_821320E8(char* pThis)
{
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);
    char* pCurrent = *(char**)(pThis + 0x2C4);
    if (*(char**)(pThis + 0xD4) != pCurrent)
    {
        *pCount = *pCount + 1;
        *pSum = (double)(__int64)*(unsigned*)(pCurrent + 0xC) + *pSum;
    }
    *pCount = *pCount + 1;
    *pSum = (double)(__int64)*(unsigned*)(pThis + 0xD8) + *pSum;

    typedef double (*tSum)(void*);
    void* pSub = pThis + 0x230;
    double dSub = (*(tSum**)pSub)[0xC / 4](pSub);
    *pSum = dSub + *pSum;
    *pCount = *pCount + 1;

    char* pList = pThis + 0xE0;
    float fTotal = 0.0f;
    void** ppItem = (void**)(pList + 0x140);
    void** ppEnd = (void**)(pList + 0x140 + *(unsigned char*)(pList + 0x148) * 4);
    for (; ppItem != ppEnd; ++ppItem)
    {
        typedef float (*tValue)(void*);
        fTotal += (*(tValue**)*ppItem)[0x2C / 4](*ppItem);
    }
    *pCount = *pCount + 1;
    *pSum = (float)(__int64)*(unsigned char*)(pList + 0x148) + fTotal + *pSum;

    *pCount = *pCount + 1;
    *pSum = (double)(__int64)*(unsigned*)(pThis + 0xCC) + *pSum;
}
