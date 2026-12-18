// cNetVehicle.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetVehicle.cpp
// Raw-offset pass; names are PROVISIONAL.
#include "fundamental/Memory.h"

extern unsigned int g_NetVehicleOk_8309153C; // DAT_8309153C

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

// 82479F70 - PROVISIONAL name: dispatches a received vehicle message id (0x72 / 0x73).
extern unsigned int* sub_8247A0D0(unsigned int* pOut, char* pThis, char* pData); // retail 8247A0D0, declared only

unsigned int* cNetVehicle_ApplyStateRecord_82479FE0(unsigned int* pOut, char* pThis, char* pRec);

unsigned int* cNetVehicle_DispatchRecv_82479F70(unsigned int* pOut, char* pThis, int nMsgId, int nUnused, char* pData)
{
    if (nMsgId == 0x72) {
        sub_8247A0D0(pOut, pThis, pData);
    } else {
        if (nMsgId != 0x73) {
            *pOut = 1;
            return pOut;
        }
        cNetVehicle_ApplyStateRecord_82479FE0(pOut, pThis, pData);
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
