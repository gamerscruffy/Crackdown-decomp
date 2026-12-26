// cNetWeapon.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetWeapon.cpp
// Raw-offset pass; names are PROVISIONAL.
#include "fundamental/Memory.h"

extern unsigned int* cNetEquipment_BuildCreateRecord_82474170(unsigned int* pOut, char* pSrc, unsigned char* pOutType, char* pRec);
extern unsigned int g_NetGrenadeOk_8309153C; // DAT_8309153C

static const char s_cNetWeapon_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetWeapon.cpp";

// 8247A720 - PROVISIONAL name: resets the weapon's link fields (+0x58..+0xA0) to their initial values and bumps the byte at +0x25 by 5.
void cNetWeapon_ResetLinkState_8247A720(unsigned int* pRet, char* pThis)
{
    *(int*)(pThis + 0x58) = 1;
    *(char*)(pThis + 0x64) = 1;
    *(int*)(pThis + 0x70) = 1;
    *(int*)(pThis + 0x80) = 1;
    *(int*)(pThis + 0x90) = 1;
    *(int*)(pThis + 0xA0) = 1;
    *(int*)(pThis + 0x98) = 1;
    unsigned char nByte = *(unsigned char*)(pThis + 0x25);
    *(int*)(pThis + 0x60) = 0;
    *(char*)(pThis + 0x25) = (char)(nByte + 5);
    *(short*)(pThis + 0x5C) = 0xC8;
    *(char*)(pThis + 0x65) = 0;
    *(short*)(pThis + 0x6C) = 0;
    *(int*)(pThis + 0x68) = 0;
    *(short*)(pThis + 0x7C) = 0;
    *(int*)(pThis + 0x78) = 2;
    *(short*)(pThis + 0x8C) = 0;
    *(int*)(pThis + 0x88) = 2;
    *(short*)(pThis + 0x9C) = 0xC8;
    *pRet = g_NetGrenadeOk_8309153C;
}

// 8247A790 - PROVISIONAL name: builds the weapon part of the create record (+0x4A..+0x74) and counts its two parts.
unsigned int* cNetWeapon_BuildCreateRecord_8247A790(unsigned int* pOut, char* pSrc, unsigned char* pCounter, char* pRec)
{
    unsigned int tmp;
    cNetEquipment_BuildCreateRecord_82474170(&tmp, pSrc, pCounter, pRec);
    unsigned char nCount = *pCounter;
    *(unsigned int*)(pRec + 0x50) = *(unsigned int*)(pSrc + 0x90);
    *(unsigned int*)(pRec + 0x4C) = *(unsigned int*)(pSrc + 0x88);
    *(float*)(pRec + 0x58) = 0.0f;
    pRec[0x4B] = 1;
    pRec[0x4A] = 0;
    *(unsigned short*)(pRec + 0x54) = *(unsigned short*)(pSrc + 0x8C);
    *(void**)(pRec + 0x5C) = operator new(0x3a, eMem_Default, s_cNetWeapon_File, 0x6b);
    *(unsigned int*)(pRec + 0x68) = *(unsigned int*)(pSrc + 0xA0);
    *(unsigned int*)(pRec + 0x64) = *(unsigned int*)(pSrc + 0x98);
    *(float*)(pRec + 0x70) = 0.0f;
    pRec[0x63] = 1;
    pRec[0x62] = 0;
    *(unsigned short*)(pRec + 0x6C) = *(unsigned short*)(pSrc + 0x9C);
    *(void**)(pRec + 0x74) = operator new(0xb, eMem_Default, s_cNetWeapon_File, 0x74);
    *pCounter = nCount + 2;
    *pOut = g_NetGrenadeOk_8309153C;
    return pOut;
}

extern int* Ctor82474370(int* p, int* o, char k, int a, int b); // retail 82474370 (base handler)

extern unsigned char cNetEquipment_SyncRecordField_824743D8(char* pThis, unsigned char nMode, char* pRec); // cNetEquipment.cpp

// retail 8247A990 - PROVISIONAL name: modes 3 and 4 are handled here (return 1); any other mode goes to the base field sync.
unsigned char cNetWeapon_SyncRecordField_8247A990(char* pThis, unsigned char nMode, char* pRec)
{
    if ((unsigned char)(nMode - 3) <= 1)
        return 1;
    return cNetEquipment_SyncRecordField_824743D8(pThis, nMode, pRec);
}

// retail 8247A9B0 - PROVISIONAL name: message types 3 and 4 go to virtuals 0x88 / 0x9C, others to the base handler
unsigned int* sub_8247A9B0(unsigned int* pOut, char* pThis, unsigned char nType, int nUnused, char* pArg)
{
    extern unsigned int g_NetGrenadeOk_8309153C; // DAT_8309153C
    typedef unsigned int* (*tHandler)(void*, void*, char*);
    unsigned int aResult[3];
    unsigned int* pRes;
    *pOut = g_NetGrenadeOk_8309153C;
    if (nType == 3)
        pRes = (*(tHandler**)pThis)[0x88 / 4](&aResult[2], pThis, pArg);
    else if (nType == 4)
        pRes = (*(tHandler**)pThis)[0x9C / 4](&aResult[1], pThis, pArg);
    else
        pRes = (unsigned int*)Ctor82474370((int*)&aResult[0], (int*)pThis, (char)nType, nUnused, (int)pArg);
    *pOut = *pRes;
    return pOut;
}

unsigned int* cNetProp_DispatchRecv_82478AA8(unsigned int* pOut, char* pThis, unsigned int nMsgId, int nUnused, void* pData);

// retail 8247AF20 - PROVISIONAL name: cNetWeapon message dispatch; ids 0x89..0x8E go to virtuals on the object.
unsigned int* sub_8247AF20(unsigned int* pOut, char* pThis, int nMsgId, int nUnused, char* pData)
{
    typedef void (*tHandler)(unsigned int* pOut, char* pThis, char* pData);
    int nSlot;
    switch (nMsgId)
    {
    case 0x89: nSlot = 0x8c / 4; break;
    case 0x8a: nSlot = 0x90 / 4; break;
    case 0x8d: nSlot = 0x94 / 4; break;
    case 0x8e: nSlot = 0x98 / 4; break;
    default:
        cNetProp_DispatchRecv_82478AA8(pOut, pThis, nMsgId, nUnused, pData);
        return pOut;
    }
    (*reinterpret_cast<tHandler**>(pThis))[nSlot](pOut, pThis, pData);
    return pOut;
}
