// cNetVehicle.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetVehicle.cpp
// Raw-offset pass; names are PROVISIONAL.
#include "fundamental/Memory.h"
#include "networkcore/cNetComm.h"
#include <xtl.h>
#include <xboxmath.h>

extern unsigned int g_NetVehicleOk_8309153C; // DAT_8309153C

extern void sub_8213C980(void* pTmp, void* pArg);              // retail 8213C980, declared only
extern void sub_82462D98(void* pTmp, char* pOut);               // retail 82462D98, declared only
extern void sub_82AB6918(char* pDst, char* pSrc, int nLen);     // retail 82AB6918 (bounded string copy), declared only
extern unsigned int g_u_82C3E470;                               // default id used when the vehicle has no +0xBC entry
extern unsigned int sub_824671A0(char* pComm);                  // retail 824671A0, declared only
extern char* g_pSessionComm_82DE3EA0;                           // DAT_82DE3EA0
unsigned char cNetVehicle_ShouldSendState_824799E0(char* pThis, char* pArg, cNetComm* pComm);
extern unsigned char sub_8247B3A0(float* pA, float* pB);        // retail 8247B3A0 (quaternion compare), declared only
typedef unsigned char (*NetVehVfnB_t)(void* pThis);
typedef void* (*NetVehVfn_t)(void* pThis);
typedef void (*NetVehVfnOut_t)(void* pThis, void* pOut);

static const char s_cNetVehicle_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetVehicle.cpp";

// 824796A8 - PROVISIONAL name: builds the net-vehicle create record from the source vehicle.
unsigned int* cNetVehicle_BuildCreateRecord_824796A8(unsigned int* pOut, char* pSrc, unsigned char* pOutType, char* pRec)
{
    *pOutType = 1;
    *(unsigned int*)(pRec + 8) = *(unsigned int*)(pSrc + 0x60);
    *(unsigned int*)(pRec + 4) = *(unsigned int*)(pSrc + 0x58);
    *(unsigned short*)(pRec + 0xC) = *(unsigned short*)(pSrc + 0x5C);
    pRec[0] = pSrc[0x64];
    unsigned char b = (unsigned char)pSrc[0x65];
    *(unsigned int*)(pRec + 0x10) = 0;
    pRec[3] = 1;
    pRec[1] = b;
    *(void**)(pRec + 0x14) = operator new(0x49, eMem_Default, s_cNetVehicle_File, 0x5F);
    *pOut = g_NetVehicleOk_8309153C;
    return pOut;
}

// 82479758 - PROVISIONAL name: builds and sends the 0x69-byte vehicle info record (msg 0xB) and advances the sent-byte counter.
Fun_Runtime::RetVal* cNetVehicle_SendInfoRecord_82479758(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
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
    sub_8213C980(tmp, (*(NetVehVfn_t*)(*(char**)pObj + 0x150))(pObj));
    sub_82462D98(tmp, (char*)rec + 0x39);
    *(unsigned int*)(rec + 9) = (unsigned char)pThis[0x26];
    *(unsigned int*)(rec + 0xD) = (unsigned char)pThis[0x23];
    sub_82AB6918((char*)rec + 0x19, *(char**)(*(char**)(*(char**)(pThis + 0x40) + 0x98) + 0x34), 0x1F);
    rec[0x38] = 0;
    *(int*)(pThis + 4) += 0x69;
    *pOut = pComm->SendMessageTo(1, 0xB, rec, 0x69);
    return pOut;
}

// 82479870 - PROVISIONAL name: fills a 0x73 vehicle motion record (position, rotation).
void cNetVehicle_BuildMotionRecord_82479870(char* pThis, unsigned char* pRec)
{
    char* pObj = *(char**)(pThis + 0x40);
    float vPos[4];
    pRec[0] = 0x73;
    vPos[0] = vPos[1] = vPos[2] = 0.0f;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    (*(NetVehVfnOut_t*)(*(char**)pObj + 0xB4))(pObj, vPos);
    *(float*)(pRec + 9) = vPos[0];
    *(float*)(pRec + 0xD) = vPos[1];
    *(float*)(pRec + 0x11) = vPos[2];
    float vRot[4];
    (*(NetVehVfnOut_t*)(*(char**)pObj + 0x284))(pObj, vRot);
    *(float*)(pRec + 0x15) = vRot[0];
    *(float*)(pRec + 0x19) = vRot[1];
    *(float*)(pRec + 0x1D) = vRot[2];
    *(float*)(pRec + 0x21) = vRot[3];
}

// 82479970 - PROVISIONAL name: sends the 0x25-byte vehicle motion record (msg id = record byte 0) and advances the sent-byte counter.
Fun_Runtime::RetVal* cNetVehicle_SendMotionRecord_82479970(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm)
{
    unsigned char rec[0x25];
    *(unsigned int*)pOut = g_NetVehicleOk_8309153C;
    cNetVehicle_BuildMotionRecord_82479870(pThis, rec);
    *pOut = pComm->SendMessageTo(1, rec[0], rec, 0x25);
    *(int*)(pThis + 4) += 0x25;
    return pOut;
}

// 824799E0 - PROVISIONAL name: decides whether the vehicle state record needs sending; refreshes the arg's rate fields when it does.
unsigned char cNetVehicle_ShouldSendState_824799E0(char* pThis, char* pArg, cNetComm* pComm)
{
    char* pObj = *(char**)(pThis + 0x40);
    if ((*(NetVehVfnB_t*)(*(char**)pComm + 0x10))(pComm) != 0) {
        char* pSess = g_pSessionComm_82DE3EA0;
        int nMode = *(int*)(pSess + 0x14);
        if ((nMode == 2 || nMode == 3) && *(unsigned char*)pArg != 0) {
            char* pPlayer = *(char**)(pSess + 0x328);
            if (pPlayer == 0 || (unsigned char)pPlayer[0x50] != (unsigned char)pThis[0x23])
                return 0;
        } else if ((unsigned char)pThis[0x23] == (unsigned char)((char*)pComm)[0x50]) {
            return 0;
        }
    } else if (pArg[1] != 0) {
        return 0;
    }
    char* pRec = *(char**)(pArg + 0x14);
    float vPos[4];
    vPos[0] = vPos[1] = vPos[2] = 0.0f;
    float vRecPos[3];
    vRecPos[0] = *(float*)(pRec + 9);
    vRecPos[1] = *(float*)(pRec + 0xD);
    vRecPos[2] = *(float*)(pRec + 0x11);
    float vRecRot[4];
    vRecRot[0] = *(float*)(pRec + 0x15);
    vRecRot[1] = *(float*)(pRec + 0x19);
    vRecRot[2] = *(float*)(pRec + 0x1D);
    vRecRot[3] = *(float*)(pRec + 0x21);
    float vRot[4];
    (*(NetVehVfnOut_t*)(*(char**)pObj + 0x284))(pObj, vRot);
    (*(NetVehVfnOut_t*)(*(char**)pObj + 0xB4))(pObj, vPos);
    unsigned char bChanged = 0;
    if (!(vPos[0] == vRecPos[0] && vPos[1] == vRecPos[1] && vPos[2] == vRecPos[2])) {
        bChanged = 1;
    } else {
        float vCmp[4];
        vCmp[0] = vRecRot[0]; vCmp[1] = vRecRot[1]; vCmp[2] = vRecRot[2]; vCmp[3] = vRecRot[3];
        if (sub_8247B3A0(vRot, vCmp) == 0)
            bChanged = 1;
    }
    if (bChanged == 0) {
        if (*(unsigned short*)(pArg + 0xC) == 0x3E8)
            return 0;
        *(unsigned short*)(pArg + 0xC) = 0x3E8;
        *(int*)(pArg + 8) = 1;
    } else {
        *(unsigned short*)(pArg + 0xC) = 0x64;
    }
    return 1;
}

// 82479CC8 - PROVISIONAL name: fills a 0x72 vehicle state record (pos, rot, two vectors, flags, two session values).
void cNetVehicle_BuildStateRecord_82479CC8(char* pThis, unsigned char* pRec)
{
    char* pObj = *(char**)(pThis + 0x40);
    float vPos[4];
    pRec[0] = 0x72;
    vPos[0] = vPos[1] = vPos[2] = 0.0f;
    *(unsigned int*)(pRec + 1) = *(unsigned int*)(pThis + 0x30) & 0xFFFF;
    (*(NetVehVfnOut_t*)(*(char**)pObj + 0xB4))(pObj, vPos);
    *(float*)(pRec + 9) = vPos[0];
    *(float*)(pRec + 0xD) = vPos[1];
    *(float*)(pRec + 0x11) = vPos[2];
    float vRot[4];
    (*(NetVehVfnOut_t*)(*(char**)pObj + 0x284))(pObj, vRot);
    *(float*)(pRec + 0x15) = vRot[0];
    *(float*)(pRec + 0x19) = vRot[1];
    *(float*)(pRec + 0x1D) = vRot[2];
    *(float*)(pRec + 0x21) = vRot[3];
    float vLin[4];
    vLin[0] = vLin[1] = vLin[2] = 0.0f;
    (*(NetVehVfnOut_t*)(*(char**)pObj + 0x178))(pObj, vLin);
    *(float*)(pRec + 0x25) = vLin[0];
    *(float*)(pRec + 0x29) = vLin[1];
    *(float*)(pRec + 0x2D) = vLin[2];
    float vAng[4];
    vAng[0] = vAng[1] = vAng[2] = 0.0f;
    (*(NetVehVfnOut_t*)(*(char**)pObj + 0x180))(pObj, vAng);
    *(float*)(pRec + 0x31) = vAng[0];
    *(float*)(pRec + 0x35) = vAng[1];
    *(float*)(pRec + 0x39) = vAng[2];
    pRec[0x42] = (unsigned char)(unsigned int)(*(NetVehVfn_t*)(*(char**)pObj + 0x254))(pObj);
    pRec[0x3D] = pThis[0x12E];
    pRec[0x3E] = pThis[0x12F];
    pRec[0x3F] = pThis[0x130];
    pRec[0x40] = pThis[0x12D];
    pRec[0x41] = pThis[0x12C];
    pRec[0x43] = pThis[0x131];
    *(unsigned int*)(pRec + 5) = sub_824671A0(g_pSessionComm_82DE3EA0);
    *(unsigned int*)(pRec + 0x45) = sub_824671A0(g_pSessionComm_82DE3EA0);
}

// 82479ED0 - PROVISIONAL name: if the state check passes, builds and sends the 0x49-byte state record.
Fun_Runtime::RetVal* cNetVehicle_SendStateRecord_82479ED0(Fun_Runtime::RetVal* pOut, char* pThis, cNetComm* pComm, char* pArg)
{
    if (cNetVehicle_ShouldSendState_824799E0(pThis, pArg, pComm) == 0) {
        *(unsigned int*)pOut = g_NetVehicleOk_8309153C;
        return pOut;
    }
    unsigned char* pRec = *(unsigned char**)(pArg + 0x14);
    cNetVehicle_BuildStateRecord_82479CC8(pThis, pRec);
    Fun_Runtime::RetVal r = pComm->SendMessageTo((unsigned char)*(unsigned int*)(pArg + 8), pRec[0], pRec, 0x49);
    *(int*)(pThis + 4) += 0x49;
    *pOut = r;
    return pOut;
}

// 82479F70 - PROVISIONAL name: dispatches a received vehicle message id (0x72 / 0x73).
unsigned int* cNetVehicle_ApplyDeadReckonRecord_8247A0D0(unsigned int* pOut, char* pThis, char* pData);

unsigned int* cNetVehicle_ApplyStateRecord_82479FE0(unsigned int* pOut, char* pThis, char* pRec);

unsigned int* cNetVehicle_DispatchRecv_82479F70(unsigned int* pOut, char* pThis, int nMsgId, int nUnused, char* pData)
{
    switch ((unsigned int)nMsgId) {
    case 0x72:
        cNetVehicle_ApplyDeadReckonRecord_8247A0D0(pOut, pThis, pData);
        break;
    case 0x73:
        cNetVehicle_ApplyStateRecord_82479FE0(pOut, pThis, pData);
        break;
    default:
        *pOut = 1;
        break;
    }
    return pOut;
}

// 82479FE0 - PROVISIONAL name: applies a received 0x25-byte vehicle state record (position, rotation) to the vehicle.
typedef void (*NetVehicleSetVfn_t)(void* pThis, float* pVec);
extern void sub_82463AE8(char* pThis); // retail 82463AE8 (cNetBase.cpp), declared only

unsigned int* cNetVehicle_ApplyStateRecord_82479FE0(unsigned int* pOut, char* pThis, char* pRec)
{
    char* pVehicle = *(char**)(pThis + 0x40);
    *(int*)(pThis + 0x10) += 0x25;
    if (pVehicle != 0) {
        float vPos[4];
        vPos[0] = *(float*)(pRec + 9);
        vPos[1] = *(float*)(pRec + 0xD);
        vPos[2] = *(float*)(pRec + 0x11);
        (*(NetVehicleSetVfn_t*)(*(char**)pVehicle + 0xA4))(pVehicle, vPos);
        float vRot[4];
        vRot[0] = *(float*)(pRec + 0x15);
        vRot[1] = *(float*)(pRec + 0x19);
        vRot[2] = *(float*)(pRec + 0x1D);
        vRot[3] = *(float*)(pRec + 0x21);
        (*(NetVehicleSetVfn_t*)(*(char**)pVehicle + 0x280))(pVehicle, vRot);
    }
    sub_82463AE8(pThis);
    *pOut = 1;
    return pOut;
}

// 8247A0D0 - PROVISIONAL name: applies a received 0x49-byte vehicle dead-reckoning record (pos, quat, vel, angvel, time).
extern const float g_f8206F394[1];  // slerp factor, 8206F394 +0x0
extern const float g_f8206F394_2C74; // 8206F394 + 0x2C74 (position blend weight A)
extern const float g_f8206F394_1628; // 8206F394 + 0x1628 (position blend weight B)
extern const float g_f8206F394_2F3C; // 8206F394 + 0x2F3C (dt scale for extrapolation)
extern const float g_f8206F394_2F38; // 8206F394 + 0x2F38 (dt scale for velocity)
extern const float g_f82071278;      // squared-distance snap threshold
extern void cVehicle_Unknown824D22A0(char* pVehicle, char* pArg);            // retail 824D22A0, declared only
extern unsigned int cNetCommManager_GetTime_824671A0(char* pComm);           // retail 824671A0, declared only

typedef void (*NetVehVfnV_t)(void* pThis, void* pV);
typedef unsigned char (*NetVehVfnBool_t)(void* pThis);

unsigned int* cNetVehicle_ApplyDeadReckonRecord_8247A0D0(unsigned int* pOut, char* pThis, char* pRec)
{
    *(int*)(pThis + 0x10) += 0x49;
    if (*(unsigned int*)(pRec + 5) <= *(unsigned int*)(pThis + 0x28)) {
        *pOut = 1;
        return pOut;
    }
    *(unsigned int*)(pThis + 0x28) = *(unsigned int*)(pRec + 5);
    char* pVeh = *(char**)(pThis + 0x40);
    void** vt = *(void***)pVeh;
    if ((*(NetVehVfnBool_t*)((char*)vt + 0xF0))(pVeh)) {
        *pOut = 1;
        return pOut;
    }
    __declspec(align(16)) float vPos[4];   // 0x80
    __declspec(align(16)) float vQuat[4];  // 0x90
    __declspec(align(16)) float vVel[4];   // 0xA0
    __declspec(align(16)) float vAng[4];   // 0x100
    __declspec(align(16)) float vCur[4];   // current position
    __declspec(align(16)) float vTmp[4];
    __declspec(align(16)) float vOut[4];
    __declspec(align(16)) float vCurQ[4];
    __declspec(align(16)) float vSlerpT[4];
    vPos[0] = *(float*)(pRec + 9);  vPos[1] = *(float*)(pRec + 0xD);  vPos[2] = *(float*)(pRec + 0x11); vPos[3] = 0.0f;
    vQuat[0] = *(float*)(pRec + 0x15); vQuat[1] = *(float*)(pRec + 0x19); vQuat[2] = *(float*)(pRec + 0x1D); vQuat[3] = *(float*)(pRec + 0x21);
    vVel[0] = *(float*)(pRec + 0x25); vVel[1] = *(float*)(pRec + 0x29); vVel[2] = *(float*)(pRec + 0x2D); vVel[3] = 0.0f;
    vAng[0] = *(float*)(pRec + 0x31); vAng[1] = *(float*)(pRec + 0x35); vAng[2] = *(float*)(pRec + 0x39); vAng[3] = 0.0f;

    int dt = (int)(cNetCommManager_GetTime_824671A0(g_pSessionComm_82DE3EA0) - *(unsigned int*)(pRec + 0x45));
    typedef void (*GetPosVfn_t)(float* pRet, void* pSub);
    void** subVt = *(void***)(pVeh + 0x20);
    (*(GetPosVfn_t*)((char*)subVt + 0xC))(vCur, pVeh + 0x20);

    float fA = g_f8206F394_2C74;
    float fB = g_f8206F394_1628;
    if (dt > 0) {
        float fDt = (float)(unsigned int)dt;
        float fExt = fDt * g_f8206F394_2F3C;
        float vExt[3];
        for (int i = 0; i < 3; i++) vExt[i] = vVel[i] * fExt + vPos[i];
        float vBlend[4];
        for (int i = 0; i < 3; i++) vBlend[i] = vCur[i] * fA + vExt[i] * fB;
        vBlend[3] = 0.0f;
        float fVel = g_f8206F394_2F38;
        for (int i = 0; i < 3; i++) vOut[i] = vVel[i] * fVel + vExt[i] - vBlend[i];
        vOut[3] = 0.0f;
        (*(NetVehVfnV_t*)((char*)vt + 0xA4))(pVeh, vBlend);
        (*(NetVehVfnV_t*)((char*)vt + 0x174))(pVeh, vOut);
    }
    (*(NetVehVfnV_t*)((char*)vt + 0x284))(pVeh, vCurQ);
    vSlerpT[0] = vSlerpT[1] = vSlerpT[2] = vSlerpT[3] = g_f8206F394[0];
    XMVECTOR q = XMQuaternionSlerpV(*(XMVECTOR*)vCurQ, *(XMVECTOR*)vQuat, *(XMVECTOR*)vSlerpT);
    *(XMVECTOR*)vTmp = q;
    (*(NetVehVfnV_t*)((char*)vt + 0x17C))(pVeh, vAng);
    (*(NetVehVfnV_t*)((char*)vt + 0x280))(pVeh, vTmp);

    float dx = vCur[0] - vPos[0], dy = vCur[1] - vPos[1], dz = vCur[2] - vPos[2];
    if (dx * dx + dy * dy + dz * dz < g_f82071278 && (*(unsigned char*)(pVeh + 0xBB) & 1)) {
        float vBlend[4];
        for (int i = 0; i < 3; i++) vBlend[i] = vCur[i] * fA + vPos[i] * fB;
        vBlend[3] = 0.0f;
        (*(NetVehVfnV_t*)((char*)vt + 0xA4))(pVeh, vBlend);
        float vZero[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        (*(NetVehVfnV_t*)((char*)vt + 0x174))(pVeh, vZero);
        (*(NetVehVfnV_t*)((char*)vt + 0x284))(pVeh, vCurQ);
        q = XMQuaternionSlerpV(*(XMVECTOR*)vQuat, *(XMVECTOR*)vCurQ, *(XMVECTOR*)vSlerpT);
        *(XMVECTOR*)vTmp = q;
        (*(NetVehVfnV_t*)((char*)vt + 0x17C))(pVeh, vAng);
        (*(NetVehVfnV_t*)((char*)vt + 0x280))(pVeh, vTmp);
    } else {
        (*(NetVehVfnV_t*)((char*)vt + 0xA4))(pVeh, vPos);
        (*(NetVehVfnV_t*)((char*)vt + 0x174))(pVeh, vVel);
        (*(NetVehVfnV_t*)((char*)vt + 0x280))(pVeh, vQuat);
        (*(NetVehVfnV_t*)((char*)vt + 0x17C))(pVeh, vAng);
    }
    pThis[0x156] = 0;
    pThis[0x14A] = pRec[0x3D];
    pThis[0x14B] = pRec[0x3E];
    pThis[0x14C] = pRec[0x3F];
    pThis[0x149] = pRec[0x40];
    pThis[0x148] = pRec[0x41];
    pThis[0x14D] = pRec[0x43];
    if (!(*(NetVehVfnBool_t*)((char*)vt + 0xE0))(pVeh)) {
        cVehicle_Unknown824D22A0(pVeh, pThis + 0x13C);
    }
    *pOut = 1;
    return pOut;
}
