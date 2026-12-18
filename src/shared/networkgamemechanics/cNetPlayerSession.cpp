// cNetPlayerSession.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetPlayerSession.cpp
// Raw-offset pass: the session object layout is not modeled yet. Names are PROVISIONAL.
#include "networkcore/cNetComm.h"
#include <string.h>
#include <stdio.h>

extern int memcpy_s_82AB61F0(void* pDst, unsigned int nDstSize, const void* pSrc, unsigned int nCount); // retail 82AB61F0, declared only
extern void sub_824681E0(void* pRetOut, void* pComm, int nType, int nNetID, void* pMessage, int nSize);  // retail 824681E0, declared only
extern char* g_pVoiceSource_82DE27E4;  // DAT_82DE27E4
extern int g_nVoiceSeq_835AA820;       // DAT_835AA820
extern void sub_82AB9DE0(void* pDst, const void* pSrc, int nCount); // retail 82AB9DE0 (wide strncpy), declared only
extern void sub_82465478(int* pRetOut, void* pComm, int nType, int nMsgId, void* pMessage, int nSize); // cNetComm::SendMessageTo, retail 82465478
extern int g_nSessionFailed_82C62588;    // DAT_82C62588
extern void sub_823C4FD8(void* pMgr);   // retail 823C4FD8 (= cGameSessionManager_RunCallbacks, called with the manager in r3), declared only
extern void sub_823C5888(void* pMgr, void* pPlayer); // retail 823C5888, declared only
extern void sub_82463AE8(char* pThis);   // retail 82463AE8 (cNetBase.cpp), declared only
extern int g_nSessionFlag_82DE3EA8;     // DAT_82DE3EA8
extern int sub_82AB9D98(const void* pA, const void* pB); // retail 82AB9D98 (wide strcmp), declared only
extern char* g_pSessionComm_82DE3EA0;  // DAT_82DE3EA0
extern char* g_pSessionList_82D98EFC;  // DAT_82D98EFC
extern int* sub_824637D8(void* pRetOut); // retail 824637D8, declared only
extern int g_nSessionOk_8309153C;        // DAT_8309153C
extern void sub_824634D8(char* pThis);   // retail 824634D8, declared only (base reset)
extern char* g_pGameSettings_82DE2674;   // DAT_82DE2674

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
        sub_824681E0(ret, g_pSessionComm_82DE3EA0, 3, *(unsigned int*)(pThis + 0x30) & 0xFFFF, pThis + 0x120, 0xD3);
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
