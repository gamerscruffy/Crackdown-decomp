// cNetGrenade.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetGrenade.cpp
// Raw-offset pass; names are PROVISIONAL.
#include "fundamental/Memory.h"
#include "networkcore/cNetComm.h"

extern unsigned int* cNetWeapon_BuildCreateRecord_8247A790(unsigned int* pOut, char* pSrc, unsigned char* pCounter, char* pRec); // cNetWeapon.cpp
extern unsigned int* sub_8247A9B0(unsigned int* pOut, char* pThis, unsigned char nType, int nUnused, char* pArg); // retail 8247A9B0 (cNetWeapon.cpp)
typedef unsigned int* (*NetGrenadeVfn_t)(void* pRetOut, void* pThis, char* pArg);
extern unsigned int* sub_8247AF20(unsigned int* pOut, char* pThis, int nMsgId, int nUnused, char* pData); // retail 8247AF20 (cNetWeapon.cpp), declared only
typedef unsigned int* (*NetGrenadeVfnRecv_t)(unsigned int* pOut, void* pThis, char* pData);
extern void sub_823629B0(char* pObj); // retail 823629B0, declared only
extern void sub_8213C980(void* pTmp, void* pArg);              // retail 8213C980, declared only
extern void sub_82462D98(void* pTmp, char* pOut);               // retail 82462D98, declared only
extern void sub_82AB6918(char* pDst, char* pSrc, int nLen);     // retail 82AB6918 (bounded string copy), declared only
extern unsigned int g_u_82C3E470;                               // default id when the owner has no +0xBC entry
typedef void* (*NetGrenadeVfnObj_t)(void* pThis);
extern const float g_f820722CC; // retail 820722CC (1.0f)
typedef void (*NetGrenadeVfnMat_t)(void* pThis, float* pOut);
extern void sub_82462E60(char* pSrc, float* pOut); // retail 82462E60, declared only
extern void sub_82463AE8(char* pThis); // retail 82463AE8 (cNetBase.cpp), declared only
extern unsigned g_u_8306BC4C; // class descriptor id
typedef unsigned char (*NetGrenadeVfnQ_t)(void* pThis, unsigned nId);
extern unsigned int g_NetGrenadeOk_8309153C; // DAT_8309153C

static const char s_cNetGrenade_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetGrenade.cpp";

// 82475E40 - PROVISIONAL name: builds the grenade part of the create record (+0x4A..+0x5C) and bumps the part counter.
unsigned int* cNetGrenade_BuildCreateRecord_82475E40(unsigned int* pOut, char* pSrc, unsigned char* pCounter, char* pRec)
{
    unsigned int tmp;
    cNetWeapon_BuildCreateRecord_8247A790(&tmp, pSrc, pCounter, pRec);
    unsigned char nCount = *pCounter;
    *(unsigned int*)(pRec + 0x50) = *(unsigned int*)(pSrc + 0x90);
    *(unsigned int*)(pRec + 0x4C) = *(unsigned int*)(pSrc + 0x88);
    *(unsigned int*)(pRec + 0x58) = 0;
    pRec[0x4B] = 1;
    pRec[0x4A] = 0;
    *(unsigned short*)(pRec + 0x54) = *(unsigned short*)(pSrc + 0x8C);
    char* p = (char*)operator new(6, eMem_Default, s_cNetGrenade_File, 0x63);
    *(char**)(pRec + 0x5C) = p;
    p[5] = 0;
    *pCounter = nCount + 1;
    *pOut = g_NetGrenadeOk_8309153C;
    return pOut;
}

extern unsigned char cNetEquipment_SyncRecordField_824743D8(char* pThis, unsigned char nMode, char* pRec); // cNetEquipment.cpp

// 82475EE0 - PROVISIONAL name: record-field sync: mode 3 copies the byte at +0x174 into the record's sub-object (+0x14)+5 and returns whether it changed, mode 4 returns 1, other modes defer to cNetEquipment_SyncRecordField.
unsigned char cNetGrenade_SyncRecordField_82475EE0(char* pThis, unsigned char nMode, char* pRec)
{
    if (nMode == 3)
    {
        char* pSub = *(char**)(pRec + 0x14);
        unsigned char nVal = (unsigned char)pThis[0x174];
        if ((unsigned char)pSub[5] == nVal)
            return 0;
        pSub[5] = nVal;
        return 1;
    }
    if (nMode == 4)
        return 1;
    return cNetEquipment_SyncRecordField_824743D8(pThis, nMode, pRec);
}

// 82475F30 - PROVISIONAL name: for message type 3 forwards to vslot 0xA0, otherwise the base handler; returns the callee's result code.
unsigned int* cNetGrenade_HandleType_82475F30(unsigned int* pOut, char* pThis, unsigned char nType, int nUnused, char* pArg)
{
    unsigned char tmp[16];
    unsigned int* pRes;
    *pOut = g_NetGrenadeOk_8309153C;
    if (nType == 3)
        pRes = (*(NetGrenadeVfn_t*)(*(char**)pThis + 0xA0))(tmp + 4, pThis, pArg);
    else
        pRes = sub_8247A9B0((unsigned int*)tmp, pThis, nType, nUnused, pArg);
    *pOut = *pRes;
    return pOut;
}

// 82475FA8 - PROVISIONAL name: sends the 0xA5 record (6 bytes: id + byte at +0x174) held in the arg's buffer.
Fun_Runtime::RetVal* cNetGrenade_SendRecordA5_82475FA8(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm, char* pArg)
{
    unsigned char* pRec = *(unsigned char**)(pArg + 0x14);
    char* pObj = *(char**)(pThis + 0x40);
    if (pObj != 0)
        (*(NetGrenadeVfnQ_t*)(**(char***)(pObj + 0x34) + 4))(pObj + 0x34, g_u_8306BC4C);
    pRec[0] = 0xA5;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    pRec[5] = (unsigned char)pThis[0x174];
    Fun_Runtime::RetVal r = pComm->SendMessageTo((unsigned char)*(unsigned int*)(pArg + 8), 0xA5, pRec, 6);
    *(int*)(pThis + 4) += 6;
    *pOut = r;
    return pOut;
}

// 82476050 - PROVISIONAL name: dispatches a received grenade message id (0xA5 -> vslot 0xA4, others to the weapon base).
unsigned int* cNetGrenade_DispatchRecv_82476050(unsigned int* pOut, char* pThis, int nMsgId, int nUnused, char* pData)
{
    if (nMsgId != 0xA5)
        sub_8247AF20(pOut, pThis, nMsgId, nUnused, pData);
    else
        (*(NetGrenadeVfnRecv_t*)(*(char**)pThis + 0xA4))(pOut, pThis, pData);
    return pOut;
}

// 824760A0 - PROVISIONAL name: applies a received 0xA5 record: advances the read cursor by 6 and fires sub_823629B0 on the attached grenade object.
unsigned int* cNetGrenade_ApplyRecordA5_824760A0(unsigned int* pOut, char* pThis)
{
    char* pObj = *(char**)(pThis + 0x40);
    *(int*)(pThis + 0x10) += 6;
    if (pObj != 0 && (*(NetGrenadeVfnQ_t*)(**(char***)(pObj + 0x34) + 4))(pObj + 0x34, g_u_8306BC4C) != 0)
        sub_823629B0(*(char**)(pThis + 0x40));
    else
        sub_823629B0(0);
    *pOut = 1;
    return pOut;
}

// 82476170 - PROVISIONAL name: builds and sends the 0x69-byte grenade info record (msg 0xB) and advances the sent-byte counter.
Fun_Runtime::RetVal* cNetGrenade_SendInfoRecord_82476170(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x69];
    unsigned char tmp[0x28];
    char* pObj = *(char**)(pThis + 0x40);
    rec[0] = 0xB;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    unsigned int* pId = *(unsigned int**)(pObj + 0xBC);
    if (pId == 0)
        pId = &g_u_82C3E470;
    *(unsigned int*)(rec + 5) = *pId;
    sub_8213C980(tmp, (*(NetGrenadeVfnObj_t*)(*(char**)pObj + 0x150))(pObj));
    sub_82462D98(tmp, (char*)rec + 0x39);
    *(unsigned int*)(rec + 9) = (unsigned char)pThis[0x26];
    *(unsigned int*)(rec + 0xD) = (unsigned char)pThis[0x23];
    sub_82AB6918((char*)rec + 0x19, *(char**)(*(char**)(*(char**)(pThis + 0x40) + 0x98) + 0x34), 0x1F);
    rec[0x38] = 0;
    *pOut = pComm->SendMessageTo(1, 0xB, rec, 0x69);
    *(int*)(pThis + 4) += 0x69;
    return pOut;
}

// 82476290 - PROVISIONAL name: builds and sends the 0x83 transform record (0x35 bytes) from the object's matrix.
Fun_Runtime::RetVal* cNetGrenade_SendTransformRecord_82476290(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x35];
    float m[0x18 / 4 * 4];
    rec[0] = 0x83;
    char* pObj = *(char**)(pThis + 0x40);
    m[0] = g_f820722CC; m[1] = 0.0f; m[2] = 0.0f;
    m[4] = 0.0f; m[5] = g_f820722CC; m[6] = 0.0f;
    m[8] = 0.0f; m[9] = 0.0f; m[10] = g_f820722CC;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    (*(NetGrenadeVfnMat_t*)(*(char**)pObj + 0x14C))(pObj, m);
    sub_82462D98(m, (char*)rec + 5);
    *pOut = pComm->SendMessageTo(1, 0x83, rec, 0x35);
    *(int*)(pThis + 4) += 0x35;
    return pOut;
}

// 82476370 - PROVISIONAL name: for received msg 0x83 reads the transform record into a matrix and sets it on the object (vslot 0xAC).
unsigned int* cNetGrenade_RecvTransform_82476370(unsigned int* pOut, char* pThis, int nMsgId, int nUnused, char* pData)
{
    if (nMsgId == 0x83) {
        char* pObj = *(char**)(pThis + 0x40);
        float m[24];
        m[0] = g_f820722CC; m[1] = 0.0f; m[2] = 0.0f;
        m[4] = 0.0f; m[5] = g_f820722CC; m[6] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = g_f820722CC;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f;
        *(int*)(pThis + 0x10) += 0x35;
        sub_82462E60(pData + 5, m);
        (*(NetGrenadeVfnMat_t*)(*(char**)pObj + 0xAC))(pObj, m);
        sub_82463AE8(pThis);
    }
    *pOut = 1;
    return pOut;
}
