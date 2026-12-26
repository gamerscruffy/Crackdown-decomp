// cNetPlayer.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetPlayer.cpp
// Raw-offset pass; names are PROVISIONAL.
#include "fundamental/Memory.h"
#include "networkcore/cNetComm.h"
#include <stdio.h>

extern unsigned int g_NetPlayerOk_8309153C; // DAT_8309153C

extern unsigned int* sub_82284948(void* pRetOut, void* pArg, char* pObj, int nFlag); // retail 82284948, declared only
extern void* g_pPlayerMgr_82DE2574;                             // DAT_82DE2574
extern char* g_pSessionComm_82DE3EA0;                           // DAT_82DE3EA0
extern unsigned int g_nSendOk_8308DEBC;                          // DAT_8308DEBC

extern void sub_82AB9DE0(void* pDst, const void* pSrc, int nCount); // retail 82AB9DE0 (wide strncpy), declared only
extern void sub_82463AE8(char* pThis); // retail 82463AE8 (cNetBase.cpp), declared only
typedef unsigned char (*NetPlayerVfnB_t)(void* pThis);
typedef unsigned int* (*NetPlayerVfnRecv_t)(unsigned int* pOut, void* pThis, char* pData);
typedef void (*NetPlayerVfnSend_t)(void* pRet, void* pThis, void* pComm, char* pArg);

static const char s_cNetPlayer_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetPlayer.cpp";

// retail 82463A58 (PROVISIONAL name): applies a player-create record to the net player: sets state 3 (+0x44), copies the record bytes (+9 -> +0x26, +0xD -> +0x23), sets +0x1D, and moves to state 4 when the session state (+0x14 of the session comm) is 0 or 2 and the player's owner byte matches the local one (comm +0x328 -> +0x50). Returns the send-OK code.
void sub_82463A58(unsigned int* pRet, char* pThis, char* pRec)
{
    *(int*)(pThis + 0x44) = 3;
    pThis[0x26] = (char)*(unsigned int*)(pRec + 9);
    unsigned int nOwner = *(unsigned int*)(pRec + 0xD);
    pThis[0x1D] = 1;
    pThis[0x23] = (char)nOwner;
    bool bOk = false;
    if (*(int*)(g_pSessionComm_82DE3EA0 + 0x14) == 2 || *(int*)(g_pSessionComm_82DE3EA0 + 0x14) == 0)
        bOk = true;
    if (bOk && pThis[0x23] == *(char*)(*(int*)(g_pSessionComm_82DE3EA0 + 0x328) + 0x50))
        *(int*)(pThis + 0x44) = 4;
    *pRet = g_nSendOk_8308DEBC;
}

// 82476460 - PROVISIONAL name: resets the record's link state (+0x58/+0x5C = 0, +0x60 = 1) and bumps the byte at +0x25.
void cNetPlayer_ResetLinkState_82476460(int* pRet, char* pArg)
{
    *(short*)(pArg + 0x5C) = 0;
    *(int*)(pArg + 0x58) = 0;
    unsigned char nByte = *(unsigned char*)(pArg + 0x25);
    *(int*)(pArg + 0x60) = 1;
    *(char*)(pArg + 0x25) = (char)(nByte + 1);
    *pRet = g_NetPlayerOk_8309153C;
}

// 82476490 - PROVISIONAL name: builds the net-player create record (0xA-byte payload) from the source player.
unsigned int* cNetPlayer_BuildCreateRecord_82476490(unsigned int* pOut, char* pSrc, unsigned char* pOutType, char* pRec)
{
    *(unsigned int*)(pRec + 8) = *(unsigned int*)(pSrc + 0x60);
    *(unsigned int*)(pRec + 4) = *(unsigned int*)(pSrc + 0x58);
    *(unsigned int*)(pRec + 0x10) = 0;
    pRec[3] = 1;
    *(unsigned short*)(pRec + 0xC) = *(unsigned short*)(pSrc + 0x5C);
    *(void**)(pRec + 0x14) = operator new(0xA, eMem_Default, s_cNetPlayer_File, 0x72);
    *pOutType = 1;
    *pOut = g_NetPlayerOk_8309153C;
    return pOut;
}

// 82476658 - PROVISIONAL name: applies a received player record; in state 4 stores the flag byte on the object and re-registers it.
unsigned int* cNetPlayer_ApplyRecord_82476658(unsigned int* pOut, char* pThis, char* pRec)
{
    unsigned char tmp[16];
    unsigned int nRes = g_NetPlayerOk_8309153C;
    sub_82463A58((unsigned int*)tmp, pThis, pRec);
    char* pObj = *(char**)(pThis + 0x40);
    if (*(int*)(pThis + 0x44) == 4) {
        pObj[0x14F1] = (char)*(unsigned int*)(pRec + 0x69);
        nRes = *sub_82284948(tmp, g_pPlayerMgr_82DE2574, pObj, 1);
        if (*(char**)(g_pSessionComm_82DE3EA0 + 0x328) == 0) {
            *pOut = 2;
            return pOut;
        }
    }
    *pOut = nRes;
    *(unsigned int*)(pThis + 0x140) = *(unsigned int*)(pRec + 0x6D) & 0xFFFF;
    return pOut;
}

// 82476700 - PROVISIONAL name: sends the 0x74 player-name record (0x29 bytes) and advances the sent-byte counter.
Fun_Runtime::RetVal* cNetPlayer_SendNameRecord_82476700(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x29];
    rec[0] = 0x74;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    sub_82AB9DE0(rec + 5, pThis + 0x120, 0xF);
    rec[0x24] = 0;
    rec[0x23] = 0;
    *pOut = pComm->SendMessageTo(1, 0x74, rec, 0x29);
    *(int*)(pThis + 4) += 0x29;
    return pOut;
}

// 82476798 - PROVISIONAL name: skips (returns ok) when the comm is the local one for this player; otherwise dispatches vslot 0x60.
unsigned int* cNetPlayer_DispatchSend_82476798(unsigned int* pOut, char* pThis, int nUnused, char* pArg, char* pComm)
{
    unsigned int nOk = g_NetPlayerOk_8309153C;
    if ((*(NetPlayerVfnB_t*)(*(char**)pComm + 0x10))(pComm) != 0 && (unsigned char)pThis[0x23] == (unsigned char)pComm[0x50]) {
        *pOut = g_NetPlayerOk_8309153C;
        return pOut;
    }
    unsigned char ret[8];
    (*(NetPlayerVfnSend_t*)(*(char**)pThis + 0x60))(ret, pThis, pComm, pArg);
    *pOut = nOk;
    return pOut;
}

// 82476830 - PROVISIONAL name: fills and sends the 0x78 record (0xA bytes) held in the arg's buffer.
Fun_Runtime::RetVal* cNetPlayer_SendRecord78_82476830(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm, char* pArg)
{
    unsigned char* pRec = *(unsigned char**)(pArg + 0x14);
    *(unsigned int*)pOut = g_NetPlayerOk_8309153C;
    pRec[0] = 0x78;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    Fun_Runtime::RetVal r = pComm->SendMessageTo((unsigned char)*(unsigned int*)(pArg + 8), 0x78, pRec, 0xA);
    *(int*)(pThis + 4) += 0xA;
    *pOut = r;
    return pOut;
}

// 824768C8 - PROVISIONAL name: dispatches a received player message id (0x74 -> vslot 0x64, 0x78 -> vslot 0x68).
unsigned int* cNetPlayer_DispatchRecv_824768C8(unsigned int* pOut, char* pThis, int nMsgId, int nUnused, char* pData)
{
    if (nMsgId == 0x74)
        return (*(NetPlayerVfnRecv_t*)(*(char**)pThis + 0x64))(pOut, pThis, pData);
    if (nMsgId == 0x78)
        return (*(NetPlayerVfnRecv_t*)(*(char**)pThis + 0x68))(pOut, pThis, pData);
    *pOut = 1;
    return pOut;
}

// 82476948 - PROVISIONAL name: applies a received 0x74 name record: stores the wide name (+0x120) and a narrow copy on the owner object (+0x1534).
unsigned int* cNetPlayer_ApplyNameRecord_82476948(unsigned int* pOut, char* pThis, char* pRec)
{
    wchar_t* pName = (wchar_t*)(pThis + 0x120);
    char* pObj = *(char**)(pThis + 0x40);
    *(int*)(pThis + 0x10) += 0x29;
    _snwprintf(pName, 0x10, L"%S", pRec + 5);
    char* pNarrow = pObj + 0x1534;
    int i = 0;
    while (*pName != 0 && i < 0xFE) {
        pNarrow[i] = (char)*pName;
        pName++;
        i++;
    }
    pNarrow[i] = 0;
    sub_82463AE8(pThis);
    *pOut = 1;
    return pOut;
}

extern void sub_822864C0(void* pPlayer);
extern void sub_82289C18(void* pPlayer, int n);
extern unsigned int g_n82BAE5F4;
extern unsigned int g_n82E4EB9C;

// retail 82284948: hand pObj to the first free net player (+0x1628 set, +0x1640 empty) in the manager's list at +0x104.
unsigned int* sub_82284948(void* pRetOut, void* pArg, char* pObj, int nFlag)
{
    unsigned int* pResult = (unsigned int*)pRetOut;
    char* pMgr = (char*)g_pPlayerMgr_82DE2574;
    for (char** pNode = **(char****)(pMgr + 0x104); pNode != *(char***)(pMgr + 0x104); pNode = (char**)*pNode)
    {
        char* p = pNode[2];
        if (p[0x1628] == 0 || *(int*)(p + 0x1640) != 0)
            continue;
        sub_822864C0(p);
        *(char**)(p + 0x1640) = pObj;
        *(char**)(pObj + 0x163C) = p;
        *(int*)(p + 0x1964) = 3;
        sub_82289C18(p, 1);
        char* x = *(char**)(pObj + 0x124);
        char* pChar = x ? x - 0x20 : 0;
        typedef void* (*tGet)(void*);
        void* pValue = (*(tGet**)pChar)[0x150 / 4](pChar);
        typedef void (*tSet)(void*, void*);
        (*(tSet**)p)[0xAC / 4](p, pValue);
        if ((unsigned char)nFlag)
            *(char**)(pMgr + 0x110) = p;
        else
            *(char**)(pMgr + 0x1E0) = p;
        *pResult = g_n82E4EB9C;
        return pResult;
    }
    *pResult = g_n82BAE5F4;
    return pResult;
}
