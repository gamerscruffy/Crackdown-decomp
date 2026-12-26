// cNetPlayerSession.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetPlayerSession.cpp
// Raw-offset pass: the session object layout is not modeled yet. Names are PROVISIONAL.
#include "character/cActionMsg.h"
extern void cActionManager_SendMessage_822D67C0(char* pThis, sActionMsg* pMsg, int nKind); // cActionManager.cpp
#include "networkcore/cNetComm.h"
#include <string.h>
#include "fundamental/Memory.h"
#include <stdio.h>
#include "ai/cAiPlayer.h"
#include "commandprocessor/cCommandProcessor.h"
#include <xtl.h>
#include <xboxmath.h>

extern int memcpy_s_82AB61F0(void* pDst, unsigned int nDstSize, const void* pSrc, unsigned int nCount); // retail 82AB61F0, declared only
extern void sub_82465390(int* pRetOut, void* pConn, int nType, int nNetID, void* pMessage, int nSize); // retail 82465390, declared only
extern char* g_pSessionOwner_82DE3EA0; // retail 82DE3EA0
extern int g_nSendOk_8308DEBC;         // retail 8308DEBC

// retail 824681E0 - sends to every connection; stops at the first failure. pComm is unused.
void cNetComm_SendToAll_824681E0(void* pRetOut, void* pComm, int nType, int nNetID, void* pMessage, int nSize) // PROVISIONAL name
{
    for (char* pNode = *(char**)(g_pSessionOwner_82DE3EA0 + 0x2bc); pNode; pNode = *(char**)(pNode + 4))
    {
        int nResult;
        sub_82465390(&nResult, *(void**)(pNode + 0xc), nType, nNetID, pMessage, nSize);
        if (nResult < 0)
        {
            *(int*)pRetOut = nResult;
            return;
        }
    }
    *(int*)pRetOut = g_nSendOk_8308DEBC;
}
extern char* g_pVoiceSource_82DE27E4;  // DAT_82DE27E4
extern int g_nVoiceSeq_835AA820;       // DAT_835AA820
extern void sub_82467BF0(void* pRetOut, void* pComm, int nMsgId, int nType, int nNetID, void* pMessage, int nSize); // cNetCommManager::SendMsgTo, retail 82467BF0, declared only
extern int g_pSessionBlock_82DE3EA8; // DAT_82DE3EA8
extern void sub_82AB9DE0(void* pDst, const void* pSrc, int nCount); // retail 82AB9DE0 (wide strncpy), declared only
extern void sub_82465478(int* pRetOut, void* pComm, int nType, int nMsgId, void* pMessage, int nSize); // cNetComm::SendMessageTo, retail 82465478
extern int g_nSessionFailed_82C62588;    // DAT_82C62588
extern void sub_823C4FD8(void* pMgr);   // retail 823C4FD8 (= cGameSessionManager_RunCallbacks, called with the manager in r3), declared only
extern void sub_823C5888(void* pMgr, char* pPlayer); // retail 823C5888 (defined in cGameSessionManager.cpp)
extern void sub_82463AE8(char* pThis);   // retail 82463AE8 (cNetBase.cpp), declared only
extern int g_nSessionFlag_82DE3EA8;     // DAT_82DE3EA8
extern int sub_82AB9D98(const void* pA, const void* pB); // retail 82AB9D98 (wide strcmp), declared only
extern char* g_pSessionComm_82DE3EA0;  // DAT_82DE3EA0
extern char* g_pSessionList_82D98EFC;  // DAT_82D98EFC
extern int* sub_824637D8(void* pRetOut); // retail 824637D8, declared only; NOTE: DISAGREES with def in cNetProp.cpp (void(pRetOut,pThis)) - callers use return value; unresolved, see externaudit report
static const char s_cNetPlayerSession_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetPlayerSession.cpp";
extern void* cPlayerSession_Construct(char* pThis);   // retail 823C5AB0, declared only
extern void cPlayerSession_InitMembers(char* pThis);  // retail 823C5C28, declared only
extern void sub_82399728(void* pRetOut, char* pObj, int nUniqueID); // retail 82399728 (cNonGameBase::Virtual_D8, direct call), declared only
extern char* g_pPlayerStatics_82D98EE4;  // DAT_82D98EE4
extern void sub_8213C980(void* pTmp, void* pArg);              // retail 8213C980, declared only
extern void sub_82462D98(void* pTmp, char* pOut);               // retail 82462D98, declared only
extern void sub_82AB6918(char* pDst, char* pSrc, int nLen);     // retail 82AB6918 (bounded string copy), declared only
extern unsigned int g_u_82C3E470;                               // default id when the owner has no +0xBC entry
typedef void* (*NetSessVfn_t)(void* pThis);
extern int g_nSessionOk_8309153C;        // DAT_8309153C
// retail 824634D8: base reset.
void sub_824634D8(char* pThis)
{
    *(float*)(pThis + 0x4C) = 0.0f;
    *(int*)(pThis + 0x30) = 0;
    *(int*)(pThis + 0x40) = 0;
    *(int*)(pThis + 0x44) = 0;
    pThis[0x1C] = 1;
    *(int*)(pThis + 0x48) = 0;
    pThis[0x23] = 0;
    pThis[0x1D] = 0;
    pThis[0x1E] = 0;
    pThis[0x26] = 0;
    pThis[0x24] = 0;
    *(int*)(pThis + 0x3C) = 0;
    pThis[0x25] = 0;
    pThis[0x1F] = 0;
    pThis[0x20] = 0;
    pThis[0x21] = 0;
    *(int*)(pThis + 0x28) = 0;
    *(int*)(pThis + 0x2C) = 0;
    memset(pThis + 0x58, 0, 0xA0);
    int* pSlots = (int*)(pThis + 0xF8);
    for (int i = 0; i < 10; ++i)
        pSlots[i] = 0;
    *(int*)(pThis + 0x4) = 0;
    *(int*)(pThis + 0x8) = 0;
    *(int*)(pThis + 0x10) = 0;
    *(int*)(pThis + 0x14) = 0;
    *(int*)(pThis + 0xC) = 0;
    *(int*)(pThis + 0x34) = 0;
    *(int*)(pThis + 0x38) = 0;
    pThis[0x22] = 0;
}
extern char* g_pGameSettings_82DE2674;   // DAT_82DE2674

extern const float g_f820722CC; // retail 820722CC (1.0f)
extern const float g_f820722DC; // retail 820722DC (0.0f)
extern void sub_82462E60(const void* pSrc, float* pMatrix); // retail 82462E60 (decode transform), declared only
extern void sub_822DB680(void* pBlock);                    // retail 822DB680, declared only
extern void sub_822BA7A0(void* pObj, const float* pMatrix); // retail 822BA7A0, declared only
extern void sub_82576040(void* pDst, void* pSrc);          // retail 82576040, declared only
extern float g_afUnknown8306F480[];
extern char Glob_82089DB4[]; // action message vtable

struct sActionMsgLinked // PROVISIONAL name
{
    const void* m_pType;     // +0x00
    unsigned m_n04;          // +0x04
    unsigned char m_b08;     // +0x08
    unsigned char m_b09;     // +0x09
    unsigned char m_bStatus; // +0x0A (0 on success)
    unsigned char m_b0B;     // +0x0B
    float m_afVector[4];     // +0x10
    int m_nFlag;             // +0x20
    void* m_pLinked;         // +0x24
};

// Shared body of 822D9488 / 822D93D8.
static __forceinline char cActionLink_Send(void* pBlock, void* pLinked, int nFlag, unsigned char nStatus)
{
    sActionMsgLinked msg;
    msg.m_afVector[0] = g_afUnknown8306F480[0];
    msg.m_afVector[1] = g_afUnknown8306F480[1];
    msg.m_afVector[2] = g_afUnknown8306F480[2];
    msg.m_afVector[3] = 1.0f;
    msg.m_pType = Glob_82089DB4;
    msg.m_nFlag = nFlag;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_pLinked = pLinked;
    msg.m_b08 = 5;
    msg.m_bStatus = nStatus;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
    cActionManager_SendMessage_822D67C0((char*)pBlock, (sActionMsg*)&msg, 0xf);
    return msg.m_bStatus == 0;
}

// retail 822D9488
char cActionLink_Clear_822D9488(void* pBlock) // PROVISIONAL name
{
    return cActionLink_Send(pBlock, 0, -1, 7);
}
// retail 822D93D8
char cActionLink_Set_822D93D8(void* pBlock, void* pLinked, int nFlag) // PROVISIONAL name
{
    return cActionLink_Send(pBlock, pLinked, nFlag, 6);
}
extern void sub_824DFB30(void* pSlot, void* pTarget);       // retail 824DFB30, declared only
extern void sub_824DFA08(void* pSlot);                      // retail 824DFA08, declared only
extern char* sub_82391680(int nUniqueID, const void* pClass);   // GOM::FindObjectByUniqueID, retail 82391680, declared only
extern void sub_82576118();                                 // retail 82576118, declared only
extern void sub_8257F008(void* pPart, int nValue);          // retail 8257F008, declared only
extern void sub_8257F110(void* pPart, int nValue);          // retail 8257F110, declared only
extern void sub_8257F218(void* pPart, int nValue);          // retail 8257F218, declared only
extern void sub_822BA8E0(void* pObj, const float* pQuat);   // retail 822BA8E0, declared only
extern void cNetPlayerSession_BuildCharacterRecord_82472B58(char* pThis, unsigned char* pRecord);
typedef char* (*SessionSubVfn_t)(void* pThis);
typedef unsigned int (*SessionIdVfn_t)(void* pThis);

// retail 8257A128
unsigned int cNetPlayerSession_GetSubId_8257A128(void* pSub) // PROVISIONAL name
{
    char* p = (*(SessionSubVfn_t**)pSub)[8](pSub);
    if (p)
    {
        p += 0x18;
        return (*(SessionIdVfn_t**)p)[1](p);
    }
    return 0;
}
extern void cNetPlayerSession_BuildBaseRecord_82472228(char* pThis, unsigned char* pRecord);
extern void sub_822BAA70(void* pObj, float* pQuat);           // retail 822BAA70, declared only
extern void* sub_823931A8(void* pGOM, void* pClass);          // GOM::cGameObjectManager::SpawnableBaseClassOf, retail 823931A8
extern void* g_pGameObjectManager_82DE267C;                   // DAT_82DE267C
extern int* g_pExpectedClass_830A33AC;                        // DAT_830A33AC
extern void* sub_8246D978(void* pList);                       // retail 8246D978 (appends a node), declared only
extern const char g_sFile_820AE180[];                          // retail 820AE180 (source file string)
extern const char g_vtbl_820AE2D8[];                           // retail 820AE2D8
extern const char g_vtbl_820AE210[];                           // retail 820AE210
extern const unsigned char g_vDefault_8306F480[16];            // retail 8306F480 (default vector)
extern void* sub_822A30D8(char* p);                          // retail 822A30D8, declared only
extern void cNetPlayerSession_BuildMoveRecord_82472588(char* pThis, unsigned char* pRecord);
extern int sub_824671A0(void* pComm);                      // retail 824671A0 (comm time), declared only

// 82473F58 - PROVISIONAL name: when the session block is clear and the session is in state 1/2 with a linked peer session, sends the 0x96 record (9 bytes: both ids), advances the sent counter and optionally marks the peer (+0x1D, +0x23).
void cNetPlayerSession_SendLinkRecord_82473F58(char* pThis, char* pArg, unsigned char bMark)
{
    if (g_pSessionBlock_82DE3EA8 != 0)
        return;
    int nState = *(int*)(pThis + 0x44);
    bool bActive;
    if (nState == 1 || nState == 2)
        bActive = true;
    else
        bActive = false;
    if (!bActive)
        return;
    char* pPeer = *(char**)(pArg + 0xC4);
    if (pPeer == 0)
        return;
    unsigned char rec[9];
    unsigned char ret[8];
    rec[0] = 0x96;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    *(unsigned int*)(rec + 5) = *(unsigned int*)(pPeer + 0x30) & 0xFFFF;
    cNetComm_SendToAll_824681E0(ret, g_pSessionComm_82DE3EA0, 1, *(unsigned int*)(pThis + 0x30) & 0xFFFF, rec, 9);
    *(int*)(pThis + 4) += 9;
    if (bMark != 0) {
        pPeer[0x1D] = 1;
        pPeer[0x23] = (*(char**)(g_pSessionComm_82DE3EA0 + 0x328))[0x50];
    }
}

namespace Cmd { extern bool sub_8231FEF0(cCommandProcessor* pProcessor, const wchar_t* pLine, int a3, int a4, int a5, int a6); } // retail 8231FEF0, declared only

// 82470BA8 - PROVISIONAL name: looks up the player object by unique id and, when the command processor exists, feeds it pText with the player's console target (+0xAB8).
void cNetPlayerSession_ExecuteCommandForPlayer_82470BA8(char* pThis, int nUniqueID, void* pText)
{
    char* pObj = sub_82391680(nUniqueID, g_pClass_cPlayer);
    if (pObj != 0) {
        if (Cmd::g_pCommandProcessor != 0) {
            Cmd::sub_8231FEF0(Cmd::g_pCommandProcessor, (const wchar_t*)pText, (int)(pObj + 0xAB8), nUniqueID, 1, 1);
        }
    }
}

// 82470F18 - PROVISIONAL name: registers a peer entry: appends a node to the list at +0x2A0 (8246D978), stores its index (position in the +0xD8 table, 0x18-byte stride), allocates a 0x9C-byte peer object (one of two vtables depending on bFlag), links it to the node, notifies it through vtable +0x1C and stores the type/flag/value in the node.
void* cNetPlayerSession_AddPeerEntry_82470F18(char* pThis, unsigned char nType, unsigned char bFlag, unsigned int nValue)
{
    typedef void (*NotifyVfn_t)(void* pRetOut, void* pThis);
    char* pNode = (char*)sub_8246D978(pThis + 0x2A0);
    char* pFound = 0;
    for (char* pIter = *(char**)(pThis + 0x2A8); pIter != 0; pIter = *(char**)(pIter + 4)) {
        if (pIter + 8 == pNode) {
            pFound = pIter;
            break;
        }
    }
    // ORIGINAL BUG: pFound is null when the node is not in the list, giving a garbage index
    *(int*)pNode = (int)(pFound - *(char**)(pThis + 0xD8)) / 0x18;
    char* pPeer;
    if (bFlag != 0) {
        pPeer = (char*)operator new(0x9C, eMem_Default, g_sFile_820AE180, 0x41);
        if (pPeer != 0) {
            *(int*)(pPeer + 4) = 0;
            *(int*)(pPeer + 0x28) = 0;
            *(const void**)pPeer = g_vtbl_820AE2D8;
        }
    } else {
        pPeer = (char*)operator new(0x9C, eMem_Default, g_sFile_820AE180, 0x4D);
        if (pPeer != 0) {
            *(int*)(pPeer + 4) = 0;
            *(int*)(pPeer + 0x28) = 0;
            *(const void**)pPeer = g_vtbl_820AE210;
        }
    }
    pPeer[0x50] = (char)*(int*)pNode;
    *(char**)(pNode + 4) = pPeer;
    int aTmp[4];
    ((NotifyVfn_t)(*(void***)pPeer)[0x1C / 4])(aTmp, pPeer);
    *(unsigned int*)(pNode + 0xC) = nValue;
    pNode[8] = (char)nType;
    pNode[9] = (char)bFlag;
    return pPeer;
}

// 82471118 - PROVISIONAL name: deleting destructor: installs the final vtables (820AE320, secondary 820AE390 at +0x7C and 820AE394 at +0x84), runs the base destructor 82468AA8 and releases the object's memory block when bit 0 of nFlags is set.
extern void Dtor_82468AA8(void* pThis); // retail 82468AA8
extern const char g_vtbl_820AE320[];    // retail 820AE320
extern const char g_vtbl_820AE390[];    // retail 820AE390
extern const char g_vtbl_820AE394[];    // retail 820AE394
void* cNetPlayerSession_DeletingDtor_82471118(char* pThis, unsigned int nFlags)
{
    *(const void**)pThis = g_vtbl_820AE320;
    *(const void**)(pThis + 0x7C) = g_vtbl_820AE390;
    *(const void**)(pThis + 0x84) = g_vtbl_820AE394;
    Dtor_82468AA8(pThis);
    if ((nFlags & 1) != 0) {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    return pThis;
}

// 82471390 - PROVISIONAL name: resets the session after the base reset (824634D8): state 1, mode 3, clears the pending/receive state and the 16 per-peer counters at +0x328 and loads the default 16-byte vector into +0x2B0.
void cNetPlayerSession_Reset_82471390(char* pThis)
{
    sub_824634D8(pThis);
    *(int*)(pThis + 0x48) = 3;
    *(int*)(pThis + 0x2F8) = 0;
    *(int*)(pThis + 0x44) = 1;
    *(int*)(pThis + 0x2E0) = 0;
    pThis[0x300] = 0;
    *(int*)(pThis + 0x2E4) = 0;
    pThis[0x305] = 0;
    *(int*)(pThis + 0x2A0) = 0;
    pThis[0x304] = 0;
    *(int*)(pThis + 0x2E8) = 0;
    memcpy(pThis + 0x2B0, g_vDefault_8306F480, 16);
    pThis[0x307] = 0;
    pThis[0x308] = 0;
    *(int*)(pThis + 0x30C) = 0;
    *(int*)(pThis + 0x310) = 0;
    *(int*)(pThis + 0x314) = 0;
    *(int*)(pThis + 0x318) = 0;
    *(int*)(pThis + 0x31C) = 0;
    *(int*)(pThis + 0x320) = 0;
    *(int*)(pThis + 0x324) = 0;
    for (int i = 0; i < 16; i++)
        ((int*)(pThis + 0x328))[i] = 0;
    pThis[0x301] = 0;
    pThis[0x302] = 0;
    pThis[0x303] = 0;
    *(int*)(pThis + 0x2F4) = 0;
    *(int*)(pThis + 0x2FC) = 0;
    pThis[0x309] = 0;
    pThis[0x22] = 1;
}

// 82471788 - PROVISIONAL name: when the session block is clear, sends the 0x0B info record (0x69 bytes, type 1): ids, the owner's +0xBC entry (or the default), a 0x1F-byte name copied from the owner's +0x98 entry and a string built by 82462D98.
void cNetPlayerSession_SendInfoRecord0B_82471788(int* pRet, char* pThis, void* pComm)
{
    if (g_pSessionBlock_82DE3EA8 != 0) {
        *pRet = g_nSessionOk_8309153C;
        return;
    }
    unsigned char rec[0x69];
    char aTmp[0x60];
    int aRet[2];
    char* pObj = *(char**)(pThis + 0x40);
    rec[0] = 0x0B;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    unsigned int* pDefault = *(unsigned int**)(pObj + 0xBC);
    if (pDefault == 0)
        pDefault = &g_u_82C3E470;
    *(unsigned int*)(rec + 5) = *pDefault;
    *(unsigned int*)(rec + 9) = (unsigned char)pThis[0x26];
    *(unsigned int*)(rec + 0xD) = (unsigned char)pThis[0x23];
    sub_82AB6918((char*)(rec + 0x19), *(char**)(*(char**)(pObj + 0x98) + 0x34), 0x1F);
    rec[0x38] = 0;
    sub_8213C980(aTmp, ((void* (*)(void*))(*(void***)*(char**)(pThis + 0x40))[0x150 / 4])(*(char**)(pThis + 0x40)));
    sub_82462D98(aTmp, (char*)(rec + 0x39));
    sub_82465478(aRet, pComm, 1, 0x0B, rec, 0x69);
    *pRet = aRet[0];
    *(int*)(pThis + 4) += 0x69;
}

// 824718D0 - PROVISIONAL name: per-type check (types 2-8) of whether a received record is out of date: type 2 compares five bytes of the record (+5, stride 4) with the local object's vtable +0x4CC values when in state 1/2; type 3 is always stale; type 6 forwards to vtable +0x84; type 8 is true in state 1/2; others are false.
int cNetPlayerSession_IsTypeStale_824718D0(char* pThis, unsigned char nType, char* pRequest)
{
    typedef int (*SlotVfn_t)(void* pThis, int nIndex);
    typedef int (*ForwardVfn_t)(void* pThis, void* pRequest);
    char* pObj = *(char**)(pThis + 0x40);
    int nState;
    switch (nType) {
    case 2:
        nState = *(int*)(pThis + 0x44);
        if (nState == 1 || nState == 2) {
            int* pExpected = (int*)(*(char**)(pRequest + 0x14) + 5);
            for (int i = 0; i < 5; i++) {
                if ((signed char)((SlotVfn_t)(*(void***)pObj)[0x4CC / 4])(pObj, i) != *pExpected)
                    return 1;
                pExpected++;
            }
        }
        return 0;
    case 3:
        return 1;
    case 5:
        // retail computes (state == 4) here but returns 0
        return 0;
    case 6:
        return ((ForwardVfn_t)(*(void***)pThis)[0x84 / 4])(pThis, pRequest);
    case 8:
        nState = *(int*)(pThis + 0x44);
        return (nState == 1 || nState == 2) ? 1 : 0;
    default:
        return 0;
    }
}

// 82471A18 - PROVISIONAL name: in state 4, returns true when the last received 0x6F record (request buffer +0x14) no longer matches the local object (ids at +5, slot values at +0x11/+0x15/+0x19, value at +0xD); false when it matches or the object is not ready.
static int cNetPlayerSession_SlotValue(char* pSlot);
bool cNetPlayerSession_IsRecordStale_82471A18(char* pThis, char* pRequest)
{
    char* pObj = *(char**)(pThis + 0x40);
    if (*(int*)(pThis + 0x44) != 4)
        return false;
    char* pRec = *(char**)(pRequest + 0x14);
    if (sub_822A30D8(pObj) == 0)
        return false;
    char* pSub = *(char**)(pObj + 0x1420);
    if (*(int*)(pRec + 5) != *(int*)(pObj + 0x13E8))
        return true;
    char* pPart = pSub + 0x10;
    if (*(int*)(pRec + 0x11) != cNetPlayerSession_SlotValue(pPart + 0xF8))
        return true;
    if (*(int*)(pRec + 0x15) != cNetPlayerSession_SlotValue(pPart + 0x108))
        return true;
    if (*(int*)(pRec + 0x19) != cNetPlayerSession_SlotValue(pPart + 0x11C))
        return true;
    if (*(unsigned int*)(pRec + 0xD) != cNetPlayerSession_GetSubId_8257A128(pSub))
        return true;
    return false;
}

// 82471B98 - PROVISIONAL name: fills the 0x68 state record from the local object: session id, position (vtable +0xB4), orientation (+0x284), the pending-state byte/ids derived from the flag byte +0x1551 (bits 4, 3, 5) and the +0x4D8 value at +0x2F.
void cNetPlayerSession_BuildStateRecord_82471B98(char* pThis, unsigned char* pRec)
{
    typedef unsigned int (*VfnU_t)(void* pThis);
    typedef void (*VfnP_t)(void* pThis, float* pValue);
    char* pObj = *(char**)(pThis + 0x40);
    float vPos[3];
    float vRot[4];
    pRec[0] = 0x68;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    unsigned int nValue = ((VfnU_t)(*(void***)pObj)[0x4D8 / 4])(pObj);
    float fZero = g_f820722DC;
    vPos[0] = fZero;
    *(unsigned int*)(pRec + 0x2F) = nValue;
    vPos[1] = fZero;
    vPos[2] = fZero;
    ((VfnP_t)(*(void***)pObj)[0xB4 / 4])(pObj, vPos);
    *(float*)(pRec + 9) = vPos[0];
    *(float*)(pRec + 0xD) = vPos[1];
    *(float*)(pRec + 0x11) = vPos[2];
    ((VfnP_t)(*(void***)pObj)[0x284 / 4])(pObj, vRot);
    *(float*)(pRec + 0x15) = vRot[0];
    *(float*)(pRec + 0x19) = vRot[1];
    *(float*)(pRec + 0x1D) = vRot[2];
    *(float*)(pRec + 0x21) = vRot[3];
    if ((pObj[0x1551] & 0x10) != 0) {
        bool bFlag = ((pObj[0x1551] & 0x10) != 0) ? ((pObj[0x1551] & 0x08) != 0) : false;
        pRec[0x25] = bFlag ? 1 : 2;
        *(unsigned int*)(pRec + 0x26) = *(unsigned int*)(*(char**)(*(char**)(pObj + 0x15CC) + 0xC4) + 0x30) & 0xFFFF;
    } else {
        pRec[0x25] = 0;
    }
    if ((pObj[0x1551] & 0x20) != 0) {
        pRec[0x2A] = 1;
        *(unsigned int*)(pRec + 0x2B) = *(unsigned int*)(*(char**)(*(char**)(pObj + 0x15D4) + 0xC4) + 0x30) & 0xFFFF;
    } else {
        pRec[0x2A] = 0;
    }
}

// 82471D80 - PROVISIONAL name: builds the state record (82471B98) on the stack, sends it (0x33 bytes, type 1) and bumps the session byte counter at +4.
void cNetPlayerSession_SendStateRecord_82471D80(int* pRet, char* pThis, void* pComm)
{
    unsigned char rec[0x40];
    int aTmp[2];
    cNetPlayerSession_BuildStateRecord_82471B98(pThis, rec);
    sub_82465478(aTmp, pComm, 1, rec[0], rec, 0x33);
    *pRet = aTmp[0];
    *(int*)(pThis + 4) += 0x33;
}

// 82471DE0 - PROVISIONAL name: dispatches a send type (0-7) to the matching virtual of the session (+0x60, +0x64, +0x6C, +0x68, +0x70, +0x74, +0x78, +0x7C); any other type returns the session-ok value.
void cNetPlayerSession_DispatchSend_82471DE0(int* pRet, char* pThis, unsigned char nType, void* pArg1, void* pArg2)
{
    typedef void (*SendVfn_t)(int* pRet, char* pThis, void* pA, void* pB);
    void** vtbl = *(void***)pThis;
    switch (nType) {
    case 0: ((SendVfn_t)vtbl[0x60 / 4])(pRet, pThis, pArg2, pArg1); break;
    case 1: ((SendVfn_t)vtbl[0x64 / 4])(pRet, pThis, pArg2, pArg1); break;
    case 2: ((SendVfn_t)vtbl[0x6C / 4])(pRet, pThis, pArg2, pArg1); break;
    case 3: ((SendVfn_t)vtbl[0x68 / 4])(pRet, pThis, pArg2, pArg1); break;
    case 4: ((SendVfn_t)vtbl[0x70 / 4])(pRet, pThis, pArg2, pArg1); break;
    case 5: ((SendVfn_t)vtbl[0x74 / 4])(pRet, pThis, pArg2, pArg1); break;
    case 6: ((SendVfn_t)vtbl[0x78 / 4])(pRet, pThis, pArg2, pArg1); break;
    case 7: ((SendVfn_t)vtbl[0x7C / 4])(pRet, pThis, pArg2, pArg1); break;
    default: *pRet = g_nSessionOk_8309153C; break;
    }
}

extern unsigned char sub_8247B3A0(float* pA, float* pB); // retail 8247B3A0 (quaternion compare), declared only

// 82471F28 - PROVISIONAL name: decides whether a received state record should be applied: rejects when there is no local object, when the sender is the local player (per session mode 2/3), or when position and orientation are unchanged (records 0x3E8 in +0xC after one repeat). Sets pRec+8 to 1 when the object changed, else to 0 with +0xC = 0x64. Returns true when handled.
bool cNetPlayerSession_ShouldApplyRecord_82471F28(char* pThis, char* pArg, char* pRec)
{
    typedef unsigned char (*VfnB_t)(void* pThis);
    typedef void (*VfnP_t)(void* pThis, float* pValue);
    __declspec(align(16)) float vCur[4];
    __declspec(align(16)) float vCurQ[4];
    __declspec(align(16)) float vNewQ[4];
    __declspec(align(16)) float vCmp[4];
    float vPos[3];
    float vNewPos[3];
    char* pObj = *(char**)(pThis + 0x40);
    char* pPayload;
    unsigned char bChanged;
    if (pObj == 0)
        return false;
    pPayload = *(char**)(pRec + 0x14);
    if (((VfnB_t)(*(void***)pArg)[0x10 / 4])(pArg) != 0) {
        char* pComm = g_pSessionComm_82DE3EA0;
        int nMode = *(int*)(pComm + 0x14);
        if ((nMode == 2 || nMode == 3) && *(unsigned char*)pRec != 0) {
            char* pLocal = *(char**)(pComm + 0x328);
            if (pLocal == 0 || (unsigned char)pLocal[0x50] != (unsigned char)pThis[0x23])
                return false;
        } else if ((unsigned char)pArg[0x50] == (unsigned char)pThis[0x23]) {
            return false;
        }
    }
    vPos[0] = vPos[1] = vPos[2] = g_f820722DC;
    vNewPos[0] = *(float*)(pPayload + 9);
    vNewPos[1] = *(float*)(pPayload + 0xD);
    vNewPos[2] = *(float*)(pPayload + 0x11);
    vNewQ[0] = *(float*)(pPayload + 0x15);
    vNewQ[1] = *(float*)(pPayload + 0x19);
    vNewQ[2] = *(float*)(pPayload + 0x1D);
    vNewQ[3] = *(float*)(pPayload + 0x21);
    ((VfnP_t)(*(void***)pObj)[0x284 / 4])(pObj, vCurQ);
    ((VfnP_t)(*(void***)pObj)[0xB4 / 4])(pObj, vPos);
    bChanged = 0;
    if (!(vPos[0] == vNewPos[0] && vPos[1] == vNewPos[1] && vPos[2] == vNewPos[2])) {
        bChanged = 1;
    } else {
        vCmp[0] = vNewQ[0]; vCmp[1] = vNewQ[1]; vCmp[2] = vNewQ[2]; vCmp[3] = vNewQ[3];
        if (sub_8247B3A0(vCurQ, vCmp) == 0)
            bChanged = 1;
    }
    if ((pObj[0xBB] & 1) == 0)
        bChanged = 0;
    if (bChanged == 0) {
        if (*(unsigned short*)(pRec + 0xC) == 0x3E8)
            return false;
        *(unsigned short*)(pRec + 0xC) = 0x3E8;
        *(int*)(pRec + 8) = 1;
    } else {
        *(unsigned short*)(pRec + 0xC) = 0x64;
        *(int*)(pRec + 8) = 0;
    }
    return true;
}

// 82472228 - PROVISIONAL name: fills the 0x64 full-state record (0x55 bytes) from the local object: session id, time, position, orientation, velocity, a second orientation (822BAA70), a vector at +0x770 and the two ids at +0x13E8/+0x13EC.
void cNetPlayerSession_BuildBaseRecord_82472228(char* pThis, unsigned char* pRec)
{
    typedef unsigned int (*VfnU_t)(void* pThis);
    typedef void (*VfnP_t)(void* pThis, float* pValue);
    char* pObj = *(char**)(pThis + 0x40);
    float vPos[3];
    float vRot[4];
    float vVel[3];
    float vQuat[4];
    pRec[0] = 0x64;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    *(unsigned int*)(pRec + 0x25) = ((VfnU_t)(*(void***)pObj)[0x4D8 / 4])(pObj);
    float fZero = g_f820722DC;
    vPos[0] = fZero;
    vPos[1] = fZero;
    vPos[2] = fZero;
    ((VfnP_t)(*(void***)pObj)[0xB4 / 4])(pObj, vPos);
    *(float*)(pRec + 9) = vPos[0];
    *(float*)(pRec + 0xD) = vPos[1];
    *(float*)(pRec + 0x11) = vPos[2];
    ((VfnP_t)(*(void***)pObj)[0x284 / 4])(pObj, vRot);
    *(float*)(pRec + 0x15) = vRot[0];
    *(float*)(pRec + 0x19) = vRot[1];
    *(float*)(pRec + 0x1D) = vRot[2];
    *(float*)(pRec + 0x21) = vRot[3];
    vVel[0] = fZero;
    vVel[1] = fZero;
    vVel[2] = fZero;
    ((VfnP_t)(*(void***)pObj)[0x178 / 4])(pObj, vVel);
    *(float*)(pRec + 0x29) = vVel[0];
    *(float*)(pRec + 0x2D) = vVel[1];
    *(float*)(pRec + 0x31) = vVel[2];
    sub_822BAA70(pObj, vQuat);
    *(float*)(pRec + 0x35) = vQuat[0];
    *(float*)(pRec + 0x39) = vQuat[1];
    *(float*)(pRec + 0x3D) = vQuat[2];
    *(float*)(pRec + 0x41) = vQuat[3];
    *(int*)(pRec + 5) = sub_824671A0(g_pSessionComm_82DE3EA0);
    // retail loads the 16-byte vector at +0x770 (lvx128) and stores its x and z lanes
    *(float*)(pRec + 0x45) = *(float*)(pObj + 0x770);
    *(float*)(pRec + 0x49) = *(float*)(pObj + 0x778);
    *(unsigned int*)(pRec + 0x4D) = *(unsigned int*)(pObj + 0x13E8);
    *(unsigned int*)(pRec + 0x51) = *(unsigned int*)(pObj + 0x13EC);
}

// 82472440 - PROVISIONAL name: when this session's vtable +0x88 accepts the peer, builds the record in place (+0x368, via 82472228) and, if the local object's linked class resolves to the expected spawnable base class, sends it (0x55 bytes, type 0) and bumps the per-peer counter at +0x328[peer +0x50].
void cNetPlayerSession_SendBaseRecord_82472440(int* pRet, char* pThis, char* pComm, char* pRequest)
{
    typedef unsigned int (*AcceptVfn_t)(void* pThis, void* pComm, void* pRequest);
    typedef void* (*ClassVfn_t)(void* pThis);
    int nResult = g_nSessionOk_8309153C;
    char* pObj = *(char**)(pThis + 0x40);
    if ((unsigned char)((AcceptVfn_t)(*(void***)pThis)[0x88 / 4])(pThis, pComm, pRequest) == 0) {
        *pRet = g_nSessionOk_8309153C;
        return;
    }
    unsigned char* pRec = (unsigned char*)(pThis + 0x368);
    cNetPlayerSession_BuildBaseRecord_82472228(pThis, pRec);
    char* pLink = *(char**)(pObj + 0x141C);
    if (pLink != 0 && pLink - 0x20 != 0) {
        char* pTarget = *(char**)(pObj + 0x141C);
        pTarget = (pTarget != 0) ? pTarget - 0x20 : 0;
        char* pIface = pTarget + 0x34;
        int* pExpected = g_pExpectedClass_830A33AC;
        void* pClassRef = ((ClassVfn_t)(**(void***)pIface))(pIface);
        int* pBase = (int*)sub_823931A8(g_pGameObjectManager_82DE267C, pClassRef);
        if (pBase == 0)
            pBase = (int*)&g_u_82C3E470;
        if (*pBase == *pExpected) {
            int aTmp[2];
            sub_82465478(aTmp, pComm, 0, pRec[0], pRec, 0x55);
            nResult = aTmp[0];
            *(int*)(pThis + 4) += 0x55;
            ((int*)(pThis + 0x328))[(unsigned char)pComm[0x50]] += 1;
        }
    }
    *pRet = nResult;
}

// 82472588 - PROVISIONAL name: fills the 0x65 movement record (0x35 bytes) from the local object: session id, time, position (vtable +0xB4), orientation (+0x284), velocity (+0x178) and a value from vtable +0x4D8 at +0x31.
void cNetPlayerSession_BuildMoveRecord_82472588(char* pThis, unsigned char* pRec)
{
    typedef unsigned int (*VfnU_t)(void* pThis);
    typedef void (*VfnP_t)(void* pThis, float* pValue);
    char* pObj = *(char**)(pThis + 0x40);
    float vPos[3];
    float vRot[4];
    float vVel[3];
    pRec[0] = 0x65;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    *(unsigned int*)(pRec + 0x31) = ((VfnU_t)(*(void***)pObj)[0x4D8 / 4])(pObj);
    int nNow = sub_824671A0(g_pSessionComm_82DE3EA0);
    float fZero = g_f820722DC;
    vPos[0] = fZero;
    *(int*)(pRec + 5) = nNow;
    vPos[1] = fZero;
    vPos[2] = fZero;
    ((VfnP_t)(*(void***)pObj)[0xB4 / 4])(pObj, vPos);
    *(float*)(pRec + 9) = vPos[0];
    *(float*)(pRec + 0xD) = vPos[1];
    *(float*)(pRec + 0x11) = vPos[2];
    ((VfnP_t)(*(void***)pObj)[0x284 / 4])(pObj, vRot);
    *(float*)(pRec + 0x15) = vRot[0];
    *(float*)(pRec + 0x19) = vRot[1];
    *(float*)(pRec + 0x1D) = vRot[2];
    *(float*)(pRec + 0x21) = vRot[3];
    vVel[0] = fZero;
    vVel[1] = fZero;
    vVel[2] = fZero;
    ((VfnP_t)(*(void***)pObj)[0x178 / 4])(pObj, vVel);
    *(float*)(pRec + 0x25) = vVel[0];
    *(float*)(pRec + 0x29) = vVel[1];
    *(float*)(pRec + 0x2D) = vVel[2];
}

// 82472710 - PROVISIONAL name: when the local object's flag byte +0x234D has bit 7 set, builds the 0x65 record in place (+0x3BD, via 82472588), sends it (0x35 bytes) and bumps the per-peer send counter at +0x328[peer +0x50].
void cNetPlayerSession_SendRecord65_82472710(int* pRet, char* pThis, char* pComm, char* pRequest)
{
    *pRet = g_nSessionOk_8309153C;
    if ((*(unsigned char*)(*(char**)(pThis + 0x40) + 0x234D) & 0x80) != 0) {
        unsigned char* pRec = (unsigned char*)(pThis + 0x3BD);
        int aTmp[2];
        cNetPlayerSession_BuildMoveRecord_82472588(pThis, pRec);
        sub_82465478(aTmp, pComm, *(unsigned int*)(pRequest + 8) & 0xFF, 0x65, pRec, 0x35);
        *(int*)(pThis + 4) += 0x35;
        *pRet = aTmp[0];
        ((int*)(pThis + 0x328))[(unsigned char)pComm[0x50]] += 1;
    }
}

// 824727B8 - PROVISIONAL name: when the local object's interface (+0x18) vtable +0x08 is true, sends the 0x70 record (0xA bytes, built in place at +0x3F2) and bumps the per-peer send counter at +0x328[peer +0x50].
void cNetPlayerSession_SendRecord70_824727B8(int* pRet, char* pThis, char* pComm, char* pRequest)
{
    typedef unsigned int (*IfaceVfn_t)(void* pThis);
    char* pIface = *(char**)(pThis + 0x40) + 0x18;
    *pRet = g_nSessionOk_8309153C;
    if ((unsigned char)((IfaceVfn_t)(*(void***)pIface)[2])(pIface) != 0) {
        unsigned char* pRec = (unsigned char*)(pThis + 0x3F2);
        int aTmp[2];
        pRec[0] = 0x70;
        *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
        sub_82465478(aTmp, pComm, *(unsigned int*)(pRequest + 8) & 0xFF, 0x70, pRec, 0xA);
        *(int*)(pThis + 4) += 0xA;
        *pRet = aTmp[0];
        ((int*)(pThis + 0x328))[(unsigned char)pComm[0x50]] += 1;
    }
}

// 82472878 - PROVISIONAL name: sends the 0x6B record (0x1A bytes; only the id and session id are filled) from the request's buffer (+0x14).
void cNetPlayerSession_SendRecord6B_82472878(int* pRet, char* pThis, void* pComm, char* pRequest)
{
    unsigned char* pRec = *(unsigned char**)(pRequest + 0x14);
    int aTmp[2];
    pRec[0] = 0x6B;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    // ORIGINAL BUG: bytes 5..0x19 of the 0x1A-byte record are never filled
    sub_82465478(aTmp, pComm, *(unsigned int*)(pRequest + 8) & 0xFF, 0x6B, pRec, 0x1A);
    *(int*)(pThis + 4) += 0x1A;
    *pRet = g_nSessionOk_8309153C;
}

// 82472900 - PROVISIONAL name: sends the 0x6A record (0x13 bytes: session id + the local object's float at +0x190) when that float differs from the one already in the request buffer; skipped for local peers that match this session (unless forced) and for remote peers when the request byte +1 is set.
void cNetPlayerSession_SendFloatRecord_82472900(int* pRet, char* pThis, char* pComm, char* pRequest)
{
    typedef unsigned int (*PeerVfn_t)(void* pThis);
    bool bChanged = false;
    char* pObj = *(char**)(pThis + 0x40);
    if ((unsigned char)((PeerVfn_t)(*(void***)pComm)[0x10 / 4])(pComm) != 0) {
        if ((unsigned char)pThis[0x23] == (unsigned char)pComm[0x50] && (unsigned char)pRequest[1] == 0) {
            *pRet = 0;
            return;
        }
    } else if ((unsigned char)pRequest[1] != 0) {
        *pRet = 0;
        return;
    }
    unsigned char* pRec = *(unsigned char**)(pRequest + 0x14);
    if (*(float*)(pObj + 0x190) != *(float*)(pRec + 5))
        bChanged = true;
    if (bChanged) {
        int aTmp[2];
        pRec[0] = 0x6A;
        *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
        *(float*)(pRec + 5) = *(float*)(*(char**)(pThis + 0x40) + 0x190);
        sub_82465478(aTmp, pComm, *(unsigned int*)(pRequest + 8) & 0xFF, 0x6A, pRec, 0x13);
        *(int*)(pThis + 4) += 0x13;
    }
    *pRet = g_nSessionOk_8309153C;
}

// 82472A10 - PROVISIONAL name: forwards the prepared 0x69 record (0x35 bytes, request buffer +0x14) to the peer unless the peer is local (vtable +0x10 true and its +0x50 byte matches this session's +0x23).
void cNetPlayerSession_ForwardRecord69_82472A10(int* pRet, char* pThis, char* pComm, char* pRequest)
{
    typedef unsigned int (*PeerVfn_t)(void* pThis);
    if ((unsigned char)((PeerVfn_t)(*(void***)pComm)[0x10 / 4])(pComm) != 0
        && (unsigned char)pThis[0x23] == (unsigned char)pComm[0x50]) {
        *pRet = g_nSessionOk_8309153C;
        return;
    }
    int aTmp[2];
    sub_82465478(aTmp, pComm, *(unsigned int*)(pRequest + 8) & 0xFF, 0x69, *(void**)(pRequest + 0x14), 0x35);
    *(int*)(pThis + 4) += 0x35;
    *pRet = aTmp[0];
}

// 82472AB8 - PROVISIONAL name: clears the pending flags (+0x301/+0x302) and sends the 0x6C record (0xF bytes; only the id and session id are filled) from the request's buffer (+0x14).
void cNetPlayerSession_SendResetRecord_82472AB8(int* pRet, char* pThis, void* pComm, char* pRequest)
{
    unsigned char* pRec = *(unsigned char**)(pRequest + 0x14);
    pRec[0] = 0x6C;
    *pRet = g_nSessionOk_8309153C;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    pThis[0x301] = 0;
    pThis[0x302] = 0;
    int aTmp[2];
    // ORIGINAL BUG: bytes 5..0xE of the 0xF-byte record are never filled
    sub_82465478(aTmp, pComm, *(unsigned int*)(pRequest + 8) & 0xFF, pRec[0], pRec, 0xF);
    *(int*)(pThis + 4) += 0xF;
    *pRet = aTmp[0];
}

// 82472B58 - PROVISIONAL name: fills the 0x6F character record (0x1D+ bytes: session id, two object ids, sub-object value, flag byte and three slot values) from the session's local object.
static int cNetPlayerSession_SlotValue(char* pSlot)
{
    typedef int (*SlotVfn_t)(void* pThis);
    char* pLink = *(char**)pSlot;
    if (pLink != 0 && pLink - 0x20 != 0) {
        char* pTarget = *(char**)pSlot;
        pTarget = (pTarget != 0) ? pTarget - 0x20 : 0;
        char* pIface = pTarget + 0x18;
        return ((SlotVfn_t)(*(void***)pIface)[1])(pIface);
    }
    return 0;
}

void cNetPlayerSession_BuildCharacterRecord_82472B58(char* pThis, unsigned char* pRec)
{
    typedef unsigned int (*GetFlag_t)(void* pThis);
    char* pObj = *(char**)(pThis + 0x40);
    pRec[0] = 0x6F;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    char* pSub = *(char**)(pObj + 0x1420);
    *(unsigned int*)(pRec + 5) = *(unsigned int*)(pObj + 0x13E8);
    *(unsigned int*)(pRec + 9) = *(unsigned int*)(pObj + 0x13EC);
    *(unsigned int*)(pRec + 0xD) = cNetPlayerSession_GetSubId_8257A128(pSub);
    pRec[0x1D] = (unsigned char)((GetFlag_t)(*(void***)pSub)[0x74 / 4])(pSub);
    char* pPart = pSub + 0x10;
    *(int*)(pRec + 0x11) = cNetPlayerSession_SlotValue(pPart + 0xF8);
    *(int*)(pRec + 0x15) = cNetPlayerSession_SlotValue(pPart + 0x108);
    *(int*)(pRec + 0x19) = cNetPlayerSession_SlotValue(pPart + 0x11C);
}

// 82472CC8 - PROVISIONAL name: fills the 0x1E-byte record (via 82472B58, which asserts pCharacter->RetPlayer()) from the request's buffer (+0x14) and sends message 0x6F with the request's type byte (+8).
void cNetPlayerSession_SendCharacterRecord_82472CC8(int* pRet, char* pThis, void* pComm, char* pRequest)
{
    unsigned char* pRec = *(unsigned char**)(pRequest + 0x14);
    *pRet = g_nSessionOk_8309153C;
    cNetPlayerSession_BuildCharacterRecord_82472B58(pThis, pRec);
    int aTmp[2];
    sub_82465478(aTmp, pComm, *(unsigned int*)(pRequest + 8) & 0xFF, 0x6F, pRec, 0x1E);
    *(int*)(pThis + 4) += 0x1E;
    *pRet = aTmp[0];
}

// 82472D48 - PROVISIONAL name: dispatches a received message id (0x64..0xAE) to the session object's vtable handler slot via a 75-entry jump table; ids without a handler (or any id other than 0x68 when the object's type is not 1/2 and +0x1F is clear) just set *pRet = 1.
void cNetPlayerSession_DispatchMessage_82472D48(int* pRet, char* pThis, int nMsgId, int nArg3, int nArg4)
{
    typedef void (*VfnH_t)(int* pRet, char* pThis, int nArg4, int nArg3);
    int nType = *(int*)(pThis + 0x44);
    bool bNet = (nType == 1 || nType == 2);
    unsigned int nSlot;
    if (!bNet && *(unsigned char*)(pThis + 0x1F) == 0 && nMsgId != 0x68) {
        *pRet = 1;
        return;
    }
    switch (nMsgId) {
    case 0x64: nSlot = 0x90; break;
    case 0x65: nSlot = 0x94; break;
    case 0x68: nSlot = 0x8C; break;
    case 0x69: nSlot = 0xA0; break;
    case 0x6A: nSlot = 0x9C; break;
    case 0x6B: nSlot = 0x98; break;
    case 0x6C: nSlot = 0xA4; break;
    case 0x6D: nSlot = 0xD4; break;
    case 0x6F: nSlot = 0xA8; break;
    case 0x70: nSlot = 0xD8; break;
    case 0x71: nSlot = 0xAC; break;
    case 0x94: nSlot = 0xB0; break;
    case 0x95: nSlot = 0xB0; break;
    case 0x96: nSlot = 0xB4; break;
    case 0x97: nSlot = 0xB8; break;
    case 0x98: nSlot = 0xBC; break;
    case 0x99: nSlot = 0xC0; break;
    case 0x9A: nSlot = 0xC4; break;
    case 0x9B: nSlot = 0xC8; break;
    case 0x9C: nSlot = 0xCC; break;
    case 0x9D: nSlot = 0xD0; break;
    case 0xAE: nSlot = 0xDC; break;
    default:
        *pRet = 1;
        return;
    }
    ((VfnH_t)(*(void***)pThis)[nSlot / 4])(pRet, pThis, nArg4, nArg3);
}

// 82473108 - PROVISIONAL name: receive handler for a 0x33-byte state record: either stores a pending state byte/value (payload+0x25) or pushes position/orientation into the local object, stores the second pending pair (+0x2A) and applies the payload+0x2F value when the object's vtable +0xE4 is false.
void cNetPlayerSession_ApplyStateRecord_82473108(int* pRet, char* pArg, char* pPayload)
{
    typedef void (*VfnP_t)(void* pThis, float* pValue);
    typedef unsigned int (*VfnB_t)(void* pThis);
    typedef void (*VfnI_t)(void* pThis, int nValue);
    char* pObj = *(char**)(pArg + 0x40);
    *(int*)(pArg + 0x10) += 0x33;
    unsigned char nPending = (unsigned char)pPayload[0x25];
    if (nPending != 0) {
        pArg[0x300] = nPending;
        *(unsigned int*)(pArg + 0x2E4) = *(unsigned int*)(pPayload + 0x26);
    } else {
        float vPos[3];
        float vRot[4];
        vPos[0] = *(float*)(pPayload + 9);
        vPos[1] = *(float*)(pPayload + 0xD);
        vPos[2] = *(float*)(pPayload + 0x11);
        ((VfnP_t)(*(void***)pObj)[0xA4 / 4])(pObj, vPos);
        vRot[0] = *(float*)(pPayload + 0x15);
        vRot[1] = *(float*)(pPayload + 0x19);
        vRot[2] = *(float*)(pPayload + 0x1D);
        vRot[3] = *(float*)(pPayload + 0x21);
        ((VfnP_t)(*(void***)pObj)[0x280 / 4])(pObj, vRot);
    }
    if ((unsigned char)pPayload[0x2A] != 0) {
        pArg[0x304] = 1;
        *(unsigned int*)(pArg + 0x2E8) = *(unsigned int*)(pPayload + 0x2B);
    }
    if ((unsigned char)((VfnB_t)(*(void***)pObj)[0xE4 / 4])(pObj) == 0)
        ((VfnI_t)(*(void***)pObj)[0x4DC / 4])(pObj, *(int*)(pPayload + 0x2F));
    sub_82463AE8(pArg);
    *pRet = 1;
}

// 82473258 - PROVISIONAL name: receive handler for a movement-state record: stores the time offset, pushes position/orientation values into the local object via its vtable (+0xE4, +0xA4, +0x280), stores two ids and, when the object's +0xBB bit 0 is set and +0x1551 bit 4 is clear, applies a quaternion (822BA8E0) and the value at payload+0x25 (vtable +0x4DC).
void cNetPlayerSession_ApplyMoveRecord_82473258(int* pRet, char* pArg, char* pPayload)
{
    typedef void (*VfnV_t)(void* pThis);
    typedef void (*VfnP_t)(void* pThis, float* pValue);
    typedef void (*VfnI_t)(void* pThis, int nValue);
    char* pObj = *(char**)(pArg + 0x40);
    float vPos[3];
    float vRot[4];
    float vQuat[4];
    int nNow = sub_824671A0(g_pSessionComm_82DE3EA0);
    *(int*)(pArg + 0x2FC) = nNow - *(int*)(pPayload + 5);
    ((VfnV_t)(*(void***)pObj)[0xE4 / 4])(pObj);
    vPos[0] = *(float*)(pPayload + 9);
    vPos[1] = *(float*)(pPayload + 0xD);
    vPos[2] = *(float*)(pPayload + 0x11);
    ((VfnP_t)(*(void***)pObj)[0xA4 / 4])(pObj, vPos);
    vRot[0] = *(float*)(pPayload + 0x15);
    vRot[1] = *(float*)(pPayload + 0x19);
    vRot[2] = *(float*)(pPayload + 0x1D);
    vRot[3] = *(float*)(pPayload + 0x21);
    ((VfnP_t)(*(void***)pObj)[0x280 / 4])(pObj, vRot);
    *(unsigned int*)(pObj + 0x13E8) = *(unsigned int*)(pPayload + 0x4D);
    *(unsigned int*)(pObj + 0x13EC) = *(unsigned int*)(pPayload + 0x51);
    if ((pObj[0xBB] & 1) != 0 && (pObj[0x1551] & 0x10) == 0) {
        vQuat[0] = *(float*)(pPayload + 0x35);
        vQuat[1] = *(float*)(pPayload + 0x39);
        vQuat[2] = *(float*)(pPayload + 0x3D);
        vQuat[3] = *(float*)(pPayload + 0x41);
        sub_822BA8E0(pObj, vQuat);
        ((VfnI_t)(*(void***)pObj)[0x4DC / 4])(pObj, *(int*)(pPayload + 0x25));
        *pRet = 1;
        *(int*)(pArg + 0x30C) += 1;
        return;
    }
    *pRet = 1;
}

extern const float g_f8206F394;  // retail 8206F394 (blend weight)
extern const float g_f82071FE0;  // retail 82071FE0 (velocity-correction scale)
extern const float g_f8207047C;  // retail 8207047C (quaternion slerp factor)
extern const float g_f820EDBF0;  // retail 820EDBF0 (snap distance^2 threshold)
extern const float g_f82C62570;  // retail 82C62570 (1.0f-style base weight)

// 82473410 - PROVISIONAL name: receive handler for a position/orientation/velocity record. Stores the time offset; if the local object exists and its position is within the snap distance of the payload position, blends the position, corrects the velocity and slerps the orientation (vtable +0xA4/+0x174/+0x284/+0x280); otherwise snaps position, velocity and orientation directly.
void cNetPlayerSession_ApplyInterpRecord_82473410(int* pRet, char* pArg, char* pPayload)
{
    typedef void (*VfnS_t)(void* pRetV, void* pThis);
    typedef void (*VfnP_t)(void* pThis, float* pValue);
    __declspec(align(16)) float vCur[4];
    __declspec(align(16)) float vNew[4];
    __declspec(align(16)) float vQNew[4];
    __declspec(align(16)) float vVel[4];
    __declspec(align(16)) float vBlend[4];
    __declspec(align(16)) float vDiff[4];
    __declspec(align(16)) float vNewVel[4];
    __declspec(align(16)) float vQCur[4];
    __declspec(align(16)) float vT[4];
    __declspec(align(16)) float vQOut[4];
    char* pObj;
    float fZero = g_f820722DC;
    *(int*)(pArg + 0x10) += 0x35;
    *(int*)(pArg + 0x2FC) = sub_824671A0(g_pSessionComm_82DE3EA0) - *(int*)(pPayload + 5);
    pObj = *(char**)(pArg + 0x40);
    if (pObj) {
        vNew[0] = *(float*)(pPayload + 9);
        vNew[1] = *(float*)(pPayload + 0xD);
        vNew[2] = *(float*)(pPayload + 0x11);
        vQNew[0] = *(float*)(pPayload + 0x15);
        vQNew[1] = *(float*)(pPayload + 0x19);
        vQNew[2] = *(float*)(pPayload + 0x1D);
        vQNew[3] = *(float*)(pPayload + 0x21);
        vVel[0] = *(float*)(pPayload + 0x25);
        vVel[1] = *(float*)(pPayload + 0x29);
        vVel[2] = *(float*)(pPayload + 0x2D);
        vCur[0] = vCur[1] = vCur[2] = fZero;
        ((VfnS_t)(*(void***)pObj)[0xB4 / 4])(vCur, pObj);
        {
            float dx = vCur[0] - vNew[0];
            float dy = vCur[1] - vNew[1];
            float dz = vCur[2] - vNew[2];
            float fDist2 = dx * dx + dy * dy + dz * dz;
            if (fDist2 < g_f820EDBF0) {
                float fW = g_f8206F394;
                float fInv = g_f82C62570 - fW;
                vBlend[0] = vCur[0] * fInv + vNew[0] * fW;
                vBlend[1] = vCur[1] * fInv + vNew[1] * fW;
                vBlend[2] = vCur[2] * fInv + vNew[2] * fW;
                vDiff[0] = vNew[0] - vBlend[0];
                vDiff[1] = vNew[1] - vBlend[1];
                vDiff[2] = vNew[2] - vBlend[2];
                vNewVel[0] = vVel[0] + vDiff[0] * (g_f82C62570 * g_f82071FE0);
                vNewVel[1] = vVel[1] + vDiff[1] * (g_f82C62570 * g_f82071FE0);
                vNewVel[2] = vVel[2] + vDiff[2] * (g_f82C62570 * g_f82071FE0);
                ((VfnP_t)(*(void***)pObj)[0xA4 / 4])(pObj, vBlend);
                ((VfnP_t)(*(void***)pObj)[0x174 / 4])(pObj, vNewVel);
                ((VfnP_t)(*(void***)pObj)[0x284 / 4])(pObj, vQCur);
                vT[0] = vT[1] = vT[2] = vT[3] = g_f8207047C;
                *(XMVECTOR*)vQOut = XMQuaternionSlerpV(*(XMVECTOR*)vQCur, *(XMVECTOR*)vQNew, *(XMVECTOR*)vT);
                ((VfnP_t)(*(void***)pObj)[0x280 / 4])(pObj, vQOut);
            } else {
                ((VfnP_t)(*(void***)pObj)[0xA4 / 4])(pObj, vNew);
                ((VfnP_t)(*(void***)pObj)[0x174 / 4])(pObj, vVel);
                ((VfnP_t)(*(void***)pObj)[0x280 / 4])(pObj, vQNew);
            }
        }
    }
    *pRet = 1;
    *(int*)(pArg + 0x310) += 1;
}

// 82473760 - PROVISIONAL name: receive handler for a 0xA-byte record: only advances the read cursor.
void cNetPlayerSession_ApplyRecord_82473760(int* pRet, char* pArg)
{
    *pRet = 1;
    *(int*)(pArg + 0x10) += 0xA;
}

// 82473778 - PROVISIONAL name: receive handler for a 0x1A-byte record: only advances the read cursor.
void cNetPlayerSession_ApplyRecord_82473778(int* pRet, char* pArg)
{
    *pRet = 1;
    *(int*)(pArg + 0x10) += 0x1A;
}

// 82473790 - PROVISIONAL name: receive handler for a 0x13-byte record: stores the float at payload+5 into the local object (+0x190) and counts it (+0x318).
void cNetPlayerSession_ApplyFloatRecord_82473790(int* pRet, char* pArg, char* pPayload)
{
    char* pObj = *(char**)(pArg + 0x40);
    *pRet = 1;
    *(int*)(pArg + 0x10) += 0x13;
    *(float*)(pObj + 0x190) = *(float*)(pPayload + 5);
    *(int*)(pArg + 0x318) += 1;
}

// 824737C8 - PROVISIONAL name: receive handler for a 0xF-byte record: advances the read cursor and counts it (+0x320).
void cNetPlayerSession_ApplyCountedRecord_824737C8(int* pRet, char* pArg)
{
    int nCursor = *(int*)(pArg + 0x10) + 0xF;
    *pRet = 1;
    *(int*)(pArg + 0x10) = nCursor;
    *(int*)(pArg + 0x320) += 1;
}

// 824737F0 - PROVISIONAL name: receive handler for a 0x1E-byte record: stores two ids on the local object, re-targets its sub-object at the named game object, syncs the sub-object's flag byte (vtable +0x74/+0x94) and applies three payload values.
void cNetPlayerSession_ApplyTargetRecord_824737F0(int* pRet, char* pArg, char* pPayload)
{
    char* pObj = *(char**)(pArg + 0x40);
    *(int*)(pArg + 0x10) += 0x1E;
    char* pSub = *(char**)(pObj + 0x1420);
    *(unsigned int*)(pObj + 0x13E8) = *(unsigned int*)(pPayload + 5);
    *(unsigned int*)(pObj + 0x13EC) = *(unsigned int*)(pPayload + 9);
    char* pTarget = sub_82391680(*(int*)(pPayload + 0xD), (const void*)&g_u_82C3E470);
    sub_82576040(pSub, pTarget);
    sub_82576118();
    unsigned char bFlag = (unsigned char)pPayload[0x1D];
    typedef unsigned int (*GetFlag_t)(void* pThis);
    typedef void (*SetFlag_t)(void* pThis);
    void** vtbl = *(void***)pSub;
    if (((GetFlag_t)vtbl[0x74 / 4])(pSub) != bFlag)
        ((SetFlag_t)(*(void***)pSub)[0x94 / 4])(pSub);
    char* pPart = pSub + 0x10;
    pSub[0x7BD] = bFlag;
    sub_8257F008(pPart, *(int*)(pPayload + 0x11));
    sub_8257F110(pPart, *(int*)(pPayload + 0x15));
    sub_8257F218(pPart, *(int*)(pPayload + 0x19));
    *pRet = 1;
    *(int*)(pArg + 0x324) += 1;
}

// 824738D0 - PROVISIONAL name: receive handler for the 0x94/0x95 link record (9 bytes): finds the session entry named at payload+5, updates the local object's block and notifies the entry's first (0x94) or second (0x95) list slot; 0x94 also marks the entry (state 4, +0x1D, +0x23) when this session is in state 4.
void cNetPlayerSession_ApplyPeerRecord_824738D0(int* pRet, char* pArg, char* pPayload)
{
    *(int*)(pArg + 0x10) += 9;
    char* pEntry = 0;
    char* pNode = *(char**)(g_pSessionList_82D98EFC + 0xC);
    if (pNode != 0) {
        unsigned int nId = *(unsigned int*)(pPayload + 5);
        while ((*(unsigned int*)(*(char**)(pNode + 8) + 0x30) & 0xFFFF) != nId) {
            pNode = *(char**)(pNode + 4);
            if (pNode == 0)
                goto notFound;
        }
        pEntry = *(char**)(pNode + 8);
    }
notFound:
    unsigned char nType = (unsigned char)pPayload[0];
    char* pObj = *(char**)(pArg + 0x40);
    // ORIGINAL BUG: pEntry is null when no entry matches, and is dereferenced anyway
    char* pLinked = *(char**)(pEntry + 0x40);
    if (nType == 0x94) {
        cActionLink_Set_822D93D8(pObj + 0x1430, pLinked, 0);
        char* pTarget = *(char**)(pObj + 0x141C);
        pTarget = (pTarget != 0) ? pTarget - 0x20 : 0;
        int nSpan = (*(int*)(pLinked + 0xC30) - (int)(pLinked + 0xC30) - 0x10) & ~3;
        if (nSpan > 0) {
            void* pSlot = *(void**)(pLinked + 0xC40);
            if (pTarget != 0)
                sub_824DFB30(pSlot, pTarget);
            else
                sub_824DFA08(pSlot);
        }
        if (*(int*)(pArg + 0x44) == 4) {
            *(int*)(pEntry + 0x44) = 4;
            pEntry[0x1D] = 1;
            pEntry[0x23] = pArg[0x23];
        }
        *pRet = 1;
        return;
    }
    cActionLink_Set_822D93D8(pObj + 0x1430, pLinked, 1);
    char* pTarget = *(char**)(pObj + 0x141C);
    pTarget = (pTarget != 0) ? pTarget - 0x20 : 0;
    int nSpan = (*(int*)(pLinked + 0xC30) - (int)(pLinked + 0xC30) - 0x10) & ~3;
    if (nSpan > 4) {
        void* pSlot = *(void**)(pLinked + 0xC44);
        if (pTarget != 0)
            sub_824DFB30(pSlot, pTarget);
        else
            sub_824DFA08(pSlot);
    }
    *pRet = 1;
}

// 82473A50 - PROVISIONAL name: receive handler for a 9-byte record: finds the session entry named at payload+5, runs the local object's block routine, then marks the entry (state 3, +0x1D, +0x23).
void cNetPlayerSession_ApplyMarkRecord_82473A50(int* pRet, char* pArg, char* pPayload)
{
    *(int*)(pArg + 0x10) += 9;
    char* pEntry = 0;
    char* pNode = *(char**)(g_pSessionList_82D98EFC + 0xC);
    if (pNode != 0) {
        unsigned int nId = *(unsigned int*)(pPayload + 5);
        while ((*(unsigned int*)(*(char**)(pNode + 8) + 0x30) & 0xFFFF) != nId) {
            pNode = *(char**)(pNode + 4);
            if (pNode == 0)
                goto notFound;
        }
        pEntry = *(char**)(pNode + 8);
    }
notFound:
    cActionLink_Clear_822D9488(*(char**)(pArg + 0x40) + 0x1430);
    // ORIGINAL BUG: pEntry is null when no entry matches, and is written through anyway
    *(int*)(pEntry + 0x44) = 3;
    pEntry[0x1D] = 1;
    *pRet = 1;
    pEntry[0x23] = pArg[0x26];
}

// 82473B78 - PROVISIONAL name: receive handler for a 0x11-byte record: looks up the session entry named at payload+9 and hands its +0x40 object to the local object, then returns 1 when the entry named at payload+5 exists (else 2).
void cNetPlayerSession_ApplyLinkRecord_82473B78(int* pRet, char* pArg, char* pPayload)
{
    *(int*)(pArg + 0x10) += 0x11;
    char* pObj = *(char**)(pArg + 0x40);
    unsigned int nId = *(unsigned int*)(pPayload + 9);
    if (nId != 0) {
        char* pNode = *(char**)(g_pSessionList_82D98EFC + 0xC);
        if (pNode != 0) {
            while ((*(unsigned int*)(*(char**)(pNode + 8) + 0x30) & 0xFFFF) != nId) {
                pNode = *(char**)(pNode + 4);
                if (pNode == 0)
                    goto next;
            }
            char* pEntry = *(char**)(pNode + 8);
            if (pEntry != 0) {
                char* pLinked = *(char**)(pEntry + 0x40);
                if (pLinked != 0)
                    sub_82576040(*(void**)(pObj + 0x1420), pLinked);
            }
        }
    }
next:
    int nResult = 2;
    nId = *(unsigned int*)(pPayload + 5);
    if (nId != 0) {
        char* pNode = *(char**)(g_pSessionList_82D98EFC + 0xC);
        if (pNode != 0) {
            while ((*(unsigned int*)(*(char**)(pNode + 8) + 0x30) & 0xFFFF) != nId) {
                pNode = *(char**)(pNode + 4);
                if (pNode == 0)
                    goto done;
            }
            if (*(char**)(pNode + 8) != 0)
                nResult = 1;
        }
    }
done:
    *pRet = nResult;
}

// 82473C70 - PROVISIONAL name: receive handler for a 0x35-byte record: decodes the transform from the payload, applies it to the linked object's sub-object, flags it and stamps the receive time.
void cNetPlayerSession_ApplyTransformRecord_82473C70(int* pRet, char* pArg, char* pPayload)
{
    float m[16];
    *(int*)(pArg + 0x10) += 0x35;
    char* pObj = *(char**)(pArg + 0x40);
    if (pObj != 0) {
        float fZero = g_f820722DC;
        m[0] = g_f820722CC; m[1] = fZero; m[2] = fZero;
        m[4] = fZero; m[5] = g_f820722CC; m[6] = fZero;
        m[8] = fZero; m[9] = fZero; m[10] = g_f820722CC;
        sub_82462E60(pPayload + 5, m);
        char* pBlock = pObj + 0x1430;
        sub_822DB680(pBlock);
        char* pSub = *(char**)(pBlock + 0x104);
        sub_822BA7A0(pSub, m);
        *(float*)(pSub + 0x1080) = fZero;
        pSub[0x1085] = 1;
        *(float*)(pSub + 0x1090) = m[13];
        pSub[0x1086] = 1;
        int nTime = sub_824671A0(g_pSessionComm_82DE3EA0);
        pArg[0x303] = 1;
        *(int*)(pArg + 0x2F4) = nTime + 0x3E8;
    }
    *pRet = 1;
}

// 82473DB8 - PROVISIONAL name: when the session block is clear, sends the 0x98 record (0xD bytes, type 2: both ids) for the peer session.
void cNetPlayerSession_SendPeerRecord98_82473DB8(char* pThis, char* pArg)
{
    if (g_pSessionBlock_82DE3EA8 != 0)
        return;
    unsigned char rec[0xD];  // ORIGINAL BUG: last 4 bytes of the 0xD-byte record are never filled
    unsigned char ret[8];
    char* pPeer = *(char**)(pArg + 0xC4);
    rec[0] = 0x98;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    *(unsigned int*)(rec + 5) = *(unsigned int*)(pPeer + 0x30) & 0xFFFF;
    cNetComm_SendToAll_824681E0(ret, g_pSessionComm_82DE3EA0, 2, *(unsigned int*)(pThis + 0x30) & 0xFFFF, rec, 0xD);
    *(int*)(pThis + 4) += 0xD;
}

// 82473E60 - PROVISIONAL name: when the session block is clear and the session is in state 1/2, sends the 0x94 (bMark: also copies state/+0x1D/+0x23 into the peer session) or 0x95 record (9 bytes: both ids).
void cNetPlayerSession_SendPeerRecord_82473E60(char* pThis, char* pArg, unsigned char bMark)
{
    if (g_pSessionBlock_82DE3EA8 != 0)
        return;
    int nState = *(int*)(pThis + 0x44);
    bool bActive;
    if (nState == 1 || nState == 2)
        bActive = true;
    else
        bActive = false;
    if (!bActive)
        return;
    char* pPeer = *(char**)(pArg + 0xC4);
    unsigned char rec[9];
    unsigned char ret[8];
    if (bMark != 0) {
        rec[0] = 0x94;
        *(int*)(pPeer + 0x44) = nState;
        pPeer[0x1D] = 1;
        pPeer[0x23] = pThis[0x23];
    } else {
        rec[0] = 0x95;
    }
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    *(unsigned int*)(rec + 5) = *(unsigned int*)(pPeer + 0x30) & 0xFFFF;
    cNetComm_SendToAll_824681E0(ret, g_pSessionComm_82DE3EA0, 1, *(unsigned int*)(pThis + 0x30) & 0xFFFF, rec, 9);
    *(int*)(pThis + 4) += 9;
}

// 82474048 - PROVISIONAL name: when the session has flag +0x304 and its owner (+0x1F) is active, walks the session list (82D98EFC +0xC, next at +4) for the entry whose id (+0x30 & 0xFFFF) equals +0x2E8; if that entry is active and +0x314 is set, clears +0x304. Returns the session-ok value.
void cNetPlayerSession_UpdateLinkFlag_82474048(int* pRet, char* pThis)
{
    int aTmp[2];
    sub_824637D8(aTmp);
    if (pThis[0x304] != 0 && pThis[0x1F] != 0) {
        char* pNode = *(char**)(g_pSessionList_82D98EFC + 0xC);
        if (pNode != 0) {
            do {
                if ((*(unsigned int*)(*(char**)(pNode + 8) + 0x30) & 0xFFFF) == *(unsigned int*)(pThis + 0x2E8)) {
                    if (*(char**)(pNode + 8) != 0 && (*(char**)(pNode + 8))[0x1F] != 0 && *(int*)(pThis + 0x314) != 0) {
                        pThis[0x304] = 0;
                    }
                    break;
                }
                pNode = *(char**)(pNode + 4);
            } while (pNode != 0);
        }
    }
    *pRet = g_nSessionOk_8309153C;
}

// 82474118 - PROVISIONAL name: resets the session's link/state fields (+0x58..+0x80) to their initial values and bumps the byte at +0x25 by 3.
void cNetPlayerSession_ResetLinkState_82474118(int* pRet, char* pThis)
{
    *(int*)(pThis + 0x60) = 0;
    *(char*)(pThis + 0x65) = 0;
    *(short*)(pThis + 0x6C) = 0;
    *(int*)(pThis + 0x68) = 0;
    *(short*)(pThis + 0x7C) = 0;
    unsigned char nByte = *(unsigned char*)(pThis + 0x25);
    *(short*)(pThis + 0x5C) = 0xC8;
    *(int*)(pThis + 0x58) = 1;
    *(char*)(pThis + 0x64) = 1;
    *(int*)(pThis + 0x70) = 1;
    *(int*)(pThis + 0x80) = 1;
    *(int*)(pThis + 0x78) = 2;
    *(char*)(pThis + 0x25) = (char)(nByte + 3);
    *pRet = g_nSessionOk_8309153C;
}

// 82475BC8 - PROVISIONAL name: sets the flag byte at +0x2F4 on the session's local object (+0x40).
void cNetPlayerSession_SetLocalFlag_82475BC8(int* pRet, char* pArg)
{
    *(char*)(*(char**)(pArg + 0x40) + 0x2F4) = 1;
    *pRet = 1;
}

// 82475C38 - PROVISIONAL name: sends the 0xAC record (0x108 bytes: id + byte from the owner's +0x304) through the session comm; called by cGameSessionManager_CheckSession.
void cNetPlayerSession_SendOwnerRecord_82475C38(char* pThis)
{
    unsigned char rec[0x108];
    unsigned char ret[8];
    rec[0] = 0xAC;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    rec[0x105] = (unsigned char)*(unsigned int*)(*(char**)(pThis + 0x40) + 0x304);
    cNetComm_SendToAll_824681E0(ret, g_pSessionComm_82DE3EA0, 2, *(unsigned int*)(pThis + 0x30) & 0xFFFF, rec, 0x108);
    *(int*)(pThis + 4) += 0x108;
}

// 82475CC0 - PROVISIONAL name: sends the 0xAD record (5 bytes: id) to the session comm (state 1/2 -> broadcast type 2, else via the comm's +0x32C peer).
void cNetPlayerSession_SendStateRecordAD_82475CC0(char* pThis)
{
    unsigned char rec[8];
    unsigned char ret[8];
    int nState = *(int*)(pThis + 0x44);
    rec[0] = 0xAD;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    bool bBroadcast;
    if (nState == 1 || nState == 2)
        bBroadcast = true;
    else
        bBroadcast = false;
    if (bBroadcast) {
        cNetComm_SendToAll_824681E0(ret, g_pSessionComm_82DE3EA0, 2, *(unsigned int*)(pThis + 0x30) & 0xFFFF, rec, 5);
    } else {
        char* pPeer = *(char**)(g_pSessionComm_82DE3EA0 + 0x32C);
        if (pPeer != 0)
            sub_82467BF0(ret, g_pSessionComm_82DE3EA0, 0xAD, 2, *(int*)(pPeer + 0x58), rec, 5);
    }
    *(int*)(pThis + 4) += 5;
}

// 82475DD0 - PROVISIONAL name: resets the session's link/state fields (+0x58..+0xA0) to their initial values and bumps the byte at +0x25 by 6.
void cNetPlayerSession_ResetLinkStateFull_82475DD0(int* pRet, char* pArg)
{
    *(int*)(pArg + 0x58) = 1;
    *(char*)(pArg + 0x64) = 1;
    *(int*)(pArg + 0x70) = 1;
    *(int*)(pArg + 0x80) = 1;
    *(int*)(pArg + 0xA0) = 1;
    *(int*)(pArg + 0x98) = 1;
    *(int*)(pArg + 0x90) = 1;
    unsigned char nByte = *(unsigned char*)(pArg + 0x25);
    *(int*)(pArg + 0x60) = 0;
    *(short*)(pArg + 0x5C) = 0xC8;
    *(char*)(pArg + 0x65) = 0;
    *(short*)(pArg + 0x6C) = 0;
    *(int*)(pArg + 0x68) = 0;
    *(short*)(pArg + 0x7C) = 0;
    *(char*)(pArg + 0x25) = (char)(nByte + 6);
    *(int*)(pArg + 0x78) = 2;
    *(short*)(pArg + 0x9C) = 0xC8;
    *(short*)(pArg + 0x8C) = 0;
    *(int*)(pArg + 0x88) = 2;
    *pRet = g_nSessionOk_8309153C;
}

// 82476C50 - PROVISIONAL name: resets the session's link state (+0x58..+0x75) and bumps the byte at +0x25 by 2.
void cNetPlayerSession_ResetLinkStateB_82476C50(int* pRet, char* pArg)
{
    *(short*)(pArg + 0x5C) = 0;
    *(int*)(pArg + 0x58) = 0;
    *(char*)(pArg + 0x65) = 0;
    *(short*)(pArg + 0x6C) = 0;
    *(int*)(pArg + 0x68) = 0;
    *(char*)(pArg + 0x75) = 0;
    unsigned char nByte = *(unsigned char*)(pArg + 0x25);
    *(int*)(pArg + 0x60) = 1;
    *(char*)(pArg + 0x25) = (char)(nByte + 2);
    *(int*)(pArg + 0x70) = 2;
    *pRet = g_nSessionOk_8309153C;
}

// 82476C98 - PROVISIONAL name: builds the two-part (0x6C profile / 0x5008 bulk) session create record from the source session.
unsigned int* cNetPlayerSession_BuildCreateRecord_82476C98(unsigned int* pOut, char* pSrc, unsigned char* pOutType, char* pRec)
{
    *(unsigned int*)(pRec + 8) = *(unsigned int*)(pSrc + 0x60);
    *(unsigned int*)(pRec + 4) = *(unsigned int*)(pSrc + 0x58);
    *(unsigned short*)(pRec + 0xC) = *(unsigned short*)(pSrc + 0x5C);
    unsigned char b = (unsigned char)pSrc[0x65];
    *(unsigned int*)(pRec + 0x10) = 0;
    pRec[3] = 1;
    pRec[1] = b;
    void* p = operator new(0x6C, eMem_Default, s_cNetPlayerSession_File, 0x79);
    *(void**)(pRec + 0x14) = p;
    memset(p, 0, 0x6C);
    *(unsigned int*)(pRec + 0x20) = *(unsigned int*)(pSrc + 0x70);
    *(unsigned int*)(pRec + 0x1C) = *(unsigned int*)(pSrc + 0x68);
    *(unsigned short*)(pRec + 0x24) = *(unsigned short*)(pSrc + 0x6C);
    b = (unsigned char)pSrc[0x75];
    *(float*)(pRec + 0x28) = 0.0f;
    pRec[0x1B] = 1;
    pRec[0x19] = b;
    p = operator new(0x5008, eMem_Default, s_cNetPlayerSession_File, 0x84);
    *(void**)(pRec + 0x2C) = p;
    memset(p, 0, 0x5008);
    *pOutType = 2;
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}

// 82476EA0 - PROVISIONAL name: applies a received session-join record: finds the player by id, binds the local or a new remote session object.
unsigned int* cNetPlayerSession_ApplyJoinRecord_82476EA0(unsigned int* pOut, char* pRec)
{
    char* pComm = g_pSessionComm_82DE3EA0;
    unsigned int nOk = g_nSessionOk_8309153C;
    unsigned int nId = *(unsigned int*)(pRec + 1);
    unsigned char nPlayer = (unsigned char)*(unsigned int*)(pRec + 9);
    char* pSess;
    char ret[16];
    char* pNode = *(char**)(pComm + 0x2BC);
    if (pNode == 0) {
        *pOut = 2;
        return pOut;
    }
    while ((unsigned char)(*(char**)(pNode + 0xC))[0x50] != nPlayer) {
        pNode = *(char**)(pNode + 4);
        if (pNode == 0) {
            *pOut = 2;
            return pOut;
        }
    }
    if (*(char**)(pNode + 0xC) == 0) {
        *pOut = 2;
        return pOut;
    }
    if (*(unsigned int*)(pRec + 0xD) == (unsigned char)(*(char**)(pComm + 0x328))[0x50]) {
        char* pVoice = g_pVoiceSource_82DE27E4;
        pSess = *(char**)(pVoice + 0x4D8);
        (g_pSessionList_82D98EFC + nId)[0x20] = 1;
        sub_82399728(ret, pSess, nId);
        *(unsigned int*)(pSess + 0xC0) = nId;
        char* pSrc = g_pPlayerStatics_82D98EE4 + 0x13C;
        if (pSrc != 0) {
            char* pDst = *(char**)(pVoice + 0x4D8) + 0x1A0;
            sub_82AB9DE0(pDst, pSrc, 0xF);
            *(short*)(pDst + 0x1E) = 0;
            sub_823C4FD8(g_pVoiceSource_82DE27E4);
        }
        char* pName = *(char**)(pVoice + 0x4D8);
        char* pDst2 = *(char**)(pName + 0xC4) + 0x1F4;
        sub_82AB9DE0(pDst2, pName + 0x1A0, 0xF);
        *(short*)(pDst2 + 0x1E) = 0;
        (*(char**)(pVoice + 0x4D8))[0x13F] = 0;
        sub_823C4FD8(g_pVoiceSource_82DE27E4);
    } else {
        pSess = new((eMemType)0x3D, s_cNetPlayerSession_File, 0xD2) char[0x1E0];
        if (pSess)
            pSess = (char*)cPlayerSession_Construct(pSess);
        cPlayerSession_InitMembers(pSess);
        (g_pSessionList_82D98EFC + nId)[0x20] = 1;
        sub_82399728(ret, pSess, nId);
        *(unsigned int*)(pSess + 0xC0) = nId;
    }
    char* pInfo = *(char**)(pSess + 0xC4);
    pSess[0x138] = pRec[0x69];
    *(int*)(pInfo + 0x44) = 3;
    pInfo[0x26] = (char)nPlayer;
    pInfo[0x1D] = 1;
    pInfo[0x23] = (char)*(unsigned int*)(pRec + 0xD);
    if (*(unsigned int*)(pRec + 0xD) == (unsigned char)(*(char**)(g_pSessionComm_82DE3EA0 + 0x328))[0x50])
        *(int*)(pInfo + 0x44) = 4;
    *pOut = nOk;
    return pOut;
}

// 824770A0 - PROVISIONAL name: type 0 = has the 0x79 profile record changed vs the owner object; type 1 = record not yet sent.
bool cNetPlayerSession_IsRecordDirty_824770A0(char* pThis, unsigned char nType, char* pArg)
{
    char* pObj = *(char**)(pThis + 0x40);
    char* pRec = *(char**)(pArg + 0x14);
    int nOwnerId = 0;
    if (nType == 0) {
        char* pSub = *(char**)(pObj + 0x1DC);
        if (pSub != 0) {
            void* pIface = pSub + 0x18;
            nOwnerId = (*(int (**)(void*))(*(char**)pIface + 4))(pIface);
        }
        if (*(long long*)(pRec + 0x60) != *(long long*)(pObj + 0x128)
            || *(unsigned int*)(pRec + 0x47) != (unsigned char)pObj[0x144]
            || *(unsigned int*)(pRec + 0x4B) != (unsigned char)pObj[0x13B]
            || *(unsigned int*)(pRec + 0x4F) != (unsigned char)pObj[0x13C]
            || pRec[0x68] != pObj[0x13D]
            || *(int*)(pRec + 0x53) != *(int*)(pObj + 0x190)
            || *(int*)(pRec + 0x57) != *(int*)(pObj + 0x130)
            || sub_82AB9D98(pRec + 5, pObj + 0x1A0) != 0
            || pRec[0x46] != pObj[0x140]
            || pRec[0x45] != pObj[0x135]
            || pRec[0x5F] != pObj[0x138]
            || *(int*)(pRec + 0x5B) != nOwnerId
            || pRec[0x69] != pObj[0x141]
            || pRec[0x6A] != pObj[0x142]
            || pRec[0x6B] != pObj[0x143]) {
            return true;
        }
        return false;
    }
    if (nType != 1) {
        return false;
    }
    return pThis[0x21C] == 0;
}

// 82477208 - PROVISIONAL name: fills the 0x75 player-info record from the session's owner object.
void cNetPlayerSession_BuildInfoRecord_82477208(char* pThis, unsigned char* pRec)
{
    char* pObj = *(char**)(pThis + 0x40);
    pRec[0] = 0x75;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    pRec[6] = pObj[0x140];
    pRec[7] = pObj[0x138];
    *(unsigned int*)(pRec + 0x5C) = (unsigned char)pObj[0x144];
    pRec[5] = pObj[0x13F];
    *(unsigned int*)(pRec + 0x4C) = (unsigned char)pObj[0x13B];
    *(unsigned int*)(pRec + 0x50) = (unsigned char)pObj[0x13C];
    pRec[0x69] = pObj[0x13D];
    *(unsigned int*)(pRec + 0x54) = *(unsigned int*)(pObj + 0x190);
    *(unsigned int*)(pRec + 0x58) = *(unsigned int*)(pObj + 0x130);
    pRec[0x60] = pObj[0x135];
    char* pSub = *(char**)(pObj + 0x1DC);
    if (pSub == 0) {
        *(unsigned int*)(pRec + 8) = 0;
    } else {
        void* pIface = pSub + 0x18;
        *(unsigned int*)(pRec + 8) = (*(unsigned int (**)(void*))(*(char**)pIface + 4))(pIface);
    }
    *(unsigned long long*)(pRec + 0x61) = *(unsigned long long*)(pObj + 0x128);
    pRec[0x6A] = pObj[0x141];
    pRec[0x6B] = pObj[0x142];
    pRec[0x6C] = pObj[0x143];
    sub_82AB9DE0(pRec + 0xC, pThis + 0x1F4, 0xF);
    *(unsigned short*)(pRec + 0x2A) = 0;
}

// 824772F8 - PROVISIONAL name: sends the 0x75 player-info record (0x6D bytes) and advances the byte counter.
int* cNetPlayerSession_SendInfoRecord_824772F8(int* pOut, char* pThis, void* pComm)
{
    unsigned char rec[0x6D];
    int ret[2];
    cNetPlayerSession_BuildInfoRecord_82477208(pThis, rec);
    sub_82465478(ret, pComm, 1, 0x75, rec, 0x6D);
    *pOut = ret[0];
    *(int*)(pThis + 4) += 0x6D;
    return pOut;
}

// 82477358 - PROVISIONAL name: if the target player differs and vslot 0x3C allows it, sends via vslot 0x60 (type 0) or 0x64 (type 1).
typedef void (*NetSessionSendVfn_t)(int* pRetOut, void* pThis, void* pPlayer, int nArg);
typedef unsigned char (*NetSessionCheckVfn_t)(void* pThis, int nType, int nArg);

int* cNetPlayerSession_SendIfAllowed_82477358(int* pOut, char* pThis, unsigned char nType, int nArg, char* pPlayer)
{
    *pOut = g_nSessionOk_8309153C;
    if ((unsigned char)pThis[0x23] != (unsigned char)pPlayer[0x50]
        && (*(NetSessionCheckVfn_t*)(*(char**)pThis + 0x3C))(pThis, nType, nArg) != 0) {
        int tmp;
        if (nType == 0) {
            (*(NetSessionSendVfn_t*)(*(char**)pThis + 0x60))(&tmp, pThis, pPlayer, nArg);
        } else if (nType == 1) {
            (*(NetSessionSendVfn_t*)(*(char**)pThis + 0x64))(&tmp, pThis, pPlayer, nArg);
        }
    }
    return pOut;
}

// 82477408 - PROVISIONAL name: fills the 0x79 player-profile record from the session's owner object.
void cNetPlayerSession_BuildProfileRecord_82477408(char* pThis, unsigned char* pRec)
{
    char* pObj = *(char**)(pThis + 0x40);
    pRec[0] = 0x79;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    pRec[0x5F] = pObj[0x138];
    *(unsigned int*)(pRec + 0x47) = (unsigned char)pObj[0x144];
    *(unsigned int*)(pRec + 0x4B) = (unsigned char)pObj[0x13B];
    *(unsigned int*)(pRec + 0x4F) = (unsigned char)pObj[0x13C];
    pRec[0x68] = pObj[0x13D];
    *(unsigned int*)(pRec + 0x53) = *(unsigned int*)(pObj + 0x190);
    *(unsigned int*)(pRec + 0x57) = *(unsigned int*)(pObj + 0x130);
    pRec[0x46] = pObj[0x140];
    pRec[0x45] = pObj[0x135];
    *(unsigned long long*)(pRec + 0x60) = *(unsigned long long*)(pObj + 0x128);
    pRec[0x69] = pObj[0x141];
    pRec[0x6A] = pObj[0x142];
    pRec[0x6B] = pObj[0x143];
    char* pSub = *(char**)(pObj + 0x1DC);
    if (pSub == 0) {
        *(unsigned int*)(pRec + 0x5B) = 0;
    } else {
        void* pIface = pSub + 0x18;
        *(unsigned int*)(pRec + 0x5B) = (*(unsigned int (**)(void*))(*(char**)pIface + 4))(pIface);
    }
    sub_82AB9DE0(pRec + 5, pObj + 0x1A0, 0xF);
    *(unsigned short*)(pRec + 0x23) = 0;
}

// 824774E8 - PROVISIONAL name: sends the 0x79 profile record (0x6C bytes) built into the caller's record buffer.
int* cNetPlayerSession_SendProfileRecord_824774E8(int* pOut, char* pThis, void* pComm, char* pArg)
{
    unsigned char* pRec = *(unsigned char**)(pArg + 0x14);
    *pOut = g_nSessionOk_8309153C;
    cNetPlayerSession_BuildProfileRecord_82477408(pThis, pRec);
    int ret[2];
    sub_82465478(ret, pComm, (unsigned char)*(unsigned int*)(pArg + 8), 0x79, pRec, 0x6C);
    *(int*)(pThis + 4) += 0x6C;
    *pOut = ret[0];
    return pOut;
}

// 82477568 - PROVISIONAL name: sends the 0xAF bulk-data record (0x5008 bytes, payload up to 0x4FFF) from the owner object.
int* cNetPlayerSession_SendBulkRecord_82477568(int* pOut, char* pThis, void* pComm, char* pArg)
{
    char* pObj = *(char**)(pThis + 0x40);
    pThis[0x21C] = 1;
    unsigned char* pRec = *(unsigned char**)(pArg + 0x14);
    pRec[0] = 0xAF;
    pRec[5] = (unsigned char)pObj[0x195];
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    if (pRec[5] != 0) {
        unsigned int nLen = *(unsigned int*)(pObj + 0x19C) & 0xFFFF;
        *(unsigned short*)(pRec + 0x5006) = (unsigned short)nLen;
        if (nLen >= 0x5000) {
            *pOut = g_nSessionFailed_82C62588;
            return pOut;
        }
        memcpy(pRec + 6, *(void**)(pObj + 0x198), nLen);
    }
    int ret[2];
    sub_82465478(ret, pComm, (unsigned char)*(unsigned int*)(pArg + 8), 0xAF, pRec, 0x5008);
    *(unsigned short*)(pRec + 0x5006) = 0;
    *pOut = ret[0];
    *(int*)(pThis + 4) += 0x5008;
    return pOut;
}

// 82477648 - PROVISIONAL name: dispatches a received session message id (0x75 / 0x79 / 0x7B / 0xAF).
typedef void (*NetSessionRecvVfn_t)(int* pOut, void* pThis, void* pData);
int* cNetPlayerSession_HandleVoiceRecv_82477B70(int* pOut, char* pThis, char* pData);

int* cNetPlayerSession_DispatchRecv_82477648(int* pOut, char* pThis, unsigned int nMsgId, int nUnused, char* pData)
{
    switch (nMsgId) {
    case 0x75:
        (*(NetSessionRecvVfn_t*)(*(char**)pThis + 0x68))(pOut, pThis, pData);
        break;
    case 0x79:
        (*(NetSessionRecvVfn_t*)(*(char**)pThis + 0x6C))(pOut, pThis, pData);
        break;
    case 0x7B:
        cNetPlayerSession_HandleVoiceRecv_82477B70(pOut, pThis, pData);
        break;
    case 0xAF:
        (*(NetSessionRecvVfn_t*)(*(char**)pThis + 0x70))(pOut, pThis, pData);
        break;
    default:
        *pOut = 1;
        break;
    }
    return pOut;
}

// 824777E8 - PROVISIONAL name: applies a received 0x75 player-info record (0x6D bytes) to the owner object and registers it.
int* cNetPlayerSession_ApplyInfoRecord_824777E8(int* pOut, char* pThis, char* pRec)
{
    char* pObj = *(char**)(pThis + 0x40);
    *(int*)(pThis + 0x10) += 0x6D;
    if ((unsigned char)pThis[0x23] != (unsigned char)(*(char**)(g_pSessionComm_82DE3EA0 + 0x328))[0x50]) {
        _snwprintf((wchar_t*)(pThis + 0x1F4), 0x10, L"%s", (wchar_t*)(pRec + 0xC));
        sub_82AB9DE0(pObj + 0x1A0, pThis + 0x1F4, 0xF);
        *(unsigned short*)(pObj + 0x1BE) = 0;
        unsigned int nVal = *(unsigned int*)(pRec + 0x5C);
        sub_823C4FD8(g_pVoiceSource_82DE27E4);
        pObj[0x144] = (char)nVal;
        sub_823C5888(g_pVoiceSource_82DE27E4, pObj);
        pObj[0x13B] = (char)*(unsigned int*)(pRec + 0x4C);
        pObj[0x13C] = (char)*(unsigned int*)(pRec + 0x50);
        sub_823C4FD8(g_pVoiceSource_82DE27E4);
        pObj[0x13D] = pRec[0x69];
        sub_823C4FD8(g_pVoiceSource_82DE27E4);
        *(unsigned int*)(pObj + 0x190) = *(unsigned int*)(pRec + 0x54);
        *(unsigned int*)(pObj + 0x130) = *(unsigned int*)(pRec + 0x58);
        pObj[0x138] = pRec[7];
        char c = pRec[6];
        pObj[0x140] = c;
        if (c != 0) {
            *(int*)(pObj + 0x1DC) = 0;
        }
        pObj[0x135] = pRec[0x60];
        *(unsigned long long*)(pObj + 0x128) = *(unsigned long long*)(pRec + 0x61);
        pObj[0x141] = pRec[0x6A];
        sub_823C4FD8(g_pVoiceSource_82DE27E4);
        pObj[0x142] = pRec[0x6B];
        sub_823C4FD8(g_pVoiceSource_82DE27E4);
        pObj[0x143] = pRec[0x6C];
        sub_823C4FD8(g_pVoiceSource_82DE27E4);
    }
    pObj[0x13F] = pRec[5];
    sub_823C4FD8(g_pVoiceSource_82DE27E4);
    char* pMgr = g_pVoiceSource_82DE27E4;
    *(unsigned int*)(pThis + 0x218) = *(unsigned int*)(pRec + 8);
    unsigned char nSlot = (unsigned char)pRec[7];
    *(char**)(pMgr + (nSlot + 0x106) * 4) = pObj;
    pMgr[0x2FB] = pMgr[0x2FB] + 1;
    if (nSlot == 0) {
        *(char**)(pMgr + 0x4DC) = pObj;
    }
    sub_82463AE8(pThis);
    *pOut = 1;
    return pOut;
}

// 82477978 - PROVISIONAL name: applies a received 0x79 profile record (0x6C bytes) to the owner object.
int* cNetPlayerSession_ApplyProfileRecord_82477978(int* pOut, char* pThis, char* pRec)
{
    char* pObj = *(char**)(pThis + 0x40);
    bool bSkip = g_nSessionFlag_82DE3EA8 != 0;
    *(int*)(pThis + 0x10) += 0x6C;
    if (bSkip) {
        pObj[0x135] = pRec[0x45];
        *pOut = 1;
        return pOut;
    }
    *(unsigned long long*)(pObj + 0x128) = *(unsigned long long*)(pRec + 0x60);
    pObj[0x138] = pRec[0x5F];
    unsigned int nVal = *(unsigned int*)(pRec + 0x47);
    sub_823C4FD8(g_pVoiceSource_82DE27E4);
    pObj[0x144] = (char)nVal;
    sub_823C5888(g_pVoiceSource_82DE27E4, pObj);
    pObj[0x13B] = (char)*(unsigned int*)(pRec + 0x4B);
    pObj[0x13C] = (char)*(unsigned int*)(pRec + 0x4F);
    sub_823C4FD8(g_pVoiceSource_82DE27E4);
    pObj[0x13D] = pRec[0x68];
    sub_823C4FD8(g_pVoiceSource_82DE27E4);
    *(unsigned int*)(pObj + 0x190) = *(unsigned int*)(pRec + 0x53);
    *(unsigned int*)(pObj + 0x130) = *(unsigned int*)(pRec + 0x57);
    char c = pRec[0x46];
    pObj[0x140] = c;
    if (c != 0) {
        *(int*)(pObj + 0x1DC) = 0;
    }
    pObj[0x135] = pRec[0x45];
    pObj[0x141] = pRec[0x69];
    sub_823C4FD8(g_pVoiceSource_82DE27E4);
    pObj[0x142] = pRec[0x6A];
    sub_823C4FD8(g_pVoiceSource_82DE27E4);
    pObj[0x143] = pRec[0x6B];
    sub_823C4FD8(g_pVoiceSource_82DE27E4);
    _snwprintf((wchar_t*)(pThis + 0x1F4), 0x10, L"%s", (wchar_t*)(pRec + 5));
    sub_82AB9DE0(pObj + 0x1A0, pThis + 0x1F4, 0xF);
    *(unsigned short*)(pObj + 0x1BE) = 0;
    pObj[0x135] = pRec[0x45];
    *(unsigned int*)(pThis + 0x218) = *(unsigned int*)(pRec + 0x5B);
    *pOut = 1;
    return pOut;
}

// 82477B70 - PROVISIONAL name: feeds each length-prefixed voice chunk of a received 0x7B record to the voice sink.
typedef void (*NetVoiceSinkVfn_t)(void* pSink, unsigned long long nSrc, void* pChunk, void* pTemp);

int* cNetPlayerSession_HandleVoiceRecv_82477B70(int* pOut, char* pThis, char* pData)
{
    char* pSrc = g_pVoiceSource_82DE27E4;
    if (pSrc[0x10B] != 0) {
        char* pObj = *(char**)(pThis + 0x40);
        int nState = *(int*)(pThis + 0x44);
        if (nState == 1 || nState == 2 || pThis[0x1F] != 0) {
            char* pChunk = pData + 9;
            unsigned int nLeft = *(unsigned short*)(pData + 0xD1);
            unsigned char tmp[16];
            while (nLeft != 0) {
                void* pSink = *(void**)(pSrc + 0x10C);
                (*(NetVoiceSinkVfn_t*)(*(char**)pSink + 0x54))(pSink, *(unsigned long long*)(pObj + 0x128), pChunk + 3, tmp);
                unsigned int nChunk = *(unsigned short*)(pChunk + 1);
                pChunk = pChunk + nChunk + 3;
                nLeft = (nLeft - nChunk + 0xFFFD) & 0xFFFF;
            }
        }
    }
    *pOut = 1;
    return pOut;
}

// 82477C48 - PROVISIONAL name: resolves the owner's cached player pointer (+0x1DC) from the session list by id.
int* cNetPlayerSession_ResolveOwner_82477C48(int* pOut, char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x40);
    unsigned int nId = *(unsigned int*)(pThis + 0x218);
    if (*(int*)(pOwner + 0x1DC) == 0 && nId != 0) {
        for (char* pNode = *(char**)(g_pSessionList_82D98EFC + 0xC); pNode != 0; pNode = *(char**)(pNode + 4)) {
            char* pEntry = *(char**)(pNode + 8);
            if ((*(unsigned int*)(pEntry + 0x30) & 0xFFFF) == nId) {
                if (pEntry != 0) {
                    *(int*)(*(char**)(pThis + 0x40) + 0x1DC) = *(int*)(pEntry + 0x40);
                }
                break;
            }
        }
    }
    unsigned char ret[8];
    int nResult = *sub_824637D8(ret);
    if (nResult >= 0) {
        nResult = g_nSessionOk_8309153C;
    }
    *pOut = nResult;
    return pOut;
}

// 82477D00 - PROVISIONAL name: builds the 0x7B voice-data message (header + queued voice bytes) and sends it.
void cNetPlayerSession_SendVoiceData_82477D00(char* pThis)
{
    char* pSrc = g_pVoiceSource_82DE27E4;
    short nTotal = 0;
    *(short*)(pThis + 0x1F1) = 0;
    pThis[0x120] = 0x7B;
    *(int*)(pThis + 0x125) = g_nVoiceSeq_835AA820;
    g_nVoiceSeq_835AA820 = g_nVoiceSeq_835AA820 + 1;
    *(unsigned int*)(pThis + 0x121) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    short nLen = 0;
    unsigned short nQueued = *(unsigned short*)(pSrc + 0x2C0);
    if (nQueued != 0) {
        if (nQueued + 3 > 200) {
            goto done;
        }
        pThis[0x129] = 0;
        *(unsigned short*)(pThis + 0x12A) = *(unsigned short*)(pSrc + 0x2C0);
        memcpy_s_82AB61F0(pThis + 0x12C, 0xC5, pSrc + 0x130, *(unsigned short*)(pSrc + 0x2C0));
        nLen = *(short*)(pSrc + 0x2C0);
        *(unsigned short*)(pSrc + 0x2C0) = 0;
        nLen = nLen + 3;
    }
    nTotal = nLen;
    *(DWORD*)(pSrc + 0x2C8) = GetTickCount();
done:
    *(short*)(pThis + 0x1F1) = nTotal;
    if (g_pSessionComm_82DE3EA0 != 0) {
        unsigned char ret[8];
        cNetComm_SendToAll_824681E0(ret, g_pSessionComm_82DE3EA0, 3, *(unsigned int*)(pThis + 0x30) & 0xFFFF, pThis + 0x120, 0xD3);
    }
}

// 82477E28 - PROVISIONAL name: resets the player-session state block (+0x160..0x16C).
void cNetPlayerSession_Reset_82477E28(char* pThis)
{
    sub_824634D8(pThis);
    pThis[0x168] = 0;
    pThis[0x169] = 0;
    *(int*)(pThis + 0x16C) = 0;
    *(float*)(pThis + 0x164) = 0.0f;
    *(int*)(pThis + 0x160) = *(int*)(*(char**)(g_pGameSettings_82DE2674 + 0x274) + 0x20);
}


// 82477E88 - PROVISIONAL name: sets the session's link state (+0x58 = 1, +0x5C = 200, +0x64 = 1, +0x70 = 1), clears +0x60/+0x65/+0x68/+0x6C, bumps the byte at +0x25 by 2.
void cNetPlayerSession_InitLinkState_82477E88(int* pRet, char* pArg)
{
    *(int*)(pArg + 0x60) = 0;
    *(char*)(pArg + 0x65) = 0;
    *(short*)(pArg + 0x6C) = 0;
    *(int*)(pArg + 0x68) = 0;
    unsigned char nByte = *(unsigned char*)(pArg + 0x25);
    *(short*)(pArg + 0x5C) = 200;
    *(int*)(pArg + 0x58) = 1;
    *(char*)(pArg + 0x64) = 1;
    *(int*)(pArg + 0x70) = 1;
    *(char*)(pArg + 0x25) = (char)(nByte + 2);
    *pRet = g_nSessionOk_8309153C;
}

// 82477FC0 - PROVISIONAL name: builds and sends the 0x76-byte session info record (msg 0xB) and advances the sent-byte counter.
Fun_Runtime::RetVal* cNetPlayerSession_SendInfoRecord_82477FC0(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x76];
    char* pObj = *(char**)(pThis + 0x40);
    rec[0] = 0xB;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    unsigned int* pId = *(unsigned int**)(pObj + 0xBC);
    if (pId == 0)
        pId = &g_u_82C3E470;
    *(unsigned int*)(rec + 5) = *pId;
    rec[0x11] = 0;
    rec[0x12] = 0;
    *(unsigned int*)(rec + 9) = (unsigned char)pThis[0x26];
    *(unsigned int*)(rec + 0xD) = (unsigned char)pThis[0x23];
    unsigned char tmp[0x28];
    sub_8213C980(tmp, (*(NetSessVfn_t*)(*(char**)pObj + 0x150))(pObj));
    sub_82462D98(tmp, (char*)rec + 0x39);
    sub_82AB6918((char*)rec + 0x19, *(char**)(*(char**)(*(char**)(pThis + 0x40) + 0x98) + 0x34), 0x1F);
    rec[0x38] = 0;
    *(float*)(rec + 0x71) = *(float*)(pObj + 0x190);
    *(unsigned int*)(rec + 0x69) = 0;
    rec[0x75] = (unsigned char)*(unsigned int*)(pObj + 0x640);
    *(int*)(pThis + 4) += 0x76;
    *pOut = pComm->SendMessageTo(1, 0xB, rec, 0x76);
    return pOut;
}

#include <math.h>
namespace Cmd { class cCommandProcessor; }
extern float g_f82BAAE94;
extern float g_f82BAAEB4; // 2*pi

// retail 822BA7A0 - PROVISIONAL name: apply a received transform: heading (+0x1040/+0x104C) and matrix (+0x110).
void sub_822BA7A0(void* pObj, const float* pMatrix)
{
    char* p = (char*)pObj;
    __declspec(align(16)) float aPos[4];
    memcpy(aPos, pMatrix + 12, 16);
    typedef void (*tSetPos)(void*, float*);
    (*(tSetPos**)p)[0xA4 / 4](p, aPos);
    __declspec(align(16)) float aDir[4];
    memcpy(aDir, pMatrix + 8, 16);
    aDir[1] = 0.0f;
    float fLenSq = aDir[0] * aDir[0] + aDir[1] * aDir[1] + aDir[2] * aDir[2];
    if (fLenSq != 0.0f)
    {
        float fInv = 1.0f / sqrtf(fLenSq);
        aDir[0] *= fInv;
        aDir[2] *= fInv;
    }
    float fHeading = (float)atan2(aDir[0], aDir[2]);
    if (fHeading < g_f82BAAE94)
        fHeading += g_f82BAAEB4;
    *(float*)(p + 0x1040) = fHeading;
    *(float*)(p + 0x104C) = fHeading;
    memcpy(p + 0x110, pMatrix, 64);
    typedef char* (*tGet)(void*);
    char* q = (*(tGet**)p)[0x448 / 4](p);
    q[0xC0 + 0x98C] |= 2;
}

// retail 822BAD10 - PROVISIONAL name: sets the heading angle (+0x1040), rebuilds the matrix at +0x110 from it and keeps the translation row (+0x140).
extern void sub_821858C0(void* pMatrix, const Fun_Runtime::Vec3* pDirection);
void sub_822BAD10(void* pObj, float fAngle)
{
    char* p = (char*)pObj;
    *(float*)(p + 0x1040) = fAngle;
    Fun_Runtime::Vec3 vDir = Fun_Runtime::HeadingFromAngle(fAngle);
    __declspec(align(16)) float aPos[4];
    memcpy(aPos, p + 0x140, 16);
    sub_821858C0(p + 0x110, &vDir);
    memcpy(p + 0x140, aPos, 12);
}

// retail 822BB0D8 - PROVISIONAL name: as 822BAD10 but also sets +0x104C and flags the body (+0xC0+0x98C bit 2).
void sub_822BB0D8(void* pObj, float fAngle)
{
    char* p = (char*)pObj;
    *(float*)(p + 0x1040) = fAngle;
    *(float*)(p + 0x104C) = fAngle;
    Fun_Runtime::Vec3 vDir = Fun_Runtime::HeadingFromAngle(fAngle);
    __declspec(align(16)) float aPos[4];
    memcpy(aPos, p + 0x140, 16);
    sub_821858C0(p + 0x110, &vDir);
    memcpy(p + 0x140, aPos, 12);
    typedef char* (*tGet)(void*);
    char* q = (*(tGet**)p)[0x448 / 4](p);
    q[0xC0 + 0x98C] |= 2;
}

// 82476518: send the type-0xB "BasePlayer" info message (0x71 bytes) to a comm (PROVISIONAL name)
extern char g_BasePlayerName_8209F4E0[];
extern int g_nDefaultPlayerId_82C3E470;
static inline void PutBE32_82476518(unsigned char* p, unsigned v)
{
    p[0] = (unsigned char)(v >> 24);
    *(short*)(p + 1) = (short)(v >> 8);
    p[3] = (unsigned char)v;
}
void sub_82476518(int* pRetOut, char* pThis, void* pComm)
{
    unsigned char msg[0x71];
    int i;
    for (i = 0; i < 0x70; i += 4)
        *(int*)(msg + i) = 0;
    msg[0x70] = 0;
    char* pInner = *(char**)(pThis + 0x40);
    msg[0] = 0xB;
    PutBE32_82476518(msg + 1, *(unsigned*)(pThis + 0x30) & 0xFFFF);
    int* pId = *(int**)(pInner + 0xBC);
    if (pId == 0)
        pId = &g_nDefaultPlayerId_82C3E470;
    PutBE32_82476518(msg + 5, *pId);
    memcpy(msg + 0x19, g_BasePlayerName_8209F4E0, 0x1F);
    msg[0x38] = 0;
    PutBE32_82476518(msg + 9, *(unsigned char*)(pThis + 0x26));
    PutBE32_82476518(msg + 0xD, *(unsigned char*)(pThis + 0x23));
    PutBE32_82476518(msg + 0x69, *(unsigned char*)(pInner + 0x14F1));
    PutBE32_82476518(msg + 0x6D, *(unsigned*)(pThis + 0x140));
    *(int*)(pThis + 4) = *(int*)(pThis + 4) + 0x71;
    sub_82465478(pRetOut, pComm, 1, 0xB, msg, 0x71);
}

// 82476D88: send the type-0xB "BasePlayerSession" info message (0x6A bytes) to a comm (PROVISIONAL name)
extern char g_BasePlayerSessionName_820AE670[];
void sub_82476D88(int* pRetOut, char* pThis, void* pComm)
{
    unsigned char msg[0x6A];
    int i;
    for (i = 0; i < 0x68; i += 4)
        *(int*)(msg + i) = 0;
    *(short*)(msg + 0x68) = 0;
    char* pInner = *(char**)(pThis + 0x40);
    msg[0] = 0xB;
    PutBE32_82476518(msg + 1, *(unsigned*)(pThis + 0x30) & 0xFFFF);
    msg[0x69] = *(unsigned char*)(pInner + 0x138);
    void* pSub = pInner + 0x34;
    int* pVal = ((int*(*)(void*))((int*)*(int*)pSub)[0])(pSub);
    PutBE32_82476518(msg + 5, *pVal);
    memcpy(msg + 0x19, g_BasePlayerSessionName_820AE670, 0x10);
    PutBE32_82476518(msg + 9, *(unsigned char*)(pThis + 0x26));
    PutBE32_82476518(msg + 0xD, *(unsigned char*)(pThis + 0x23));
    msg[0x29] = 0;
    *(int*)(pThis + 4) = *(int*)(pThis + 4) + 0x6A;
    sub_82465478(pRetOut, pComm, 1, 0xB, msg, 0x6A);
}

// 824769E8: attach a remote player's session object to a created player slot (PROVISIONAL name)
extern char* g_pSessionOwner_82DE3EA0;
extern int* g_pUnknown82DE2674;
extern int* g_pCWNetObjectList_82D98EFC;
extern int g_nDefault_8309153C;
int* sub_824769E8(int* pResult, char* pThis)
{
    int tmp[8];
    int nRes = *sub_824637D8(tmp);
    if (nRes >= 0)
    {
        int* pObj = *(int**)(pThis + 0x40);
        bool bOk = false;
        if ((pObj[0x49] == 0 || pObj[0x49] == 0x20) &&
            (*(char*)(pThis + 0x1F) != '\0' ||
             *(char*)(pThis + 0x26) == *(char*)(*(char**)(g_pSessionOwner_82DE3EA0 + 0x328) + 0x50)))
            bOk = true;
        if (bOk && g_pUnknown82DE2674[0x31] != 0)
        {
            int* pNode = *(int**)((char*)g_pCWNetObjectList_82D98EFC + 0xC);
            if (pNode != 0)
            {
                do
                {
                    if ((*(unsigned*)(*(char**)(pNode + 2) + 0x30) & 0xFFFF) == *(unsigned*)(pThis + 0x140))
                    {
                        char* pOther = *(char**)(pNode + 2);
                        if (pOther != 0 && *(int*)(pOther + 0x40) != 0)
                        {
                            *(char*)(pOther + 0x24) = *(char*)(pThis + 0x24);
                            char c23 = *(char*)(pThis + 0x23);
                            *(char*)(pOther + 0x1D) = 1;
                            *(char*)(pOther + 0x23) = c23;
                            ((void(*)(int*))((int*)*pObj)[0x104 / 4])(pObj);
                            int bLocal = 1;
                            if (g_pSessionOwner_82DE3EA0 == 0 ||
                                *(char**)(g_pSessionOwner_82DE3EA0 + 0x328) == 0 ||
                                *(char*)(*(char**)(g_pSessionOwner_82DE3EA0 + 0x328) + 0x50) != *(char*)(pThis + 0x23))
                                bLocal = 0;
                            int tmp2[8];
                            int* pR = ((int*(*)(int*, int*, int))((int*)*pObj)[0x1EC / 4])(tmp2, pObj, bLocal);
                            nRes = *pR;
                            if (nRes < 0)
                                goto done;
                            pR = ((int*(*)(int*, int*, int*))((int*)*g_pUnknown82DE2674)[0x114 / 4])(tmp2, g_pUnknown82DE2674, pObj);
                            nRes = *pR;
                            if (nRes < 0)
                                goto done;
                            *(int*)(pOther + 0x44) = *(int*)(pThis + 0x44);
                            if (bLocal != 0)
                            {
                                char* pSlot = *(char**)((char*)g_pUnknown82DE27E4 + 0x4D8);
                                *(char*)(pSlot + 0x140) = 1;
                                *(int**)(pSlot + 0x1DC) = pObj;
                            }
                        }
                        break;
                    }
                    pNode = (int*)pNode[1];
                } while (pNode != 0);
            }
        }
        nRes = g_nDefault_8309153C;
    }
done:
    *pResult = nRes;
    return pResult;
}

// 8247B1C8: add 0x3A to the counter and notify the sub-object at +0x34 (PROVISIONAL name)
extern int g_nNotifyArg_8306BC3C;
int* sub_8247B1C8(int* pResult, char* pThis)
{
    *(int*)(pThis + 0x10) = *(int*)(pThis + 0x10) + 0x3A;
    if (*(int*)(pThis + 0x40) != 0)
    {
        int* pSub = (int*)(*(char**)(pThis + 0x40) + 0x34);
        ((void(*)(int*, int))((int*)*pSub)[1])(pSub, g_nNotifyArg_8306BC3C);
    }
    *pResult = 1;
    return pResult;
}

// 8247B230: as 8247B1C8 but queries the sub-object and calls vtable slot 0x4A8 with a short from the message (PROVISIONAL name)
int* sub_8247B230(int* pResult, char* pThis, char* pMsg)
{
    int* pObj;
    *(int*)(pThis + 0x10) = *(int*)(pThis + 0x10) + 0x3A;
    if (*(int*)(pThis + 0x40) == 0 ||
        (pObj = (int*)(*(char**)(pThis + 0x40) + 0x34),
         ((char(*)(int*, int))((int*)*pObj)[1])(pObj, g_nNotifyArg_8306BC3C) == '\0'))
        pObj = 0;
    else
        pObj = *(int**)(pThis + 0x40);
    // ORIGINAL BUG: pObj may be null here and is dereferenced unchecked
    ((void(*)(int*, short))((int*)*pObj)[0x4A8 / 4])(pObj, *(short*)(pMsg + 5));
    *pResult = 1;
    return pResult;
}

// 8247A878: send the type-0xB player info message (0x69 bytes: ids, name, formatted address) to a comm (PROVISIONAL name)
void sub_8247A878(int* pRetOut, char* pThis, void* pComm)
{
    unsigned char msg[0x69];
    char tmp[0x30];
    char* pInner = *(char**)(pThis + 0x40);
    msg[0] = 0xB;
    PutBE32_82476518(msg + 1, *(unsigned*)(pThis + 0x30) & 0xFFFF);
    int* pId = *(int**)(pInner + 0xBC);
    if (pId == 0)
        pId = &g_nDefaultPlayerId_82C3E470;
    PutBE32_82476518(msg + 5, *pId);
    PutBE32_82476518(msg + 9, *(unsigned char*)(pThis + 0x26));
    PutBE32_82476518(msg + 0xD, *(unsigned char*)(pThis + 0x23));
    void* pAddr = ((void*(*)(char*))((int*)*(int*)pInner)[0x150 / 4])(pInner);
    sub_8213C980(tmp, pAddr);
    sub_82462D98(tmp, (char*)msg + 0x39);
    sub_82AB6918((char*)msg + 0x19, *(char**)(*(char**)(*(char**)(pThis + 0x40) + 0x98) + 0x34), 0x1F);
    msg[0x38] = 0;
    *(int*)(pThis + 4) = *(int*)(pThis + 4) + 0x69;
    sub_82465478(pRetOut, pComm, 1, 0xB, msg, 0x69);
}

// 8247AA40: if no sync manager exists, send a type-0x89 message (0x3A bytes: id, sub id, flag, address) (PROVISIONAL name)
extern int* g_pSyncManager_82DE3EA8;
extern int g_nTypeArg_82E523F0;
int* sub_8247AA40(int* pResult, char* pThis, void* pComm)
{
    *pResult = g_nDefault_8309153C;
    if (g_pSyncManager_82DE3EA8 == 0)
    {
        unsigned char msg[0x3A];
        char* pOwner;
        int* pObj;
        if (*(int*)(pThis + 0x40) == 0 ||
            (pObj = (int*)(*(char**)(pThis + 0x40) + 0x34),
             ((char(*)(int*, int))((int*)*pObj)[1])(pObj, g_nNotifyArg_8306BC3C) == '\0'))
            pOwner = 0;
        else
            pOwner = *(char**)(pThis + 0x40);
        msg[0] = 0x89;
        PutBE32_82476518(msg + 1, *(unsigned*)(pThis + 0x30) & 0xFFFF);
        char* pAddr = pOwner + 0x4E0;
        char* pMgr;
        if (*(int*)(pOwner + 0xA0) == 0 ||
            (pObj = (int*)(*(char**)(pOwner + 0xA0) + 0x34),
             ((char(*)(int*, int))((int*)*pObj)[1])(pObj, g_nTypeArg_82E523F0) == '\0'))
            pMgr = 0;
        else
            pMgr = *(char**)(pOwner + 0xA0);
        char* pSub = *(char**)(pMgr + 0x1420);
        PutBE32_82476518(msg + 0x35, cNetPlayerSession_GetSubId_8257A128(pSub));
        msg[0x39] = (unsigned char)((int(*)(char*))((int*)*(int*)pSub)[0x74 / 4])(pSub);
        sub_82462D98(pAddr, (char*)msg + 5);
        int tmp[4];
        sub_82465478(tmp, pComm, 2, msg[0], msg, 0x3A);
        int nRes = tmp[0];
        *(int*)(pThis + 4) = *(int*)(pThis + 4) + 0x3A;
        *pResult = nRes;
    }
    return pResult;
}

// 8247ACA8: resend the type-0x8D message (0x3A bytes) in the buffered args when the sub id or flag changed (PROVISIONAL name)
int* sub_8247ACA8(int* pResult, char* pThis, void* pComm, char* pArgs)
{
    char* pMsg = *(char**)(pArgs + 0x14);
    char* pOwner;
    int* pObj;
    if (*(int*)(pThis + 0x40) == 0 ||
        (pObj = (int*)(*(char**)(pThis + 0x40) + 0x34),
         ((char(*)(int*, int))((int*)*pObj)[1])(pObj, g_nNotifyArg_8306BC3C) == '\0'))
        pOwner = 0;
    else
        pOwner = *(char**)(pThis + 0x40);
    if (*(int*)(pOwner + 0xA0) != 0)
    {
        char* pMgr;
        pObj = (int*)(*(char**)(pOwner + 0xA0) + 0x34);
        if (((char(*)(int*, int))((int*)*pObj)[1])(pObj, g_nTypeArg_82E523F0) == '\0')
            pMgr = 0;
        else
            pMgr = *(char**)(pOwner + 0xA0);
        char* pSub = *(char**)(pMgr + 0x1420);
        int nSubId = cNetPlayerSession_GetSubId_8257A128(pSub);
        char bFlag;
        if (*(int*)(pMsg + 0x35) != nSubId ||
            (bFlag = ((char(*)(char*))((int*)*(int*)pSub)[0x74 / 4])(pSub), pMsg[0x39] != bFlag))
        {
            pMsg[0] = (char)0x8D;
            *(unsigned*)(pMsg + 1) = *(unsigned*)(pThis + 0x30) & 0xFFFF;
            sub_82462D98(pOwner + 0x4E0, pMsg + 5);
            *(int*)(pMsg + 0x35) = cNetPlayerSession_GetSubId_8257A128(pSub);
            pMsg[0x39] = (char)((int(*)(char*))((int*)*(int*)pSub)[0x74 / 4])(pSub);
            int tmp[4];
            sub_82465478(tmp, pComm, 2, (unsigned char)pMsg[0], pMsg, 0x3A);
            int nRes = tmp[0];
            *(int*)(pThis + 4) = *(int*)(pThis + 4) + 0x3A;
            *pResult = nRes;
            return pResult;
        }
    }
    *pResult = g_nDefault_8309153C;
    return pResult;
}

// 82473AE8 - PROVISIONAL name: receive handler for a 9-byte record that only advances the read cursor (+0x10) by 9 and returns 1.
void cNetPlayerSession_SkipRecord9_82473AE8(int* pRet, char* pArg)
{
    *pRet = 1;
    *(int*)(pArg + 0x10) += 9;
}

// 82473B00 - PROVISIONAL name: receive handler for a 0xD-byte record: advances the read cursor (+0x10) by 0xD; the id at record+5 (0 or not found in the session list at 82D98EFC+0xC => 2) otherwise 1.
void cNetPlayerSession_ReadRecordD_82473B00(int* pRet, char* pArg, char* pMsg)
{
    *(int*)(pArg + 0x10) += 0xD;
    int nId = *(int*)(pMsg + 5);
    if (nId != 0)
    {
        char* pNode = *(char**)(g_pSessionList_82D98EFC + 0xC);
        if (pNode != 0)
        {
            do
            {
                if ((*(unsigned*)(*(char**)(pNode + 8) + 0x30) & 0xFFFF) == nId)
                {
                    *pRet = (*(char**)(pNode + 8) != 0) ? 1 : 2;
                    return;
                }
                pNode = *(char**)(pNode + 4);
            } while (pNode != 0);
            *pRet = 2;
            return;
        }
    }
    *pRet = 2;
}

// 82473D50 - PROVISIONAL name: receive handler for an 8-byte record that only advances the read cursor (+0x10) by 8 and returns 1.
void cNetPlayerSession_SkipRecord8_82473D50(int* pRet, char* pArg)
{
    *pRet = 1;
    *(int*)(pArg + 0x10) += 8;
}

// 82473D68 - PROVISIONAL name: receive handler for a 0xC-byte record: advances the read cursor (+0x10) by 0xC, walks the session list (82D98EFC+0xC) for the id at record+5 (the result is not used) and returns 1.
void cNetPlayerSession_ReadRecordC_82473D68(int* pRet, char* pArg, char* pMsg)
{
    *(int*)(pArg + 0x10) += 0xC;
    char* pNode = *(char**)(g_pSessionList_82D98EFC + 0xC);
    if (pNode != 0)
    {
        int nId = *(int*)(pMsg + 5);
        do
        {
            if ((*(unsigned*)(*(char**)(pNode + 8) + 0x30) & 0xFFFF) == nId)
                break;
            pNode = *(char**)(pNode + 4);
        } while (pNode != 0);
    }
    *pRet = 1;
}
