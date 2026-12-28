// cNetExplosion.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetExplosion.cpp
// Raw-offset pass: the explosion/record layouts are not modeled yet. Names are PROVISIONAL.
#include "networkcore/cNetComm.h"
#include "fundamental/Memory.h"
#include "fundamental/cParser.h"

extern int g_nSessionOk_8309153C;     // DAT_8309153C
extern const float g_f820722DC;       // retail 820722DC (0.0f)
extern unsigned int g_u_82C3E470;      // default id when the owner has no +0xBC entry
extern void sub_82AB6918(char* pDst, char* pSrc, int nLen);   // retail 82AB6918 (bounded string copy), declared only
extern char* g_pSessionComm_82DE3EA0;     // DAT_82DE3EA0
extern char* g_pVoiceSource_82DE27E4;     // DAT_82DE27E4
extern void sub_82AB9DE0(void* pDst, const void* pSrc, int nCount); // retail 82AB9DE0 (wide strncpy), declared only
int* cNetExplosion_LoadProfileName_82474E48(int* pOut, char* pUnused, wchar_t* pDestName);
extern int g_nSessionFailed_82C62588;      // DAT_82C62588
extern void sub_824F63B0(char* pArg); // retail 824F63B0, declared only
typedef int (*NetExplVfn40_t)(char* pThis);
typedef void (*NetExplVfn58_t)(void* pRet, char* pThis);
static const char s_cNetExplosion_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetExplosion.cpp";

// 824748E8 - PROVISIONAL name: fills a create record from the source and allocates its 0x15-byte payload buffer.
unsigned int* cNetExplosion_BuildCreateRecord_824748E8(unsigned int* pOut, char* pSrc, unsigned char* pOutType, char* pRec)
{
    *pOutType = 1;
    *(unsigned int*)(pRec + 8) = *(unsigned int*)(pSrc + 0x60);
    *(unsigned int*)(pRec + 4) = *(unsigned int*)(pSrc + 0x58);
    *(float*)(pRec + 0x10) = g_f820722DC;
    pRec[3] = 1;
    pRec[2] = 0;
    *(unsigned short*)(pRec + 0xC) = *(unsigned short*)(pSrc + 0x5C);
    *(void**)(pRec + 0x14) = operator new(0x15, eMem_Default, s_cNetExplosion_File, 0x5C);
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}

// 82474990 - PROVISIONAL name: builds and sends the 0x69-byte info record (msg 0xB: id, peer/slot bytes, 0x1F-byte name at +0x19).
Fun_Runtime::RetVal* cNetExplosion_SendInfoRecord_82474990(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x69];
    rec[0] = 0xB;
    char* pObj = *(char**)(pThis + 0x40);
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    unsigned int* pId = *(unsigned int**)(pObj + 0xBC);
    if (pId == 0)
        pId = &g_u_82C3E470;
    *(unsigned int*)(rec + 5) = *pId;
    *(unsigned int*)(rec + 9) = (unsigned char)pThis[0x26];
    *(unsigned int*)(rec + 0xD) = (unsigned char)pThis[0x23];
    sub_82AB6918((char*)rec + 0x19, *(char**)(*(char**)(pObj + 0x98) + 0x34), 0x1F);
    rec[0x38] = 0;
    *(int*)(pThis + 4) += 0x69;
    *pOut = pComm->SendMessageTo(1, 0xB, rec, 0x69);
    return pOut;
}

// 82474A80 - PROVISIONAL name: sends a 0x15-byte record (msg id = record byte 0) on comm type 1.
Fun_Runtime::RetVal* cNetExplosion_SendRecord_82474A80(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    // ORIGINAL BUG: the record buffer is never filled before it is sent (retail build stripped the fill)
    unsigned char rec[0x15];
    *(int*)pOut = g_nSessionOk_8309153C;
    *pOut = pComm->SendMessageTo(1, rec[0], rec, 0x15);
    *(int*)(pThis + 4) += 0x15;
    return pOut;
}

// 82474AF8 - PROVISIONAL name: when the flag byte is clear, forwards the received record to the object's vslot 0x60.
typedef void (*NetExplVfn60_t)(void* pRet, char* pThis, char* pArg);
unsigned int* cNetExplosion_DispatchIfClear_82474AF8(unsigned int* pOut, char* pThis, unsigned char nFlag, int nUnused, char* pArg)
{
    *pOut = g_nSessionOk_8309153C;
    if (nFlag == 0) {
        unsigned char ret[8];
        (*(NetExplVfn60_t*)(*(char**)pThis + 0x60))(ret, pThis, pArg);
    }
    return pOut;
}

// 82474B58 - PROVISIONAL name: sends the 0x15-byte record held in the arg's buffer (msg id = record byte 0, type from arg +8).
Fun_Runtime::RetVal* cNetExplosion_SendBufferedRecord_82474B58(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm, char* pArg)
{
    unsigned char* pRec = *(unsigned char**)(pArg + 0x14);
    Fun_Runtime::RetVal r = pComm->SendMessageTo((unsigned char)*(unsigned int*)(pArg + 8), pRec[0], pRec, 0x15);
    *(int*)(pThis + 4) += 0x15;
    *pOut = r;
    return pOut;
}

// 82474BC8 - PROVISIONAL name: dispatches a received message id (0x85 -> vslot 0x64, 0x86 -> vslot 0x68, others return 1).
typedef void (*NetExplVfnRecv_t)(unsigned int* pOut, char* pThis, char* pData);
unsigned int* cNetExplosion_DispatchRecv_82474BC8(unsigned int* pOut, char* pThis, unsigned int nMsgId, int nUnused, char* pData)
{
    if (nMsgId == 0x85)
        (*(NetExplVfnRecv_t*)(*(char**)pThis + 0x64))(pOut, pThis, pData);
    else if (nMsgId == 0x86)
        (*(NetExplVfnRecv_t*)(*(char**)pThis + 0x68))(pOut, pThis, pData);
    else
        *pOut = 1;
    return pOut;
}

// 82474C90 - PROVISIONAL name: receive handler for a 0x15-byte record: only advances the read cursor.
void cNetExplosion_ApplyRecord_82474C90(int* pRet, char* pThis)
{
    *pRet = 1;
    *(int*)(pThis + 0x10) += 0x15;
}

// 82474CA8 - PROVISIONAL name: resets the link fields (+0x58 = 1, +0x5C = 1000, +0x60 = 0) and bumps the byte at +0x25.
void cNetExplosion_ResetLinkState_82474CA8(int* pRet, char* pThis)
{
    *(int*)(pThis + 0x60) = 0;
    unsigned char nByte = *(unsigned char*)(pThis + 0x25);
    *(short*)(pThis + 0x5C) = 0x3E8;
    *(int*)(pThis + 0x58) = 1;
    *(char*)(pThis + 0x25) = (char)(nByte + 1);
    *pRet = g_nSessionOk_8309153C;
}

// 82474CE0 - PROVISIONAL name: fills an output record from the link fields (+0x58/+0x5C/+0x60) with a zeroed float and sets the flag byte.
void cNetExplosion_FillLinkRecord_82474CE0(int* pRet, char* pThis, char* pFlag, char* pRec)
{
    *(int*)(pRec + 8) = *(int*)(pThis + 0x60);
    *(int*)(pRec + 4) = *(int*)(pThis + 0x58);
    *(float*)(pRec + 0x10) = g_f820722DC;
    *(char*)(pRec + 3) = 1;
    *(int*)(pRec + 0x14) = 0;
    *(short*)(pRec + 0xC) = *(unsigned short*)(pThis + 0x5C);
    *(char*)pFlag = 1;
    *pRet = g_nSessionOk_8309153C;
}

// 82474D28 - PROVISIONAL name: sends the 0xA0 record (0x28 bytes: id, peer byte, byte from the voice source's +0x4D8 object, 14-wchar profile name or L"no Profile") through the session-list entry whose byte +0x50 matches pThis+0x26.
Fun_Runtime::RetVal* cNetExplosion_SendProfileRecord_82474D28(Fun_Runtime::RetVal* pOut, char* pThis)
{
    unsigned char rec[0x28];
    unsigned char ret[8];
    char* pNode = *(char**)(g_pSessionComm_82DE3EA0 + 0x2BC);
    unsigned char nKey = (unsigned char)pThis[0x26];
    cNetComm* pEntry = 0;
    while (pNode != 0) {
        if ((unsigned char)(*(char**)(pNode + 0xC))[0x50] == nKey) {
            pEntry = *(cNetComm**)(pNode + 0xC);
            break;
        }
        pNode = *(char**)(pNode + 4);
    }
    rec[0] = 0xA0;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    *(unsigned int*)(rec + 5) = (unsigned char)(*(char**)(g_pSessionComm_82DE3EA0 + 0x328))[0x50];
    rec[9] = *(unsigned char*)(*(char**)(g_pVoiceSource_82DE27E4 + 0x4D8) + 0x13B);
    if (*cNetExplosion_LoadProfileName_82474E48((int*)ret, pThis, (wchar_t*)(rec + 10)) != g_nSessionOk_8309153C) {
        sub_82AB9DE0(rec + 10, L"no Profile", 14);
        *(unsigned short*)(rec + 0x26) = 0;
    }
    *(int*)(pThis + 4) += 0x28;
    // ORIGINAL BUG: pEntry is NULL when no list entry matches pThis+0x26 and is used as the comm anyway
    *pOut = pEntry->SendMessageTo(1, 0xA0, rec, 0x28);
    return pOut;
}

// 82474E48 - PROVISIONAL name: reads the "Profile" string (16 wchars) from D:\network.ini; returns the session ok code, or g_nSessionFailed (after logging) when the file/entry is missing.
int* cNetExplosion_LoadProfileName_82474E48(int* pOut, char* pUnused, wchar_t* pDestName)
{
    Fun_Runtime::cParser parser;
    int nResult;
    if (!parser.Init(L"D:\\network.ini")) {
        NetworkCoreLog(g_pNetworkLog, L"Could not find network.ini");
        nResult = g_nSessionFailed_82C62588;
    } else if (parser.Have(L"Profile") && parser.HaveString(pDestName, 0x10)) {
        nResult = g_nSessionOk_8309153C;
    } else {
        NetworkCoreLog(g_pNetworkLog, L"network.ini invalid");
        nResult = g_nSessionFailed_82C62588;
    }
    *pOut = nResult;
    parser.~cParser();
    return pOut;
}

// 82474F40 - PROVISIONAL name: assigns the local (flag clear) or remote (flag set) session peer to the arg's session object: copies the peer's 15-wchar name to +0x120 (and a narrowed copy to arg +0x1534), sets state 2 and the peer byte, and for the remote peer stores the session's vslot 0x40 result at peer +0x94 and calls vslot 0x58.
unsigned int* cNetExplosion_AssignPeer_82474F40(unsigned int* pOut, int nUnused, unsigned char bRemote, char* pArg)
{
    char* pPeer = bRemote ? *(char**)(g_pSessionComm_82DE3EA0 + 0x32C) : *(char**)(g_pSessionComm_82DE3EA0 + 0x328);
    char* pSess = *(char**)(pArg + 0xC4);
    unsigned short* pName = (unsigned short*)(pSess + 0x120);
    sub_82AB9DE0(pName, pPeer + 0x74, 0xF);
    pName[0xF] = 0;
    *(int*)(pSess + 0x44) = 2;
    pSess[0x26] = pPeer[0x50];
    sub_824F63B0(pArg);
    char* pDst = pArg + 0x1534;
    int i = 0;
    while (*pName != 0 && i < 0xFE) {
        pDst[i] = (char)*pName;
        pName++;
        i++;
    }
    pDst[i] = 0;
    if (bRemote) {
        unsigned char ret[8];
        *(int*)(pPeer + 0x94) = (*(NetExplVfn40_t*)(*(char**)pSess + 0x40))(pSess);
        (*(NetExplVfn58_t*)(*(char**)pSess + 0x58))(ret, pSess);
    }
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}

// retail 824748B0: vtable 820AE9F8 slot 7 (PROVISIONAL name): default replication channel settings.
unsigned int* cNetExplosion_Slot7_824748B0(unsigned int* pOut, char* pRec)
{
    *(int*)(pRec + 0x60) = 1;
    *(short*)(pRec + 0x5C) = 0;
    *(int*)(pRec + 0x58) = 2;
    pRec[0x25] += 1;
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}
