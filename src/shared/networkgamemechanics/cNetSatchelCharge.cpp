// cNetSatchelCharge.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetSatchelCharge.cpp
// Raw-offset pass; names are PROVISIONAL.
#include "fundamental/Memory.h"

extern void sub_82475E40(void* pTemp); // retail 82475E40 (cNetGrenade.cpp), declared only
extern unsigned int g_NetSatchelOk_8309153C;
extern const float g_f820722CC; // retail 820722CC (1.0f) // DAT_8309153C
extern char* cNetBase_Ctor_82463380(char* pThis); // retail 82463380, declared only (base ctor)
extern char g_vtbl_820AE890[]; // retail 820AE890 vtable
extern float g_f82BAB4F8; // retail 82BAB4F8 (default float)
extern unsigned g_u_8306BC2C;
extern char* g_pObjList_82D98EFC; // DAT_82D98EFC (+0xC = intrusive list head; node +4 next, +8 object)
extern char* g_pObjFactory_830A771C; // DAT_830A771C
extern void* sub_8213B9D8(char* pFactory, char* pName, float* pMatrix, int a, int b, unsigned nId, int c, int d, float f); // retail 8213B9D8, declared only
extern char* sub_82396898(void* pObj, float fVal); // retail 82396898, declared only
extern void sub_82462E60(char* pSrc, float* pOut); // retail 82462E60, declared only
typedef void (*NetSatchelVfnApply_t)(void* pRet, void* pThis, char* pRec); // class descriptor (see cCWSatchelCharge.cpp)
extern unsigned int* sub_82474750(unsigned char* pRet, char* pThis, char* pRec); // retail 82474750, declared only
extern void sub_8235EDE8(char* pLight); // retail 8235EDE8 (SatchelChargeLight), declared only

static const char s_cNetSatchelCharge_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetSatchelCharge.cpp";

// 82479158 - PROVISIONAL name: finds (or spawns) the object for a received create record, then applies the record to its net component.
unsigned int* cNetSatchelCharge_CreateFromRecord_82479158(unsigned int* pOut, char* pRec)
{
    float m[0x38 / 4];
    unsigned int nOk = g_NetSatchelOk_8309153C;
    unsigned nId = *(unsigned int*)(pRec + 1) & 0xFFFF;
    m[0] = g_f820722CC; m[1] = 0.0f; m[2] = 0.0f;
    m[4] = 0.0f; m[5] = g_f820722CC; m[6] = 0.0f;
    m[8] = 0.0f; m[9] = 0.0f; m[10] = g_f820722CC;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f;
    sub_82462E60(pRec + 0x39, m);
    void* pObj = 0;
    for (char* pNode = *(char**)(g_pObjList_82D98EFC + 0xC); pNode != 0; pNode = *(char**)(pNode + 4)) {
        char* pEntry = *(char**)(pNode + 8);
        if ((*(unsigned int*)(pEntry + 0x30) & 0xFFFF) == nId) {
            if (pEntry != 0)
                pObj = *(void**)(pEntry + 0x40);
            break;
        }
    }
    if (pObj == 0) {
        pObj = sub_8213B9D8(g_pObjFactory_830A771C, pRec + 0x19, m, 0, 1, nId, 0, 2, 0.0f);
        if (pObj == 0) {
            *pOut = 2;
            return pOut;
        }
    }
    char* pComp = *(char**)(sub_82396898(pObj, *(float*)(pRec + 0x71)) + 0xC4);
    unsigned char ret[8];
    (*(NetSatchelVfnApply_t*)(*(char**)pComp + 0x24))(ret, pComp, pRec);
    *pOut = nOk;
    *(int*)(pComp + 0x48) = 3;
    return pOut;
}

extern void sub_824634D8(char* pThis); // retail 824634D8 (cNetObject base reset), declared only

// 824792B0 - PROVISIONAL name: tail-call thunk to the net-object base reset.
void cNetSatchelCharge_BaseResetThunk_824792B0(char* pThis)
{
    sub_824634D8(pThis);
}

// 824792B8 - PROVISIONAL name: replaces the prop record's 0x12-byte buffer (+0x2C) with a fresh allocation.
unsigned int* cNetSatchelCharge_ReallocRecordBuffer_824792B8(unsigned int* pOut, int nUnused1, int nUnused2, char* pRec)
{
    unsigned char tmp[16];
    sub_82475E40(tmp);
    if (*(void**)(pRec + 0x2C) != 0) {
        Fun_Runtime::cMemoryBlock block(*(void**)(pRec + 0x2C), Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        *(void**)(pRec + 0x2C) = 0;
    }
    *(void**)(pRec + 0x2C) = operator new(0x12, eMem_Default, s_cNetSatchelCharge_File, 0x40);
    *pOut = g_NetSatchelOk_8309153C;
    return pOut;
}

extern void sub_824634D8(char* pThis);   // retail 824634D8, declared only (base reset)
extern unsigned char sub_824743D8(char* pThis, unsigned char nMode, char* pRec); // retail 824743D8, declared only

// 82479350 - PROVISIONAL name: syncs one field of the record (+0x14) from the object depending on mode (1, 3, 4; others use base).
unsigned char cNetSatchelCharge_SyncRecordField_82479350(char* pThis, unsigned char nMode, char* pRec)
{
    char* pOut;
    unsigned char v;
    if (nMode == 1) {
        if (sub_824743D8(pThis, nMode, pRec) != 0)
            return 1;
        pOut = *(char**)(pRec + 0x14);
        if (*(char**)(pThis + 0x40) == 0)
            return 0;
        v = *(*(unsigned char**)(pThis + 0x40) + 0x5B9);
        if (pOut[0x11] != v)
            pOut[0x11] = v;
        return 1;
    }
    if (nMode == 3) {
        pOut = *(char**)(pRec + 0x14);
        v = *(unsigned char*)(pThis + 0x174);
        if (pOut[5] == v)
            return 0;
        pOut[5] = v;
        return 1;
    }
    if ((unsigned int)(nMode - 3) <= 1)
        return 1;
    return sub_824743D8(pThis, nMode, pRec);
}

// 82479430 - PROVISIONAL name: advances the read cursor by 0x12 and, if flagged, triggers the satchel light on the attached object.
unsigned int* cNetSatchelCharge_ApplyRecord_82479430(unsigned int* pOut, char* pThis, char* pRec)
{
    char* pLight;
    unsigned char tmp[16];
    *(int*)(pThis + 0x10) += 0x12;
    char* pObj = *(char**)(pThis + 0x40);
    if (pObj != 0 && (*(unsigned char (**)(void*, unsigned))(**(int**)(pObj + 0x34) + 4))(pObj + 0x34, g_u_8306BC2C) != 0)
        pLight = *(char**)(pThis + 0x40);
    else
        pLight = 0;
    unsigned int* pRes = sub_82474750(tmp, pThis, pRec);
    if (*pRes == 2) {
        *pOut = 2;
        return pOut;
    }
    if (*(unsigned char*)(pRec + 0x11) != 0)
        sub_8235EDE8(pLight);
    *pOut = 1;
    return pOut;
}

// 824794E8 - PROVISIONAL name: constructor; sets vtable 820AE890 and zero/default-initialises the state block (+0x120..+0x156).
char* cNetSatchelCharge_Ctor_824794E8(char* pThis)
{
    char* p = cNetBase_Ctor_82463380(pThis);
    *(char**)p = g_vtbl_820AE890;
    *(float*)(p + 0x120) = g_f82BAB4F8;
    *(float*)(p + 0x124) = g_f82BAB4F8;
    *(float*)(p + 0x128) = g_f82BAB4F8;
    p[0x12C] = 0; p[0x12D] = 0; p[0x12E] = 0; p[0x12F] = 0;
    p[0x130] = 0; p[0x131] = 0; p[0x132] = 0; p[0x133] = 0;
    p[0x134] = 0; p[0x135] = 0; p[0x136] = 0; p[0x137] = 0;
    p[0x138] = 0; p[0x139] = 0; p[0x13A] = 0;
    *(float*)(p + 0x13C) = g_f82BAB4F8;
    *(float*)(p + 0x140) = g_f82BAB4F8;
    *(float*)(p + 0x144) = g_f82BAB4F8;
    p[0x148] = 0; p[0x149] = 0; p[0x14A] = 0; p[0x14B] = 0;
    p[0x14C] = 0; p[0x14D] = 0; p[0x14E] = 0; p[0x14F] = 0;
    p[0x150] = 0; p[0x151] = 0; p[0x152] = 0; p[0x153] = 0;
    p[0x154] = 0; p[0x155] = 0; p[0x156] = 0;
    return p;
}

// 82479610 - PROVISIONAL name: resets the object's state block (+0x1A4, +0x44, +0x48, +0x22, +0x1A9).
void cNetSatchelCharge_Reset_82479610(char* pThis)
{
    sub_824634D8(pThis);
    *(float*)(pThis + 0x1A4) = 0.0f;
    *(int*)(pThis + 0x44) = 1;
    *(int*)(pThis + 0x48) = 3;
    pThis[0x22] = 1;
    pThis[0x1A9] = 0;
}

// 82479668 - PROVISIONAL name: resets the link fields (+0x58 = 1, +0x5C = 100, +0x60 = 0, flags +0x64/+0x65) and bumps the byte at +0x25.
void cNetSatchelCharge_ResetLinkState_82479668(unsigned int* pRet, char* pThis)
{
    *(int*)(pThis + 0x58) = 1;
    *(char*)(pThis + 0x64) = 1;
    unsigned char nByte = *(unsigned char*)(pThis + 0x25);
    *(int*)(pThis + 0x60) = 0;
    *(short*)(pThis + 0x5C) = 0x64;
    *(char*)(pThis + 0x65) = 0;
    *(char*)(pThis + 0x25) = (char)(nByte + 1);
    *pRet = g_NetSatchelOk_8309153C;
}

extern int g_nSessionFailed_82C62588; // DAT_82C62588

// 82479420 - PROVISIONAL name: returns the global status code 82C62588 through the out pointer.
void cNetSatchelCharge_RetStatus_82479420(int* pOut)
{
    *pOut = g_nSessionFailed_82C62588;
}
