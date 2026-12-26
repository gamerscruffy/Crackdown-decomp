// cNetGameSessionManager.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetGameSessionManager.cpp
// Raw-offset pass: the manager/record layouts are not modeled yet. Names are PROVISIONAL.
#include "rws/message.h"
#include "networkcore/cNetComm.h"
#include <string.h>
#include "fundamental/Memory.h"

extern int g_nSessionOk_8309153C;     // DAT_8309153C
extern const float g_f820722DC;       // retail 820722DC (0.0f)
static const char s_cNetGameSessionManager_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetGameSessionManager.cpp";

// 82475040 - PROVISIONAL name: like AssignPlayerName_82475730 but writes the name at player +0x120 and then calls sub_824F63B0 on the arg.
extern void sub_82AB9DE0(void* pDst, const void* pSrc, int nCount); // retail 82AB9DE0 (wide strncpy), declared only
extern char* g_pSessionComm_82DE3EA0;
extern void sub_824F63B0(char* pArg); // retail 824F63B0, declared only
unsigned int* cNetGameSessionManager_AssignLocalName_82475040(unsigned int* pOut, int nUnused, char* pArg)
{
    char* pPlayer = *(char**)(pArg + 0xC4);
    *pOut = g_nSessionOk_8309153C;
    char* pNode = *(char**)(g_pSessionComm_82DE3EA0 + 0x2BC);
    char* pPeer = *(char**)(g_pSessionComm_82DE3EA0 + 0x32C);
    unsigned char nKey = (unsigned char)pPlayer[0x24];
    char* pEntry = 0;
    while (pNode != 0) {
        if ((unsigned char)(*(char**)(pNode + 0xC))[0x50] == nKey) {
            pEntry = *(char**)(pNode + 0xC);
            break;
        }
        pNode = *(char**)(pNode + 4);
    }
    char* pDst = pPlayer + 0x120;
    // ORIGINAL BUG: when no entry matches, the name source is NULL + 0x74 (invalid pointer)
    sub_82AB9DE0(pDst, pEntry + 0x74, 0xF);
    *(unsigned short*)(pDst + 0x1E) = 0;
    *(int*)(pPlayer + 0x44) = 1;
    pPlayer[0x26] = pPeer[0x50];
    sub_824F63B0(pArg);
    return pOut;
}

// 824750F0 - PROVISIONAL name: sends the zero-initialised 0x69-byte record (msg 0xB: id, value read through the +0x34 sub-object's vslot 0, byte +0x26) and advances the sent-byte counter.
typedef int** (*NetSessVfn0_t)(void* pThis);
Fun_Runtime::RetVal* cNetGameSessionManager_SendInfoRecord_824750F0(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x69];
    memset(rec, 0, sizeof(rec));
    rec[0] = 0xB;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    char* pSub = *(char**)(pThis + 0x40) + 0x34;
    int** pVal = (*(NetSessVfn0_t*)(**(char***)pSub))(pSub);
    *(unsigned int*)(rec + 5) = *(unsigned int*)pVal;
    *(int*)(pThis + 4) += 0x69;
    *(unsigned int*)(rec + 9) = (unsigned char)pThis[0x26];
    *pOut = pComm->SendMessageTo(1, 0xB, rec, 0x69);
    return pOut;
}

// 824751D0 - PROVISIONAL name: handles a received join record (id at +1 masked to 16 bits, peer byte at +9): binds the game-settings object to the id (state 3) and notifies it, or returns 2 if the peer is unknown.
extern void sub_82399728(void* pRetOut, char* pObj, int nUniqueID); // retail 82399728 (cNonGameBase::Virtual_D8, direct call), declared only
extern char* g_pGameSettings_82DE2674; // DAT_82DE2674
extern void sub_82389538(char* pObj);  // retail 82389538, declared only
typedef void (*NetSessVfn60_t)(void* pRet, char* pThis);
unsigned int* cNetGameSessionManager_HandleJoinRecord_824751D0(unsigned int* pOut, char* pData)
{
    unsigned char nPeer = (unsigned char)*(unsigned int*)(pData + 9);
    int nOk = g_nSessionOk_8309153C;
    unsigned int nId = *(unsigned int*)(pData + 1) & 0xFFFF;
    char* pNode = *(char**)(g_pSessionComm_82DE3EA0 + 0x2BC);
    while (pNode != 0) {
        if ((unsigned char)(*(char**)(pNode + 0xC))[0x50] == nPeer) {
            if (*(char**)(pNode + 0xC) == 0)
                break;
            unsigned short nId16 = (unsigned short)nId;
            char* pLocal = g_pGameSettings_82DE2674;
            unsigned char ret[8];
            sub_82399728(ret, pLocal, nId16);
            char* pSess = *(char**)(pLocal + 0xC4);
            *(unsigned int*)(pLocal + 0xC0) = nId16;
            pSess[0x26] = nPeer;
            *(int*)(pSess + 0x44) = 3;
            (*(NetSessVfn60_t*)(*(char**)*(char**)(pLocal + 0xC4) + 0x60))(ret, *(char**)(pLocal + 0xC4));
            sub_82389538(pLocal);
            *pOut = nOk;
            return pOut;
        }
        pNode = *(char**)(pNode + 4);
    }
    *pOut = 2;
    return pOut;
}

// 824752C0 - PROVISIONAL name: sends the 0x13 record (5 bytes: id) on comm type 1. Retail reserves a ~0xA080-byte stack frame (probe call) for an unused buffer that is not modelled here.
Fun_Runtime::RetVal* cNetGameSessionManager_SendRecord13_824752C0(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[8];
    *(int*)pOut = g_nSessionOk_8309153C;
    rec[0] = 0x13;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    Fun_Runtime::RetVal r = pComm->SendMessageTo(1, 0x13, rec, 5);
    *pOut = r;
    *(int*)(pThis + 4) += 5;
    return pOut;
}

// 82475368 - PROVISIONAL name: sends the 0x13 record on comm type 0: id plus a payload written by the owner's vslot 0x140 (size from vslot 0x144). Retail reserves a ~0xA090-byte stack frame for the record buffer.
typedef void (*NetSessVfnFill_t)(char* pThis, unsigned char* pBuf);
typedef int (*NetSessVfnSize_t)(char* pThis);
Fun_Runtime::RetVal* cNetGameSessionManager_SendRecord13Payload_82475368(Fun_Runtime::RetVal* pOut, char* pThis, int nUnused1, int nUnused2, cNetComm* pComm)
{
    unsigned char rec[0xA000];
    rec[0] = 0x13;
    char* pObj = *(char**)(pThis + 0x40);
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    *(int*)pOut = g_nSessionOk_8309153C;
    (*(NetSessVfnFill_t*)(*(char**)pObj + 0x140))(pObj, rec + 5);
    int nSize = (*(NetSessVfnSize_t*)(*(char**)pObj + 0x144))(pObj) + 5;
    Fun_Runtime::RetVal r = pComm->SendMessageTo(0, 0x13, rec, nSize);
    *pOut = r;
    *(int*)(pThis + 4) += nSize;
    return pOut;
}

// 82475430 - PROVISIONAL name: applies a received 0x13 payload through the owner's vslot 0x148, advances the read cursor by the size, and runs the base fixup (82463AE8) when the +0x1F flag is clear.
typedef void (*NetSessVfnApply_t)(char* pThis, char* pData, int nSize);
extern void sub_82463AE8(char* pThis); // retail 82463AE8 (cNetBase.cpp), declared only
unsigned int* cNetGameSessionManager_ApplyRecord13Payload_82475430(unsigned int* pOut, char* pThis, char* pData, int nSize)
{
    char* pObj = *(char**)(pThis + 0x40);
    (*(NetSessVfnApply_t*)(*(char**)pObj + 0x148))(pObj, pData, nSize);
    unsigned char bFlag = (unsigned char)pThis[0x1F];
    *(int*)(pThis + 0x10) += nSize;
    if (bFlag == 0)
        sub_82463AE8(pThis);
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}

// 824754A0 - PROVISIONAL name: dispatches a received msg 0xA0 record: advances the read cursor by 0x28 and forwards the data to the session-list entry whose byte +0x50 matches the byte at +5 (vslot 3).
typedef void (*NetSessVfnEntry_t)(void* pRet, char* pEntry, char* pData);
unsigned int* cNetGameSessionManager_DispatchRecvA0_824754A0(unsigned int* pOut, char* pThis, unsigned int nMsgId, int nUnused, char* pData)
{
    if (nMsgId == 0xA0) {
        *(int*)(pThis + 0x10) += 0x28;
        char* pNode = *(char**)(g_pSessionComm_82DE3EA0 + 0x2BC);
        unsigned char nKey = (unsigned char)*(unsigned int*)(pData + 5);
        char* pEntry = 0;
        while (pNode != 0) {
            if ((unsigned char)(*(char**)(pNode + 0xC))[0x50] == nKey) {
                pEntry = *(char**)(pNode + 0xC);
                break;
            }
            pNode = *(char**)(pNode + 4);
        }
        unsigned char ret[8];
        // ORIGINAL BUG: pEntry is NULL when no entry matches (or the list is empty) and its vtable is dereferenced anyway
        (*(NetSessVfnEntry_t*)(*(char**)pEntry + 0xC))(ret, pEntry, pData);
    }
    *pOut = 1;
    return pOut;
}

// 82475590 - PROVISIONAL name: resets the record's link state (+0x58/+0x60 = 1, +0x5C = 1000, +0x65 = 1) and bumps the byte at +0x25.
void cNetGameSessionManager_ResetLinkState_82475590(int* pRet, char* pArg)
{
    *(int*)(pArg + 0x60) = 1;
    *(int*)(pArg + 0x58) = 1;
    *(char*)(pArg + 0x65) = 1;
    unsigned char nByte = *(unsigned char*)(pArg + 0x25);
    *(short*)(pArg + 0x5C) = 0x3E8;
    *(char*)(pArg + 0x25) = (char)(nByte + 1);
    *pRet = g_nSessionOk_8309153C;
}

// 824755C8 - PROVISIONAL name: fills a create record from the source and allocates its 0x108-byte zeroed payload buffer.
unsigned int* cNetGameSessionManager_BuildCreateRecord_824755C8(unsigned int* pOut, char* pSrc, unsigned char* pOutType, char* pRec)
{
    *(unsigned int*)(pRec + 8) = *(unsigned int*)(pSrc + 0x60);
    *(unsigned int*)(pRec + 4) = *(unsigned int*)(pSrc + 0x58);
    *(float*)(pRec + 0x10) = g_f820722DC;
    pRec[3] = 1;
    *(void**)(pRec + 0x14) = 0;
    *(unsigned short*)(pRec + 0xC) = *(unsigned short*)(pSrc + 0x5C);
    void* p = operator new(0x108, eMem_Default, s_cNetGameSessionManager_File, 0x42);
    *(void**)(pRec + 0x14) = p;
    memset(p, 0, 0x108);
    *pOutType = 1;
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}

// 82475730 - PROVISIONAL name: looks up the entry in the session comm's list (+0x2BC) whose byte +0x50 equals the player's byte +0x24, copies a 15-wchar name (entry+0x74) into the player's +0x1F4, sets state 1 and the peer byte.
unsigned int* cNetGameSessionManager_AssignPlayerName_82475730(unsigned int* pOut, int nUnused, char* pArg)
{
    char* pPlayer = *(char**)(pArg + 0xC4);
    *pOut = g_nSessionOk_8309153C;
    char* pNode = *(char**)(g_pSessionComm_82DE3EA0 + 0x2BC);
    char* pPeer = *(char**)(g_pSessionComm_82DE3EA0 + 0x32C);
    unsigned char nKey = (unsigned char)pPlayer[0x24];
    char* pEntry = 0;
    while (pNode != 0) {
        if ((unsigned char)(*(char**)(pNode + 0xC))[0x50] == nKey) {
            pEntry = *(char**)(pNode + 0xC);
            break;
        }
        pNode = *(char**)(pNode + 4);
    }
    char* pDst = pPlayer + 0x1F4;
    // ORIGINAL BUG: when no entry matches, the name source is NULL + 0x74 (invalid pointer)
    sub_82AB9DE0(pDst, pEntry + 0x74, 0xF);
    *(unsigned short*)(pDst + 0x1E) = 0;
    *(int*)(pPlayer + 0x44) = 1;
    pPlayer[0x26] = pPeer[0x50];
    return pOut;
}

// 824757D0 - PROVISIONAL name: handles a received join-accept record (id at +1, peer byte at +9): marks the object slot used, binds it to the local session (state 3) or returns 2 if the peer is unknown.
extern void sub_82399728(void* pRetOut, char* pObj, int nUniqueID); // retail 82399728 (cNonGameBase::Virtual_D8, direct call), declared only
extern char* g_pVoiceSource_82DE27E4;
extern char* g_pObjList_82D98EFC;
unsigned int* cNetGameSessionManager_HandleJoinAccept_824757D0(unsigned int* pOut, char* pData)
{
    int nId = *(int*)(pData + 1);
    int nOk = g_nSessionOk_8309153C;
    unsigned char nPeer = (unsigned char)*(unsigned int*)(pData + 9);
    char* pNode = *(char**)(g_pSessionComm_82DE3EA0 + 0x2BC);
    while (pNode != 0) {
        if ((unsigned char)(*(char**)(pNode + 0xC))[0x50] == nPeer) {
            if (*(char**)(pNode + 0xC) == 0)
                break;
            char* pLocal = g_pVoiceSource_82DE27E4;
            unsigned char ret[8];
            g_pObjList_82D98EFC[nId + 0x20] = 1;
            sub_82399728(ret, pLocal, nId);
            *(int*)(pLocal + 0xC0) = nId;
            *pOut = nOk;
            char* pSess = *(char**)(pLocal + 0xC4);
            *(int*)(pSess + 0x44) = 3;
            pSess[0x26] = nPeer;
            return pOut;
        }
        pNode = *(char**)(pNode + 4);
    }
    *pOut = 2;
    return pOut;
}

// 824758B0 - PROVISIONAL name: sends the 0xAB record (0x108 bytes: id, owner byte +0x304, name string from owner +0x308) on comm type 1.
extern void sub_82AB6918(char* pDst, char* pSrc, int nLen); // retail 82AB6918 (bounded string copy), declared only
unsigned int* cNetGameSessionManager_SendNameRecord_824758B0(unsigned int* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x108];
    rec[0] = 0xAB;
    char* pOwner = *(char**)(pThis + 0x40);
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    sub_82AB6918((char*)rec + 5, pOwner + 0x308, 0xFF);
    rec[0x105] = (unsigned char)*(unsigned int*)(pOwner + 0x304);
    rec[0x104] = 0;
    pComm->SendMessageTo(1, 0xAB, rec, 0x108);
    *(int*)(pThis + 4) += 0x108;
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}

// 82475950 - PROVISIONAL name: unless g_pSessionBlock_82DE3EA8 is set, sends the 0xAA record (0x108 bytes: id, name from owner +0x308, owner bytes +0x304/+0x40C/+0x410) built in the arg's buffer.
extern int g_pSessionBlock_82DE3EA8; // DAT_82DE3EA8
Fun_Runtime::RetVal* cNetGameSessionManager_SendNameRecordAA_82475950(Fun_Runtime::RetVal* pOut, char* pThis, int nUnused, char* pArg, cNetComm* pComm)
{
    if (g_pSessionBlock_82DE3EA8 != 0) {
        *(int*)pOut = g_nSessionOk_8309153C;
        return pOut;
    }
    unsigned char* pRec = *(unsigned char**)(pArg + 0x14);
    char* pOwner = *(char**)(pThis + 0x40);
    pRec[0] = 0xAA;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    pRec[0x105] = (unsigned char)*(unsigned int*)(pOwner + 0x304);
    pRec[0x106] = (unsigned char)*(unsigned int*)(pOwner + 0x40C);
    pRec[0x107] = (unsigned char)*(unsigned int*)(pOwner + 0x410);
    sub_82AB6918((char*)pRec + 5, pOwner + 0x308, 0xFF);
    pRec[0x104] = 0;
    Fun_Runtime::RetVal r = pComm->SendMessageTo(1, 0xAA, pRec, 0x108);
    *pOut = r;
    *(int*)(pThis + 4) += 0x108;
    return pOut;
}

// 82475A18 - PROVISIONAL name: no-op record handler, returns the session-ok value.
void cNetGameSessionManager_ApplyRecordNoop_82475A18(int* pRet)
{
    *pRet = g_nSessionOk_8309153C;
}

extern void* g_pUnknown82DE267C;          // retail 82DE267C
extern RWS::CEventId g_evUnknown8307100C; // retail 8307100C

// retail 82389538 - PROVISIONAL name: resets the session's state, notifies every listener and sends a message.
void sub_82389538(char* pObj)
{
    char* pList = (char*)g_pUnknown82DE267C + 0x2C090;
    *(int*)(*(char**)(pObj + 0x274) + 0x10) = 0;
    *(int*)(*(char**)(pObj + 0x274) + 0x20) = 0;
    for (unsigned short i = 0; i < (*(void***)(pList + 4) ? *(void***)(pList + 8) - *(void***)(pList + 4) : 0); ++i)
    {
        void* pItem = (*(void***)(pList + 4))[i];
        typedef void (*tVirtualC)(void* pThis);
        (*reinterpret_cast<tVirtualC**>(pItem))[0xc / 4](pItem);
    }
    RWS::CMsg message(g_evUnknown8307100C, 0);
    RWS::SendMsg(message);
    pObj[0x1d5] = 1;
}
