// z:\rtw\depts\prog\libraries\shared\ai\agents\vehicleagents\cDriveToAgent.cpp (part: exposed enum only so far)
#include "script/cExposeObject.h"
#include "fundamental/Memory.h"

// PROVISIONAL class name: the exposed enum "eEndBehaviour" (one cExposeObject subclass per enum).
class cExposedEnum_eEndBehaviour : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 821A18F0 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 821A1A50
};

const char* cExposedEnum_eEndBehaviour::RetName() const { return "eEndBehaviour"; }

void cExposedEnum_eEndBehaviour::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nStop", 5, 0.0f);
    ExposeSetTableNumber(this, L, "nChase", 6, 1.0f);
    ExposeSetTableNumber(this, L, "nRam", 4, 2.0f);
    ExposeSetTableNumber(this, L, "nFollow", 7, 3.0f);
    ExposeSetTableNumber(this, L, "nBurnout", 8, 4.0f);
    ExposeSetTableNumber(this, L, "nDriveOnRoute", 13, 5.0f);
    ExposeSetTableNumber(this, L, "nBurnoutOnRoute", 15, 6.0f);
}

// PROVISIONAL cDriveToAgent init (retail 821A2A80): raw-offset, owner class not yet modeled.
extern void sub_821AA620(char* pThis);
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern void sub_821BDAF8(void* p);
extern void sub_821BCB18(void* p);
extern float g_f82BAB4F8;
namespace Fun_Runtime { class cClass; }
extern Fun_Runtime::cClass* g_pClass_cLandVehicle;

static const char s_cDriveToAgent_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\agents\\vehicleagents\\cDriveToAgent.cpp";

static __forceinline char* DriveTo_Veh(char* pThis)
{
    char* p = *(char**)(pThis + 0x80);
    return p ? p - 0x20 : 0;
}

// retail 821A1B30 - PROVISIONAL name: cDriveToAgent constructor (state fields; 0x1FB0 block is built later by the init at 821A2A80).
extern void AI_cGenericVehicleAgent_Construct_821AA328(char* pThis);
extern void sub_82AB6918(void* pDest, const void* pSrc, int nCount); // retail 82AB6918 (memcpy/strncpy)
extern char Vtbl_8207EA80[];                                          // retail 8207EA80
extern char Str_8207E754[];                                           // retail 8207E754 (agent name, 0x1D bytes)
extern int g_n8306F480[3];                                            // retail 8306F480 (vector constant)
extern float g_f82BAB4FC;                                             // retail 82BAB4FC
extern unsigned char g_b82DE236D;                                     // retail 82DE236D

void sub_821A1B30(char* pThis)
{
    int* p = (int*)pThis;
    AI_cGenericVehicleAgent_Construct_821AA328(pThis);
    *(char**)pThis = Vtbl_8207EA80;
    p[0x30] = 0;
    p[0x34] = g_n8306F480[0];
    p[0x35] = g_n8306F480[1];
    p[0x36] = g_n8306F480[2];
    p[0x37] = 0x3f800000;
    p[0x38] = 0;
    p[0x39] = 0;
    p[0x3a] = 0;
    p[0x3c] = 0;
    p[0x3d] = 0;
    p[0x3e] = 0;
    p[0x40] = 0;
    p[0x41] = 0;
    p[0x42] = 0;
    p[0x44] = 0;
    p[0x45] = 0;
    p[0x46] = 0;
    float* pf = (float*)pThis;
    for (int i = 0x48; i <= 0x53; i++)
    {
        pf[i] = g_f82BAB4F8;
    }
    *(unsigned char*)(pThis + 0x187) = 1;
    *(unsigned char*)(p + 0x54) = 0;
    *(unsigned char*)(pThis + 0x151) = 0;
    *(unsigned char*)(pThis + 0x152) = 0;
    *(unsigned char*)(pThis + 0x153) = 0;
    *(unsigned char*)(p + 0x55) = 0;
    *(unsigned char*)(pThis + 0x155) = 0;
    p[0x56] = 0;
    p[0x57] = 0;
    p[0x58] = 0;
    *(unsigned char*)(p + 0x59) = 0;
    *(unsigned char*)(p + 0x5c) = 0;
    *(unsigned char*)(pThis + 0x171) = 0;
    *(unsigned char*)(pThis + 0x172) = 0;
    *(unsigned char*)(pThis + 0x173) = 0;
    *(unsigned char*)(p + 0x5d) = 0;
    p[0x5e] = 0;
    *(unsigned char*)(p + 0x61) = 0;
    *(unsigned char*)(pThis + 0x185) = 0;
    *(unsigned char*)(pThis + 0x186) = 0;
    p[0x62] = 0;
    p[100] = g_n8306F480[0];
    p[0x65] = g_n8306F480[1];
    p[0x66] = g_n8306F480[2];
    p[0x67] = 0x3f800000;
    p[0x68] = 0;
    p[0x69] = 0;
    pf[0x6a] = -g_f82BAB4FC;
    pf[0x6b] = g_f82BAB4F8;
    p[0x70] = 0;
    sub_82AB6918(pThis + 8, Str_8207E754, 0x1d);
    *(unsigned char*)(pThis + 0x25) = 0;
    p[0x6c] = 0x14;
    p[0x6e] = 0x14;
    g_b82DE236D = 0;
    p[0x6d] = 0x14;
}

void AI_cDriveToAgent_Init_821A2A80(char* pThis)
{
    sub_821AA620(pThis);
    char* pBlk = (char*)sub_82381650(0x1FB0, 0x26, s_cDriveToAgent_File, 0x1ED);
    char* pOut = 0;
    if (pBlk)
    {
        *(int*)pBlk = 0;
        pBlk[4] = 0;
        pBlk[5] = 0;
        sub_821BDAF8(pBlk + 0x10);
        sub_821BCB18(pBlk + 0x1F70);
        *(int*)(pBlk + 0x1F7C) = 0;
        *(int*)(pBlk + 0x1F80) = 2;
        float f = g_f82BAB4F8;
        *(float*)(pBlk + 0x1F90) = f;
        *(float*)(pBlk + 0x1F98) = f;
        *(float*)(pBlk + 0x1F94) = f;
        *(float*)(pBlk + 0x1FA0) = g_f82BAB4F8;
        pOut = pBlk;
    }
    *(char**)(pThis + 0x1C0) = pOut;
    char* pVeh = DriveTo_Veh(pThis);
    void* pSub = pVeh + 0x34;
    if (((char(*)(void*, void*))(*(void***)pSub)[1])(pSub, g_pClass_cLandVehicle))
        *(int*)(DriveTo_Veh(pThis) + 0x16BC) = 0;
    *(char*)(DriveTo_Veh(pThis) + 0x11DD) = 1;
    pThis[0x187] = 1;
    *(int*)(pThis + 0x1A0) = 0;
    *(int*)(pThis + 0x1A4) = 0;
}

typedef float (*VFuncRetFloat)(void*);
typedef int (*VFuncRetInt)(void*);

// retail 821A1820 - PROVISIONAL name: speed of the agent's vehicle (+0x64 sub-object, vslot 0x358) converted mph -> m/s.
float AI_cDriveToAgent_GetVehicleSpeed_821A1820(char* pThis)
{
    char* pObj = *(char**)(pThis + 0x64);
    pObj = pObj ? pObj - 0x20 : 0;
    double d = (double)((VFuncRetFloat)(*(void***)pObj)[0x358 / 4])(pObj);
    return (float)(d * 0.44703999161720276);
}

// retail 821A1890 - PROVISIONAL name: returns 1 unless (no override at +0x94 and the vehicle's vslot 0x260 reports non-zero).
int AI_cDriveToAgent_IsVehicleFree_821A1890(char* pThis)
{
    if (*(int*)(pThis + 0x94) == 0)
    {
        char* pObj = *(char**)(pThis + 0x80);
        pObj = pObj ? pObj - 0x20 : 0;
        if (((VFuncRetInt)(*(void***)pObj)[0x260 / 4])(pObj) != 0)
            return 0;
    }
    return 1;
}

extern char* sub_82504188(void* pId);
extern float g_f8206FF7C;
extern float g_f82071F00;
extern void* g_p82DE3F50;
extern void sub_821A28D8(char* pThis);

// retail 821A1F98 - PROVISIONAL name: agent speed limit scaled by a per-class table entry (sum of two u16 fields * constant, clamped).
float cDriveToAgent_GetScaledLimit_821A1F98(char* pThis)
{
    char* pTable = reinterpret_cast<char*>(g_p82DE3F50);
    if (pTable)
    {
        void* pObj = *reinterpret_cast<void**>(pThis + 0x80);
        char idBuf[8];
        void* pId = ((void*(*)(void*, void*))(*reinterpret_cast<void***>(pObj))[0xC / 4])(idBuf, pObj);
        char* pEnt = sub_82504188(pId);
        if (pEnt)
        {
            int nIdx = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pEnt + 0x150C) + 0x14);
            char* pBase = *reinterpret_cast<char**>(pTable + 0x104);
            int nSum = *reinterpret_cast<unsigned short*>(pBase + (nIdx + 0x3D) * 8) + *reinterpret_cast<unsigned short*>(pBase + nIdx * 8 + 0x1EA);
            float fScale = (float)nSum * g_f8206FF7C;
            if (fScale > g_f82071F00)
                fScale = g_f82071F00;
            return *reinterpret_cast<float*>(pThis + 0x180) * fScale;
        }
    }
    return *reinterpret_cast<float*>(pThis + 0x180);
}

// retail 821A2080 - PROVISIONAL name: when the vehicle's current entry has flag 0x100 and the target's +0x114 state is not 1, runs 821A28D8.
void cDriveToAgent_CheckEntryFlag_821A2080(char* pThis)
{
    char* pVeh = *reinterpret_cast<char**>(pThis + 0x80);
    char* pObj = pVeh ? pVeh - 0x20 : 0;
    char* pRes = ((char*(*)(void*))(*reinterpret_cast<void***>(pObj))[0x458 / 4])(pObj);
    char* pEnt = *reinterpret_cast<char**>(pRes + 4);
    if (!pEnt)
        return;
    char* pDef = *reinterpret_cast<char**>(pEnt + 8);
    unsigned int nIdx = *reinterpret_cast<unsigned short*>(pEnt + 4);
    int* pBegin = *reinterpret_cast<int**>(pDef + 0x1C);
    if (!pBegin)
        return;
    int* pEnd = *reinterpret_cast<int**>(pDef + 0x20);
    if (nIdx >= (unsigned int)(pEnd - pBegin))
        return;
    char* pItem = reinterpret_cast<char*>(pBegin[nIdx]);
    if (!pItem || !(*reinterpret_cast<unsigned int*>(pItem + 4) & 0x100))
        return;
    char* pState = *reinterpret_cast<char**>(*reinterpret_cast<char**>(pThis + 0x98) + 0x114);
    if (pState && *reinterpret_cast<unsigned int*>(pState + 0x64) != 1)
        sub_821A28D8(pThis);
}

extern void sub_821B6D28(void* pObj); // retail 821B6D28, declared only
extern void sub_821B6A78(void* pObj); // retail 821B6A78 (destructor), declared only

// retail 821AA8C0 - PROVISIONAL name: delete the three sub-objects at +0x84..+0x8C and the block at +0x90
void sub_821AA8C0(char* pThis)
{
    typedef void (*tDelete)(void*, int);
    sub_821B6D28(*(void**)(pThis + 0x90));
    for (int i = 0x84; i <= 0x8C; i += 4)
    {
        void*& pSub = *(void**)(pThis + i);
        if (pSub != 0)
        {
            (*(tDelete**)pSub)[0](pSub, 1);
            pSub = 0;
        }
    }
    void*& pBlock = *(void**)(pThis + 0x90);
    if (pBlock != 0)
    {
        sub_821B6A78(pBlock);
        Fun_Runtime::cMemoryBlock block(pBlock, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
        pBlock = 0;
    }
}
extern void sub_8253EFC8(void* pList);   // std::list<...>::clear
extern void sub_8253EFC8(void* pList);              // retail 8253EFC8 (std::list<...>::clear), declared only
extern char Vtbl_8207B734[], Vtbl_820E5958[];

// retail 821A2C20 - PROVISIONAL name: unlink the 99 event handlers (0x50 bytes each, from +0x70) and free the +0x60 list
void sub_821A2C20(void* p)
{
    char* pThis = (char*)p;
    char* pEntry = pThis + 0x1F60;
    for (int i = 0x62; i >= 0; --i)
    {
        pEntry -= 0x50;
        *(char**)pEntry = Vtbl_8207B734;
        if (*(void**)(pEntry + 0xC) != 0)
        {
            *(void**)(*(char**)(pEntry + 8) + 4) = *(void**)(pEntry + 4);
            *(void**)(*(char**)(pEntry + 4) + 8) = *(void**)(pEntry + 8);
        }
        *(char**)pEntry = Vtbl_820E5958;
    }
    char* pList = pThis + 0x60;
    sub_8253EFC8(pList);
    void*& pHead = *(void**)(pList + 4);
    if (pHead != 0)
    {
        Fun_Runtime::cMemoryBlock block(pHead, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pHead = 0;
}
extern void sub_821A28D8(char* pThis);

// retail 821A2B98 - PROVISIONAL name: cDriveToAgent destructor body (frees the 0x1FB0 state block at +0x1C0).
void AI_cDriveToAgent_Destruct_821A2B98(char* pThis)
{
    sub_821AA8C0(pThis);
    char* pBlk = *(char**)(pThis + 0x1C0);
    if (pBlk)
    {
        sub_8253EFC8(pBlk + 0x1F70);
        if (*(void**)(pBlk + 0x1F74))
        {
            Fun_Runtime::cMemoryBlock block(*(void**)(pBlk + 0x1F74), Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
        *(int*)(pBlk + 0x1F74) = 0;
        sub_821A2C20(pBlk + 0x10);
        Fun_Runtime::cMemoryBlock block2(pBlk, Fun_Runtime::eMemCtorType_New);
        block2.Deallocate();
        *(int*)(pThis + 0x1C0) = 0;
    }
    sub_821A28D8(pThis);
}

// retail 821A1900 (no .pdata): RetName virtual of cDriveToAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cDriveToAgent_RetName_821A1900(void* pThis)
{
    return "DriveToAgent";
}

// retail 821A2158. PROVISIONAL name: set the driven vehicle's mode at +0x8DC from the +0xC0 bit 7 flag
void cDriveToAgent_ApplyVehicleMode_821A2158(char* pThis)
{
    char* pDriver = *(char**)(pThis + 0x80);
    bool bFlag = (*(unsigned int*)(pThis + 0xC0) >> 7) & 1;
    pDriver = pDriver != 0 ? pDriver - 0x20 : 0;
    char* pVehicle = *(char**)(pDriver + 0x850);
    pVehicle = pVehicle != 0 ? pVehicle - 0x20 : 0;
    if (bFlag) {
        if (*(int*)(pVehicle + 0x8DC) != 2) {
            *(int*)(pVehicle + 0x8E0) = 2;
            *(int*)(pVehicle + 0x8DC) = 2;
            return;
        }
        *(int*)(pVehicle + 0x8DC) = 2;
    } else {
        if (*(int*)(pVehicle + 0x8DC) != 3) {
            *(int*)(pVehicle + 0x8E0) = 1;
            *(int*)(pVehicle + 0x78C) = -1;
            *(pVehicle + 0x7A8) = 0;
        }
        *(int*)(pVehicle + 0x8DC) = 3;
    }
}
