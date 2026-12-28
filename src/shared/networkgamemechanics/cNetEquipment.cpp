// cNetEquipment.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetEquipment.cpp
// Raw-offset pass: the equipment/record layouts are not modeled yet. Names are PROVISIONAL.
#include "networkcore/cNetComm.h"
#include "fundamental/Memory.h"

extern int g_nSessionOk_8309153C;     // DAT_8309153C
extern const float g_f820722DC;       // retail 820722DC (0.0f)
extern void cNetProp_BuildCreateRecord_82477ED0(unsigned int* pOutValue, char* pSrc, unsigned char* pOutType, char* pRec); // cNetProp.cpp
extern int g_pSessionBlock_82DE3EA8;   // DAT_82DE3EA8
extern unsigned int g_u_82C3E470;      // default id when the owner has no +0xBC entry
extern void sub_8213C980(void* pTmp, void* pArg);            // retail 8213C980, declared only
extern void sub_82462D98(void* pTmp, char* pOut);             // retail 82462D98, declared only
extern void sub_82AB6918(char* pDst, char* pSrc, int nLen);   // retail 82AB6918 (bounded string copy), declared only
typedef void* (*NetEquipVfn_t)(void* pThis);
extern void cNetProp_BuildStateRecord_824781C8(char* pThis, unsigned char* pRec); // cNetProp.cpp
extern void cNetProp_BuildOwnerRecord_82478998(char* pThis, unsigned char* pRec); // cNetProp.cpp
extern Fun_Runtime::RetVal g_Ret8306A0F4;  // DAT_8306A0F4
extern int g_nSessionFailed_82C62588;      // DAT_82C62588
extern void sub_82463AE8(char* pThis);     // retail 82463AE8 (cNetBase.cpp), declared only
extern char* sub_82391680(int nUniqueID, const void* pClass);   // GOM::FindObjectByUniqueID, retail 82391680, declared only
extern void sub_82399B58(char* pThis, char* pOwner);            // cNonGameBase::SetOwner, retail 82399B58, declared only
extern unsigned int* cNetProp_ApplyMotionRecord_82478C48(unsigned int* pOut, char* pThis, char* pData);  // retail 82478C48 (cNetProp.cpp)
static const char s_cNetEquipment_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetEquipment.cpp";

// 82474170 - PROVISIONAL name: builds the prop create record, then replaces its 0x11-byte buffer (+0x2C) and fills the equipment fields from the source.
unsigned int* cNetEquipment_BuildCreateRecord_82474170(unsigned int* pOut, char* pSrc, unsigned char* pOutType, char* pRec)
{
    unsigned int tmp[4];
    cNetProp_BuildCreateRecord_82477ED0(tmp, pSrc, pOutType, pRec);
    unsigned char nType = *pOutType;
    if (*(void**)(pRec + 0x2C) != 0) {
        Fun_Runtime::cMemoryBlock block(*(void**)(pRec + 0x2C), Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        *(void**)(pRec + 0x2C) = 0;
    }
    *(void**)(pRec + 0x2C) = operator new(0x11, eMem_Default, s_cNetEquipment_File, 0x5C);
    *(unsigned int*)(pRec + 0x38) = *(unsigned int*)(pSrc + 0x80);
    *(unsigned int*)(pRec + 0x34) = *(unsigned int*)(pSrc + 0x78);
    *(float*)(pRec + 0x40) = g_f820722DC;
    pRec[0x33] = 1;
    pRec[0x32] = 0;
    *(unsigned short*)(pRec + 0x3C) = *(unsigned short*)(pSrc + 0x7C);
    *pOutType = nType + 1;
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}

// 82474230 - PROVISIONAL name: unless g_pSessionBlock_82DE3EA8 is set, builds and sends the 0x69-byte info record (msg 0xB, same layout as cNetVehicle's info record).
unsigned int* cNetEquipment_SendInfoRecord_82474230(unsigned int* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x69];
    unsigned char tmp[0x28];
    if (g_pSessionBlock_82DE3EA8 != 0) {
        *pOut = g_nSessionOk_8309153C;
        return pOut;
    }
    char* pObj = *(char**)(pThis + 0x40);
    rec[0] = 0xB;
    *(unsigned int*)(rec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    unsigned int* pId = *(unsigned int**)(pObj + 0xBC);
    if (pId == 0)
        pId = &g_u_82C3E470;
    *(unsigned int*)(rec + 5) = *pId;
    *(unsigned int*)(rec + 9) = (unsigned char)pThis[0x26];
    *(unsigned int*)(rec + 0xD) = (unsigned char)pThis[0x23];
    sub_8213C980(tmp, (*(NetEquipVfn_t*)(*(char**)pObj + 0x150))(pObj));
    sub_82462D98(tmp, (char*)rec + 0x39);
    sub_82AB6918((char*)rec + 0x19, *(char**)(*(char**)(*(char**)(pThis + 0x40) + 0x98) + 0x34), 0x1F);
    rec[0x38] = 0;
    *(int*)(pThis + 4) += 0x69;
    pComm->SendMessageTo(1, 0xB, rec, 0x69);
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}

extern unsigned char cNetProp_IsOwnerRecordDirty_82478130(char* pThis, int nUnused, char* pArg); // cNetProp.cpp

// 824743D8 - PROVISIONAL name: per-mode dirty check for the equipment record (mode 1: base check, then syncs record +0xD from the owner's +0x4B0; mode 2: always dirty; others: base check).
unsigned char cNetEquipment_SyncRecordField_824743D8(char* pThis, unsigned char nMode, char* pRec)
{
    switch (nMode)
    {
    case 1:
    {
        if (cNetProp_IsOwnerRecordDirty_82478130(pThis, nMode, pRec) != 0)
            return 1;
        char* pObj = *(char**)(pThis + 0x40);
        char* pOut = *(char**)(pRec + 0x14);
        if (pObj != 0) {
            int nVal = *(int*)(pObj + 0x4B0);
            if (*(int*)(pOut + 0xD) != nVal) {
                *(int*)(pOut + 0xD) = nVal;
                return 1;
            }
        }
        return 0;
    }
    case 2:
        return 1;
    }
    return cNetProp_IsOwnerRecordDirty_82478130(pThis, nMode, pRec);
}

// 82474478 - PROVISIONAL name: applies a received equipment state byte (rec +2): when the object's flag byte +0x170 differs from it (and the session block is clear), calls vslot 0x80 (flag set) or 0x84 (clear) and stores the flag back.
typedef void (*NetEquipVfnToggle_t)(void* pRet, char* pThis);
unsigned int* cNetEquipment_ApplyStateFlag_82474478(unsigned int* pOut, char* pThis, int nUnused, char* pRec)
{
    if ((unsigned int)g_pSessionBlock_82DE3EA8 == 0) {
        unsigned char nFlag = (unsigned char)pThis[0x170];
        if (nFlag != (unsigned char)pRec[2]) {
            unsigned char ret[8];
            unsigned char nNew;
            if (nFlag != 0) {
                (*(NetEquipVfnToggle_t*)(*(char**)pThis + 0x80))(ret, pThis);
                nNew = 1;
            } else {
                (*(NetEquipVfnToggle_t*)(*(char**)pThis + 0x84))(ret, pThis);
                nNew = 0;
            }
            pRec[2] = nNew;
        }
    }
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}

extern char* sub_82396CF0(char* pObj);                                   // cGameBase::RetCharacterOwner (retail 82396CF0), declared only
unsigned int cNetProp_UpdateSendState_824783D8(char* pThis, char* pState, char* pArg); // cNetProp.cpp

// 82474518 - PROVISIONAL name: forwards to 824783D8 only when the owner is in state 1 (+0x4B0) and is not the object the owning character is currently holding.
unsigned int cNetEquipment_ForwardIfActive_82474518(char* pThis, int nArg1, int nArg2)
{
    char* pObj = *(char**)(pThis + 0x40);
    if (pObj == 0)
        return 0;
    char* pChar = sub_82396CF0(pObj);
    if (pChar != 0 && (pChar[0x1551] & 0x20) != 0 && *(char**)(pChar + 0x15D4) != 0) {
        char* pHeld = ((pChar[0x1551] & 0x20) != 0) ? *(char**)(pChar + 0x15D4) : 0;
        if (pHeld == pObj)
            return 0;
    }
    if (*(int*)(pObj + 0x4B0) != 1)
        return 0;
    return cNetProp_UpdateSendState_824783D8(pThis, (char*)nArg1, (char*)nArg2);
}

// 824745C0 - PROVISIONAL name: builds the prop state record, appends the owner's +0x4B0 value at +0x2B and sends the 0x2F-byte record (msg id = record byte 0).
Fun_Runtime::RetVal* cNetEquipment_SendStateRecord_824745C0(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x2F];
    char* pObj = *(char**)(pThis + 0x40);
    cNetProp_BuildStateRecord_824781C8(pThis, rec);
    *(int*)(rec + 0x2B) = *(int*)(pObj + 0x4B0);
    *pOut = pComm->SendMessageTo(1, rec[0], rec, 0x2F);
    *(int*)(pThis + 4) += 0x2F;
    return pOut;
}

// 82474640 - PROVISIONAL name: builds the owner record in the arg's buffer, appends the owner's +0x4B0 value at +0xD and sends the 0x11-byte record (msg id = record byte 0).
Fun_Runtime::RetVal* cNetEquipment_SendOwnerRecord_82474640(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm, char* pArg)
{
    unsigned char* pRec = *(unsigned char**)(pArg + 0x14);
    char* pObj = *(char**)(pThis + 0x40);
    cNetProp_BuildOwnerRecord_82478998(pThis, pRec);
    *(int*)(pRec + 0xD) = *(int*)(pObj + 0x4B0);
    Fun_Runtime::RetVal r = pComm->SendMessageTo((unsigned char)*(unsigned int*)(pArg + 8), pRec[0], pRec, 0x11);
    *(int*)(pThis + 4) += 0x11;
    *pOut = r;
    return pOut;
}

// 824746C0 - PROVISIONAL name: applies a received 0x2F record: advances the read cursor, latches the record's +0x25 value into +0x169/+0x16C when non-zero, then runs the base fixup unless the global result code equals g_nSessionFailed (returns 2 then).
unsigned int* cNetEquipment_ApplyStateRecord_824746C0(unsigned int* pOut, char* pThis, char* pData)
{
    *(int*)(pThis + 0x10) += 0x2F;
    if (*(unsigned int*)(pData + 0x25) != 0) {
        pThis[0x169] = 1;
        *(unsigned int*)(pThis + 0x16C) = *(unsigned int*)(pData + 0x25);
    }
    if (g_Ret8306A0F4.m_nCode == g_nSessionFailed_82C62588) {
        *pOut = 2;
    } else {
        sub_82463AE8(pThis);
        *pOut = 1;
    }
    return pOut;
}

// 82474750 - PROVISIONAL name: applies a received 0x11 owner record: advances the read cursor and, when the record has an owner id (+5), looks the object up and makes it the owner of the attached object.
unsigned int* cNetEquipment_ApplyOwnerRecord_82474750(unsigned int* pOut, char* pThis, char* pData)
{
    char* pObj = *(char**)(pThis + 0x40);
    *(int*)(pThis + 0x10) += 0x11;
    if (pObj != 0 && *(int*)(pData + 5) != 0)
        sub_82399B58(pObj, sub_82391680(*(int*)(pData + 5), &g_u_82C3E470));
    *pOut = 1;
    return pOut;
}

// 824747C8 - PROVISIONAL name: applies a received 0x3E record: advances the read cursor and, when the owner is in state 1 (+0x4B0), hands the record to 82478C48 (which fills the result); otherwise returns 1.
unsigned int* cNetEquipment_ApplyMotionRecord_824747C8(unsigned int* pOut, char* pThis, char* pData)
{
    char* pObj = *(char**)(pThis + 0x40);
    *(int*)(pThis + 0x10) += 0x3E;
    if (pObj != 0 && *(int*)(pObj + 0x4B0) == 1)
        cNetProp_ApplyMotionRecord_82478C48(pOut, pThis, pData);
    else
        *pOut = 1;
    return pOut;
}

// 82474828 - PROVISIONAL name: sets the equipment's flag byte at +0x170.
void cNetEquipment_SetFlag_82474828(char* pThis)
{
    *(char*)(pThis + 0x170) = 1;
}

// 82474838 - PROVISIONAL name: when the owner's type (+0x44) is 1 or 2, clears the flag byte at +0x170; returns the session-ok value.
void cNetEquipment_ClearFlag_82474838(int* pRet, char* pThis)
{
    int nType = *(int*)(pThis + 0x44);
    if (nType == 1 || nType == 2)
        *(char*)(pThis + 0x170) = 0;
    *pRet = g_nSessionOk_8309153C;
}
