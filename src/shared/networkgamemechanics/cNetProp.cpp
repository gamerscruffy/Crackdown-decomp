// cNetProp.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetProp.cpp
// PROVISIONAL name: builds the net-prop create record from a source prop (module known by string).

#include "networkcore/cNetComm.h"

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // retail 82381650, declared only
extern void* sub_82391680(int nUniqueID, const char* pClass); // retail 82391680 (GOM::FindObjectByUniqueID), declared only
extern void sub_82399B58(void* pObj);                         // retail 82399B58 (cNonGameBase::SetOwner), declared only
extern void sub_824637D8(void* pRetOut, void* pThis);          // retail 824637D8, declared only
extern const char g_sNetPropClass_82C3E470[];                 // retail 82C3E470
extern char* g_pNetPropSettings_82DE2674;                     // DAT_82DE2674
extern unsigned int g_NetPropDefault_82BA9090;  // DAT_82BA9090
extern unsigned int g_NetPropOutValue_8309153C; // DAT_8309153C

static const char s_cNetProp_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetProp.cpp";

// 82477ED0
void cNetProp_BuildCreateRecord_82477ED0(unsigned int* pOutValue, char* pSrc, unsigned char* pOutType, char* pRec)
{
    *(unsigned int*)(pRec + 8) = *(unsigned int*)(pSrc + 0x60);
    *(unsigned int*)(pRec + 4) = *(unsigned int*)(pSrc + 0x58);
    *(unsigned short*)(pRec + 0xC) = *(unsigned short*)(pSrc + 0x5C);
    pRec[0] = pSrc[0x64];
    unsigned char b = (unsigned char)pSrc[0x65];
    *(unsigned int*)(pRec + 0x10) = 0;
    pRec[3] = 1;
    pRec[1] = b;
    *(void**)(pRec + 0x14) = sub_82381650(0x3E, 0, s_cNetProp_File, 0x71);
    *(unsigned int*)(pRec + 0x20) = *(unsigned int*)(pSrc + 0x70);
    *(unsigned int*)(pRec + 0x1C) = *(unsigned int*)(pSrc + 0x68);
    unsigned short w = *(unsigned short*)(pSrc + 0x6C);
    *(float*)(pRec + 0x28) = 0.0f;
    pRec[0x1B] = 1;
    *(unsigned short*)(pRec + 0x24) = w;
    char* p = (char*)sub_82381650(0xD, 0, s_cNetProp_File, 0x7A);
    unsigned int v = g_NetPropDefault_82BA9090;
    *(char**)(pRec + 0x2C) = p;
    *(unsigned int*)(p + 9) = v;
    *pOutType = 2;
    *pOutValue = g_NetPropOutValue_8309153C;
}

// 824781C8 - PROVISIONAL name: fills a 0x7E net-prop state record from the prop's owner object.
typedef void (*NetPropVfn_t)(void* pThis, void* pOut);
typedef unsigned int (*NetPropVfnU_t)(void* pThis);

void cNetProp_BuildStateRecord_824781C8(char* pThis, unsigned char* pRec)
{
    char* pObj = *(char**)(pThis + 0x40);
    pRec[0] = 0x7E;
    pRec[0x29] = 0;
    pRec[0x2A] = 0;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    char* pSub = *(char**)(pObj + 0xA0);
    if (pSub != 0) {
        void* pSubIface = pSub + 0x18;
        *(unsigned int*)(pRec + 0x25) = (*(NetPropVfnU_t*)(*(char**)pSubIface + 4))(pSubIface);
    } else {
        *(unsigned int*)(pRec + 0x25) = 0;
    }
    float vPos[4];
    vPos[0] = vPos[1] = vPos[2] = 0.0f;
    (*(NetPropVfn_t*)(*(char**)pObj + 0xB4))(pObj, vPos);
    *(float*)(pRec + 9) = vPos[0];
    *(float*)(pRec + 0xD) = vPos[1];
    *(float*)(pRec + 0x11) = vPos[2];
    float vRot[4];
    (*(NetPropVfn_t*)(*(char**)pObj + 0x284))(pObj, vRot);
    *(float*)(pRec + 0x15) = vRot[0];
    *(float*)(pRec + 0x19) = vRot[1];
    *(float*)(pRec + 0x1D) = vRot[2];
    *(float*)(pRec + 0x21) = vRot[3];
}

// 82478360 - PROVISIONAL name: sends via vslot 0x60 (type 0) or 0x68 (type 1); other types do nothing.
typedef void (*NetPropSendVfn_t)(int* pRetOut, void* pThis, void* pArg);

unsigned int* cNetProp_SendByType_82478360(unsigned int* pOut, char* pThis, unsigned char nType, int nUnused, void* pArg)
{
    *pOut = g_NetPropOutValue_8309153C;
    int tmp;
    switch (nType) {
    case 0:
        (*(NetPropSendVfn_t*)(*(char**)pThis + 0x60))(&tmp, pThis, pArg);
        break;
    case 1:
        (*(NetPropSendVfn_t*)(*(char**)pThis + 0x68))(&tmp, pThis, pArg);
        break;
    }
    return pOut;
}

// 824783D8 - PROVISIONAL name: decides whether the prop's motion state changed (pos / quat vs. record) and updates the send-state entry (+8 flag, +0xC interval 200 or 1000).
extern char* sub_82396CF0(char* pObj);                 // cGameBase::RetCharacterOwner (retail 82396CF0), declared only
extern unsigned char sub_8247B3A0(float* pA, float* pB); // retail 8247B3A0 (quaternion compare), declared only
extern char* g_pSessionComm_82DE3EA0;                  // DAT_82DE3EA0
extern const float g_f820722DC;                        // 0.0f
typedef unsigned char (*NetPropVfnB2_t)(void* pThis);
typedef void (*NetPropVfnV_t)(void* pThis, void* pV);

unsigned int cNetProp_UpdateSendState_824783D8(char* pThis, char* pState, char* pArg)
{
    char* pObj = *(char**)(pThis + 0x40);
    if (pObj == 0)
        return 0;
    char* pRec = *(char**)(pState + 0x14);
    if ((*(NetPropVfnB2_t*)(*(char**)pArg + 0x10))(pArg)) {
        int nMode = *(int*)(g_pSessionComm_82DE3EA0 + 0x14);
        bool bNet = (nMode == 2 || nMode == 3);
        if (bNet && *(unsigned char*)pState != 0) {
            char* pLocal = *(char**)(g_pSessionComm_82DE3EA0 + 0x328);
            if (!(pLocal != 0 && (unsigned char)pLocal[0x50] == (unsigned char)pThis[0x23]))
                return 0;
        } else {
            if ((unsigned char)pThis[0x23] == (unsigned char)pArg[0x50])
                return 0;
        }
    } else {
        if (*(unsigned char*)(pState + 1) != 0)
            return 0;
    }
    char* pChar = sub_82396CF0(pObj);
    if (pChar != 0 && (pChar[0x1551] & 0x20) != 0 && *(char**)(pChar + 0x15D4) != 0) {
        char* pHeld = ((pChar[0x1551] & 0x20) != 0) ? *(char**)(pChar + 0x15D4) : 0;
        if (pHeld == pObj)
            return 0;
    }
    __declspec(align(16)) float vCur[4];
    __declspec(align(16)) float vQuat[4];
    __declspec(align(16)) float vRecQ[4];
    vCur[0] = vCur[1] = vCur[2] = g_f820722DC;
    float fx = *(float*)(pRec + 9), fy = *(float*)(pRec + 0xD), fz = *(float*)(pRec + 0x11);
    vRecQ[0] = *(float*)(pRec + 0x15); vRecQ[1] = *(float*)(pRec + 0x19);
    vRecQ[2] = *(float*)(pRec + 0x1D); vRecQ[3] = *(float*)(pRec + 0x21);
    (*(NetPropVfnV_t*)(*(char**)pObj + 0x284))(pObj, vQuat);
    (*(NetPropVfnV_t*)(*(char**)pObj + 0xB4))(pObj, vCur);
    unsigned char bChanged = 0;
    if (!(vCur[0] == fx && vCur[1] == fy && vCur[2] == fz)) {
        bChanged = 1;
    } else {
        vCur[0] = vRecQ[0]; vCur[1] = vRecQ[1]; vCur[2] = vRecQ[2]; vCur[3] = vRecQ[3];
        if (!sub_8247B3A0(vQuat, vCur))
            bChanged = 1;
    }
    unsigned int nState;
    if (bChanged) {
        *(unsigned short*)(pState + 0xC) = 200;
        nState = 0;
    } else {
        if (*(unsigned short*)(pState + 0xC) == 1000)
            return 0;
        *(unsigned short*)(pState + 0xC) = 1000;
        nState = 1;
    }
    *(unsigned int*)(pState + 8) = nState;
    return 1;
}

// 82478720 - PROVISIONAL name: fills a 0x7F net-prop motion record (pos, rot, two vectors, flag byte).
void cNetProp_BuildMotionRecord_82478720(char* pThis, unsigned char* pRec)
{
    char* pObj = *(char**)(pThis + 0x40);
    pRec[0] = 0x7F;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    float vPos[4];
    vPos[0] = vPos[1] = vPos[2] = 0.0f;
    (*(NetPropVfn_t*)(*(char**)pObj + 0xB4))(pObj, vPos);
    *(float*)(pRec + 9) = vPos[0];
    *(float*)(pRec + 0xD) = vPos[1];
    *(float*)(pRec + 0x11) = vPos[2];
    float vRot[4];
    (*(NetPropVfn_t*)(*(char**)pObj + 0x284))(pObj, vRot);
    *(float*)(pRec + 0x15) = vRot[0];
    *(float*)(pRec + 0x19) = vRot[1];
    *(float*)(pRec + 0x1D) = vRot[2];
    *(float*)(pRec + 0x21) = vRot[3];
    float vLin[4];
    vLin[0] = vLin[1] = vLin[2] = 0.0f;
    (*(NetPropVfn_t*)(*(char**)pObj + 0x178))(pObj, vLin);
    *(float*)(pRec + 0x25) = vLin[0];
    *(float*)(pRec + 0x29) = vLin[1];
    *(float*)(pRec + 0x2D) = vLin[2];
    float vAng[4];
    vAng[0] = vAng[1] = vAng[2] = 0.0f;
    (*(NetPropVfn_t*)(*(char**)pObj + 0x180))(pObj, vAng);
    *(float*)(pRec + 0x31) = vAng[0];
    *(float*)(pRec + 0x35) = vAng[1];
    *(float*)(pRec + 0x39) = vAng[2];
    pRec[0x3D] = (unsigned char)(*(NetPropVfnU_t*)(*(char**)pObj + 0x254))(pObj);
}

// 82478998 - PROVISIONAL name: fills a 0x80 net-prop owner record.
void cNetProp_BuildOwnerRecord_82478998(char* pThis, unsigned char* pRec)
{
    char* pObj = *(char**)(pThis + 0x40);
    pRec[0] = 0x80;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    *(unsigned int*)(pRec + 9) = *(unsigned int*)(pObj + 0x190);
    char* pSub = *(char**)(pObj + 0xA0);
    if (pSub == 0) {
        *(unsigned int*)(pRec + 5) = 0;
        return;
    }
    void* pSubIface = pSub + 0x18;
    *(unsigned int*)(pRec + 5) = (*(NetPropVfnU_t*)(*(char**)pSubIface + 4))(pSubIface);
}

// 82478130 - PROVISIONAL name: true when the owner record (+0x14 of arg) differs from the prop object's current value (+0x190) or sub-object id.
typedef unsigned int (*NetPropVfnId_t)(void* pThis);
unsigned char cNetProp_IsOwnerRecordDirty_82478130(char* pThis, int nUnused, char* pArg)
{
    char* pObj = *(char**)(pThis + 0x40);
    if (pObj == 0)
        return 0;
    char* pSub = *(char**)(pObj + 0xA0);
    unsigned int nId = 0;
    char* pRec = *(char**)(pArg + 0x14);
    if (pSub != 0) {
        void* pIface = pSub + 0x18;
        nId = (*(NetPropVfnId_t*)(*(char**)pIface + 4))(pIface);
    }
    if (*(float*)(pRec + 9) == *(float*)(pObj + 0x190)) {
        if (*(unsigned int*)(pRec + 5) == nId)
            return 0;
    }
    return 1;
}

// 82478300 - PROVISIONAL name: sends the 0x7E state record to a comm and advances the sent-byte counter.
Fun_Runtime::RetVal* cNetProp_SendStateRecord_82478300(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x2B];
    cNetProp_BuildStateRecord_824781C8(pThis, rec);
    *pOut = pComm->SendMessageTo(1, 0x7E, rec, 0x2B);
    *(int*)(pThis + 4) += 0x2B;
    return pOut;
}

// 824788E8 - PROVISIONAL name: if the prop's vslot 0x64 check passes, sends its 0x7F motion record (0x3E bytes).
typedef unsigned char (*NetPropVfnB_t)(void* pThis, void* pArg);

Fun_Runtime::RetVal* cNetProp_SendMotionRecord_824788E8(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm, char* pArg)
{
    if ((*(NetPropVfnB_t*)(*(char**)pThis + 0x64))(pThis, pArg) == 0) {
        *pOut = *(Fun_Runtime::RetVal*)&g_NetPropOutValue_8309153C;
        return pOut;
    }
    unsigned char* pRec = *(unsigned char**)(pArg + 0x14);
    cNetProp_BuildMotionRecord_82478720(pThis, pRec);
    Fun_Runtime::RetVal r = pComm->SendMessageTo((unsigned char)*(unsigned int*)(pArg + 8), 0x7F, pRec, 0x3E);
    *(int*)(pThis + 4) += 0x3E;
    *pOut = r;
    return pOut;
}

// 82478A28 - PROVISIONAL name: sends the 0x80 owner record (0xD bytes).
Fun_Runtime::RetVal* cNetProp_SendOwnerRecord_82478A28(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm, char* pArg)
{
    unsigned char* pRec = *(unsigned char**)(pArg + 0x14);
    *pOut = *(Fun_Runtime::RetVal*)&g_NetPropOutValue_8309153C;
    cNetProp_BuildOwnerRecord_82478998(pThis, pRec);
    Fun_Runtime::RetVal r = pComm->SendMessageTo((unsigned char)*(unsigned int*)(pArg + 8), 0x80, pRec, 0xD);
    *(int*)(pThis + 4) += 0xD;
    *pOut = r;
    return pOut;
}

// 82478AA8 - PROVISIONAL name: dispatches a received prop message id (0x7E/0x7F/0x80) to the matching vslot.
typedef void (*NetPropRecvVfn_t)(unsigned int* pOut, void* pThis, void* pData);

unsigned int* cNetProp_DispatchRecv_82478AA8(unsigned int* pOut, char* pThis, unsigned int nMsgId, int nUnused, void* pData)
{
    int nSlot;
    if (nMsgId == 0x7E) {
        nSlot = 0x6C;
    } else if (nMsgId == 0x7F) {
        nSlot = 0x74;
    } else if (nMsgId == 0x80) {
        nSlot = 0x70;
    } else {
        *pOut = 1;
        return pOut;
    }
    (*(NetPropRecvVfn_t*)(*(char**)pThis + nSlot))(pOut, pThis, pData);
    return pOut;
}

// 82478B40 - PROVISIONAL name: applies a received 0x7E state record (0x2B bytes: position, rotation, optional id).
extern void sub_82463AE8(char* pThis); // retail 82463AE8 (cNetBase.cpp), declared only

unsigned int* cNetProp_ApplyStateRecord_82478B40(unsigned int* pOut, char* pThis, char* pRec)
{
    char* pObj = *(char**)(pThis + 0x40);
    *(int*)(pThis + 0x10) += 0x2B;
    if (pObj != 0) {
        if (*(int*)(pRec + 0x25) != 0) {
            pThis[0x169] = 1;
            *(int*)(pThis + 0x16C) = *(int*)(pRec + 0x25);
        }
        float vPos[4];
        vPos[0] = *(float*)(pRec + 9);
        vPos[1] = *(float*)(pRec + 0xD);
        vPos[2] = *(float*)(pRec + 0x11);
        (*(NetPropVfn_t*)(*(char**)pObj + 0xA4))(pObj, vPos);
        float vRot[4];
        vRot[0] = *(float*)(pRec + 0x15);
        vRot[1] = *(float*)(pRec + 0x19);
        vRot[2] = *(float*)(pRec + 0x1D);
        vRot[3] = *(float*)(pRec + 0x21);
        (*(NetPropVfn_t*)(*(char**)pObj + 0x280))(pObj, vRot);
    }
    sub_82463AE8(pThis);
    *pOut = 1;
    return pOut;
}

extern char* g_pSessionComm_82DE3EA0;
extern const float g_f820722DC;  // retail 820722DC (0.0f)
extern const float g_f820709BC;  // retail 820709BC (blend weight)
extern const float g_f82072008;  // retail 82072008 (blend weight for current position)
extern const float g_f820709A8;  // retail 820709A8 (velocity-length^2 threshold)
extern const float g_f820EDBF0;  // retail 820EDBF0 (snap distance^2 threshold)

// 82478C48 - PROVISIONAL name: applies a received 0x3E motion record to the local object (called from cNetEquipment_ApplyMotionRecord_824747C8): ignored when the sender is the local player; sets position (vtable +0xA4), orientation (+0x280), two velocity vectors (+0x174, +0x17C) and, when the object ends up close to the payload position, blends position and adds a position-error correction to the velocity.
unsigned int* cNetProp_ApplyMotionRecord_82478C48(unsigned int* pOut, char* pThis, char* pRec)
{
    typedef unsigned char (*VfnB_t)(void* pObj);
    typedef void (*VfnP_t)(void* pObj, float* pValue);
    __declspec(align(16)) float vNew[4];
    __declspec(align(16)) float vCur[4];
    __declspec(align(16)) float vBlend[4];
    __declspec(align(16)) float vVel[4];
    __declspec(align(16)) float vAng[4];
    __declspec(align(16)) float vQuat[4];
    __declspec(align(16)) float vTmp[4];
    __declspec(align(16)) float vDiff[4];
    __declspec(align(16)) float vNewVel[4];
    char* pComm = *(char**)&g_pSessionComm_82DE3EA0;
    char* pObj;
    if (pComm != 0) {
        char* pLocal = *(char**)(pComm + 0x328);
        if (pLocal != 0 && (unsigned char)pLocal[0x50] == (unsigned char)pThis[0x23]) {
            *pOut = 0;
            return pOut;
        }
    }
    pObj = *(char**)(pThis + 0x40);
    *(int*)(pThis + 0x10) += 0x3E;
    if (pObj != 0 && ((VfnB_t)(*(void***)pObj)[0xF0 / 4])(pObj) == 0) {
        float fZero = g_f820722DC;
        vVel[0] = vVel[1] = vVel[2] = fZero;
        vAng[0] = vAng[1] = vAng[2] = fZero;
        vCur[0] = vCur[1] = vCur[2] = fZero;
        vBlend[0] = vBlend[1] = vBlend[2] = fZero;
        vNewVel[0] = vNewVel[1] = vNewVel[2] = fZero;
        vNew[0] = *(float*)(pRec + 9);
        vNew[1] = *(float*)(pRec + 0xD);
        vNew[2] = *(float*)(pRec + 0x11);
        ((VfnP_t)(*(void***)pObj)[0xA4 / 4])(pObj, vNew);
        vQuat[0] = *(float*)(pRec + 0x15);
        vQuat[1] = *(float*)(pRec + 0x19);
        vQuat[2] = *(float*)(pRec + 0x1D);
        vQuat[3] = *(float*)(pRec + 0x21);
        ((VfnP_t)(*(void***)pObj)[0x280 / 4])(pObj, vQuat);
        vVel[0] = *(float*)(pRec + 0x25);
        vVel[1] = *(float*)(pRec + 0x29);
        vVel[2] = *(float*)(pRec + 0x2D);
        ((VfnP_t)(*(void***)pObj)[0x174 / 4])(pObj, vVel);
        vAng[0] = *(float*)(pRec + 0x31);
        vAng[1] = *(float*)(pRec + 0x35);
        vAng[2] = *(float*)(pRec + 0x39);
        ((VfnP_t)(*(void***)pObj)[0x174 / 4])(pObj, vAng);
        ((VfnP_t)(*(void***)pObj)[0xB4 / 4])(pObj, vCur);
        {
            float dx = vCur[0] - vNew[0];
            float dy = vCur[1] - vNew[1];
            float dz = vCur[2] - vNew[2];
            if (dx * dx + dy * dy + dz * dz < g_f820EDBF0) {
                vTmp[0] = vTmp[1] = vTmp[2] = fZero;
                ((VfnP_t)(*(void***)pObj)[0x178 / 4])(pObj, vTmp);
                if (vTmp[0] * vTmp[0] + vTmp[1] * vTmp[1] + vTmp[2] * vTmp[2] > g_f820709A8) {
                    vBlend[0] = vCur[0] * g_f82072008 + vNew[0] * g_f820709BC;
                    vBlend[1] = vCur[1] * g_f82072008 + vNew[1] * g_f820709BC;
                    vBlend[2] = vCur[2] * g_f82072008 + vNew[2] * g_f820709BC;
                } else {
                    vBlend[0] = vCur[0];
                    vBlend[1] = vCur[1];
                    vBlend[2] = vCur[2];
                }
                vDiff[0] = vNew[0] - vBlend[0];
                vDiff[1] = vNew[1] - vBlend[1];
                vDiff[2] = vNew[2] - vBlend[2];
                vNewVel[0] = vVel[0] + vDiff[0];
                vNewVel[1] = vVel[1] + vDiff[1];
                vNewVel[2] = vVel[2] + vDiff[2];
                ((VfnP_t)(*(void***)pObj)[0xA4 / 4])(pObj, vBlend);
                ((VfnP_t)(*(void***)pObj)[0x174 / 4])(pObj, vNewVel);
            } else {
                ((VfnP_t)(*(void***)pObj)[0xA4 / 4])(pObj, vNew);
                ((VfnP_t)(*(void***)pObj)[0x174 / 4])(pObj, vVel);
            }
        }
        ((VfnP_t)(*(void***)pObj)[0x280 / 4])(pObj, vQuat);
        ((VfnP_t)(*(void***)pObj)[0x17C / 4])(pObj, vAng);
    }
    *pOut = 1;
    return pOut;
}

// 82479078 - PROVISIONAL name: receive handler that only reports success.
void cNetProp_ApplyRecord_82479078(int* pRet)
{
    *pRet = 1;
}

// 82479088 - PROVISIONAL name: per-tick prop update; applies a pending owner id, then arms the +0x48 flag once the prop is moving.
typedef float (*NetPropVfnF_t)(void* pThis);

unsigned int* cNetProp_Update_82479088(unsigned int* pOut, char* pThis)
{
    char* pObj = *(char**)(pThis + 0x40);
    if (pThis[0x169] != 0 && sub_82391680(*(int*)(pThis + 0x16C), g_sNetPropClass_82C3E470) != 0) {
        sub_82399B58(pObj);
        pThis[0x169] = 0;
    }
    if (*(int*)(pThis + 0x160) + 2000 < *(int*)(*(char**)(g_pNetPropSettings_82DE2674 + 0x274) + 0x20)
        && (*(NetPropVfnF_t*)(*(char**)pObj + 0x2A4))(pObj) != 0.0f
        && *(int*)(pThis + 0x48) == 0) {
        *(int*)(pThis + 0x48) = 1;
    }
    unsigned char tmp[16];
    sub_824637D8(tmp, pThis);
    *pOut = g_NetPropOutValue_8309153C;
    return pOut;
}

#include <xtl.h>
extern void cNetComm_SendToAll_824681E0(void* pRetOut, void* pComm, int nType, int nNetID, void* pMessage, int nSize);
extern char* g_pSessionComm_82DE3EA0;
extern unsigned int g_n8308DEBC;

// retail 824637D8 - PROVISIONAL name: per-second statistics roll over, then report or resolve a pending owner change.
void sub_824637D8(void* pRetOut, void* pThis)
{
    char* p = (char*)pThis;
    ++*(int*)(p + 0x34);
    if (GetTickCount() > *(unsigned int*)(p + 0xC) + 1000)
    {
        int n = *(int*)(p + 4);
        *(int*)(p + 4) = 0;
        *(int*)(p + 8) = n;
        DWORD nNow = GetTickCount();
        n = *(int*)(p + 0x10);
        *(DWORD*)(p + 0xC) = nNow;
        *(int*)(p + 0x10) = 0;
        *(int*)(p + 0x14) = n;
        *(DWORD*)(p + 0x18) = GetTickCount();
    }
    if (p[0x1D] != 0)
    {
        int nState = *(int*)(p + 0x44);
        if (nState == 1 || nState == 2)
        {
#pragma pack(push, 1)
            struct
            {
                unsigned char nType;
                unsigned int nSeq;
                unsigned char nOwner;
            } msg;
#pragma pack(pop)
            unsigned int nSeq = *(unsigned int*)(p + 0x30) & 0xFFFF;
            msg.nType = 0x22;
            msg.nSeq = nSeq;
            msg.nOwner = p[0x23];
            char aResult[4];
            cNetComm_SendToAll_824681E0(aResult, g_pSessionComm_82DE3EA0, 2, nSeq, &msg, 6);
        }
        else
            *(int*)(p + 0x44) = ((unsigned char)p[0x23] == *(unsigned char*)(*(char**)(g_pSessionComm_82DE3EA0 + 0x328) + 0x50)) + 3;
        p[0x1D] = 0;
    }
    *(unsigned int*)pRetOut = g_n8308DEBC;
}

// 8247B2C0: update the prop unless it is in state 1/2 or flagged; otherwise ask the owner vtable slot 0x4CC (PROVISIONAL name)
extern int g_nNotifyArg_8306BC3C;
unsigned int* sub_8247B2C0(unsigned int* pOut, char* pThis)
{
    int* pObj;
    if (*(int*)(pThis + 0x40) == 0 ||
        (pObj = (int*)(*(char**)(pThis + 0x40) + 0x34),
         ((char(*)(int*, int))((int*)*pObj)[1])(pObj, g_nNotifyArg_8306BC3C) == '\0'))
        pObj = 0;
    else
        pObj = *(int**)(pThis + 0x40);
    bool bState = false;
    if (*(int*)(pThis + 0x44) == 1 || *(int*)(pThis + 0x44) == 2)
        bState = true;
    unsigned int nRet;
    if (bState || *(char*)(pThis + 0x170) == '\0')
    {
        unsigned int tmp[4];
        cNetProp_Update_82479088(tmp, pThis);
        nRet = g_NetPropOutValue_8309153C;
    }
    else
    {
        nRet = ((unsigned int(*)(int*))((int*)*pObj)[0x4CC / 4])(pObj);
        nRet = nRet & 0xFF;
    }
    *pOut = nRet;
    return pOut;
}

// 8247B120: add 0xB to the counter, clear the +0x170 flag and call owner vtable slot 0x524 (PROVISIONAL name)
int* sub_8247B120(int* pResult, char* pThis)
{
    int* pObj;
    *(int*)(pThis + 0x10) = *(int*)(pThis + 0x10) + 0xB;
    if (*(int*)(pThis + 0x40) == 0 ||
        (pObj = (int*)(*(char**)(pThis + 0x40) + 0x34),
         ((char(*)(int*, int))((int*)*pObj)[1])(pObj, g_nNotifyArg_8306BC3C) == '\0'))
        pObj = 0;
    else
        pObj = *(int**)(pThis + 0x40);
    *(char*)(pThis + 0x170) = 0;
    // ORIGINAL BUG: pObj may be null here and is dereferenced unchecked
    ((void(*)(int*))((int*)*pObj)[0x524 / 4])(pObj);
    *pResult = 1;
    return pResult;
}

// 8247B000: copy an object state block from the message, resolve the target object by unique ID and update its flag (PROVISIONAL name)
extern void sub_82462E60(void* pDst, void* pSrc);                    // retail 82462E60, declared only
extern char* sub_82391680(int nUniqueID, const void* pClass);        // GOM::FindObjectByUniqueID, retail 82391680
extern char* sub_82576040(void* pDst, void* pSrc);                   // retail 82576040, declared only
extern int g_nClass_82C3E470;
extern int g_nTypeArg_830747B4;
extern int g_nTypeArg_82E523F0;
int* sub_8247B000(int* pResult, char* pThis, char* pMsg)
{
    char* pOwner;
    *(int*)(pThis + 0x10) = *(int*)(pThis + 0x10) + 0x3A;
    int* pObj;
    if (*(int*)(pThis + 0x40) == 0 ||
        (pObj = (int*)(*(char**)(pThis + 0x40) + 0x34),
         ((unsigned char(*)(int*, int))((int*)*pObj)[1])(pObj, g_nNotifyArg_8306BC3C) == '\0'))
        pOwner = 0;
    else
        pOwner = *(char**)(pThis + 0x40);
    sub_82462E60(pMsg + 5, pOwner + 0x4E0);
    char* pTarget = sub_82391680(*(int*)(pMsg + 0x35), &g_nClass_82C3E470);
    if (pTarget != 0 &&
        ((unsigned char(*)(int*, int))(*(int**)(pTarget + 0x34))[1])((int*)(pTarget + 0x34), g_nTypeArg_830747B4) != '\0')
    {
        int* pSub;
        if (*(int*)(pOwner + 0xA0) == 0 ||
            (pSub = (int*)(*(char**)(pOwner + 0xA0) + 0x34),
             ((unsigned char(*)(int*, int))((int*)*pSub)[1])(pSub, g_nTypeArg_82E523F0) == '\0'))
            pOwner = 0;
        else
            pOwner = *(char**)(pOwner + 0xA0);
        char* pRec = sub_82576040(*(void**)(pOwner + 0x1420), pTarget);
        *(char*)(pRec + 0x7BD) = *(char*)(pMsg + 0x39);
        *(char*)(pThis + 0x170) = 1;
    }
    *pResult = 1;
    return pResult;
}

// 8247AE28: send a type-0x8E message (0xB bytes) when the owner's +0x520 value differs from the buffered one (PROVISIONAL name)
extern int* sub_82465478(int* pRetOut, void* pComm, int nType, int nMsgId, void* pMessage, int nSize);
int* sub_8247AE28(int* pResult, char* pThis, void* pComm, char* pArgs)
{
    if (*(char*)(pThis + 0x170) != '\0')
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
        if ((unsigned)*(unsigned short*)(pMsg + 5) != *(unsigned*)(pOwner + 0x520))
        {
            *pMsg = (char)0x8E;
            *(unsigned*)(pMsg + 1) = *(unsigned*)(pThis + 0x30) & 0xFFFF;
            int nVal = *(int*)(pOwner + 0x520);
            *(int*)(pMsg + 7) = 0;
            *(short*)(pMsg + 5) = (short)nVal;
            int tmp[4];
            int* pRet = sub_82465478(tmp, pComm, 1, 0x8E, pMsg, 0xB);
            int nRes = *pRet;
            *(int*)(pThis + 4) = *(int*)(pThis + 4) + 0xB;
            *pResult = nRes;
            return pResult;
        }
    }
    *pResult = g_NetPropOutValue_8309153C;
    return pResult;
}

// 8247ABA0: if no sync manager exists, send a type-0x8A message (0xB bytes) carrying the owner's +0x520 value (PROVISIONAL name)
extern int* g_pSyncManager_82DE3EA8;
int* sub_8247ABA0(int* pResult, char* pThis, void* pComm)
{
    *pResult = g_NetPropOutValue_8309153C;
    if (g_pSyncManager_82DE3EA8 == 0)
    {
        unsigned char msg[0xB];
        char* pOwner;
        int* pObj;
        if (*(int*)(pThis + 0x40) == 0 ||
            (pObj = (int*)(*(char**)(pThis + 0x40) + 0x34),
             ((char(*)(int*, int))((int*)*pObj)[1])(pObj, g_nNotifyArg_8306BC3C) == '\0'))
            pOwner = 0;
        else
            pOwner = *(char**)(pThis + 0x40);
        unsigned nId = *(unsigned*)(pThis + 0x30) & 0xFFFF;
        msg[0] = 0x8A;
        msg[1] = (unsigned char)(nId >> 24);
        *(short*)(msg + 2) = (short)(nId >> 8);
        msg[4] = (unsigned char)nId;
        unsigned nVal = *(unsigned*)(pOwner + 0x520) & 0xFFFF;
        msg[5] = (unsigned char)(nVal >> 8);
        msg[6] = (unsigned char)nVal;
        msg[7] = 0;
        *(short*)(msg + 8) = 0;
        msg[0xA] = 0;
        int tmp[4];
        int* pRet = sub_82465478(tmp, pComm, 2, 0x8A, msg, 0xB);
        int nRes = *pRet;
        *(int*)(pThis + 4) = *(int*)(pThis + 4) + 0xB;
        *pResult = nRes;
    }
    return pResult;
}
