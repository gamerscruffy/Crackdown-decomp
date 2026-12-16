// Destructor bodies (no deleting flag) called by the scalar deleting destructors in DeletingDestructors.cpp
// (PROVISIONAL grouping). Bodies, vtables and callees keep their retail addresses.
#include "fundamental/Memory.h"
#include "savegame/cSaveGame.h"

extern char Vtbl_820D3298[]; // retail 820D3298
extern char Vtbl_820D3270[]; // retail 820D3270
extern char Vtbl_820E6A88[]; // retail 820E6A88
extern void sub_82581CA8(void* pThis); // retail 82581CA8
extern void sub_82609EB0(void* pThis); // retail 82609EB0

// retail 82581BF0: destroys the 0x10F-element array of 0x48-byte entries back to front.
void Dtor_82581BF0(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    unsigned* pElem = pThis + 0x1311;
    pThis[0] = (unsigned)Vtbl_820D3298;
    for (int nIndex = 0x10E; nIndex >= 0; nIndex--)
    {
        pElem -= 0x12;
        sub_82581CA8(pElem);
    }
    pThis[0] = (unsigned)Vtbl_820D3270;
}

// retail 82609E50: three embedded members, then the secondary-base vtable at +8.
void Dtor_82609E50(void* pObj)
{
    char* pThis = (char*)pObj;
    sub_82609EB0(pThis + 0x5C);
    sub_82609EB0(pThis + 0x34);
    sub_82609EB0(pThis + 0xC);
    char* pBase = (pThis != 0) ? pThis + 8 : (char*)0;
    *(char**)pBase = Vtbl_820E6A88;
}

// XUI observer-binding destructors (retail 82690EE0, 8268DDF0, 8268C808): unregister from the owner's observer set when bound.
extern char Vtbl_820E6930[]; // retail 820E6930
extern char Vtbl_820E6948[]; // retail 820E6948
extern char Vtbl_820E6260[]; // retail 820E6260
extern char Vtbl_820E58C0[]; // retail 820E58C0
extern char S_82697D80[];
extern void Fn_82699720(unsigned a, char* b, void* c); // retail 82699720

void Dtor_82690EE0(void* pObj)
{
    char* pThis = (char*)pObj;
    *(char**)pThis = Vtbl_820E6930;
    if (*(char*)(pThis + 8) != 0)
    {
        Fn_82699720(*(unsigned*)(pThis + 4) + 0x5C, pThis, S_82697D80);
        *(char*)(pThis + 8) = 0;
    }
    *(char**)pThis = Vtbl_820E6948;
}

void Dtor_8268DDF0(void* pObj)
{
    char* pThis = (char*)pObj;
    *(char**)pThis = Vtbl_820E6260;
    if (*(char*)(pThis + 8) != 0)
    {
        Fn_82699720(*(unsigned*)(pThis + 4) + 0x5C, pThis, S_82697D80);
        *(char*)(pThis + 8) = 0;
    }
    *(char**)pThis = Vtbl_820E6948;
}

void Dtor_8268C808(void* pObj)
{
    char* pThis = (char*)pObj;
    *(char**)pThis = Vtbl_820E58C0;
    if (*(char*)(pThis + 8) != 0)
    {
        Fn_82699720(*(unsigned*)(pThis + 4) + 0x5C, pThis, S_82697D80);
        *(char*)(pThis + 8) = 0;
    }
    *(char**)pThis = Vtbl_820E6948;
}

// retail 82630B00 and 8264F220: XUI scene destructors that decrement the live-scene counter at 82DE44A8.
extern char Vtbl_820E68E4[]; // retail 820E68E4
extern char Vtbl_820E61E8[]; // retail 820E61E8
extern char Vtbl_820E6360[]; // retail 820E6360
extern char Vtbl_820E681C[]; // retail 820E681C
int g_nLiveScenes_82DE44A8 = 0; // retail 82DE44A8 (count of live XUI scenes)
extern void* g_pHelicamBlocker; // retail 82DE3EA8
extern void VectorTidy_8267E1E0(void* pThis); // retail 8267E1E0
extern void sub_8264F1C8(); // retail 8264F1C8
extern void sub_82695300(void* pThis); // retail 82695300

void Dtor_82630B00(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    pThis[0] = (unsigned)Vtbl_820E68E4;
    char* pBlocker = (char*)g_pHelicamBlocker;
    if (pBlocker != 0)
    {
        pBlocker[0xB9] = 1;
        pBlocker[0x1C] = 1;
    }
    VectorTidy_8267E1E0(pThis + 4);
    pThis[0] = (unsigned)Vtbl_820E61E8;
    g_nLiveScenes_82DE44A8 = g_nLiveScenes_82DE44A8 - 1;
}

void Dtor_8264F220(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    pThis[0] = (unsigned)Vtbl_820E6360;
    if (*(char*)(pThis + 4) != 0)
        sub_8264F1C8();
    pThis[2] = (unsigned)Vtbl_820E681C;
    sub_82695300(pThis + 2);
    pThis[0] = (unsigned)Vtbl_820E61E8;
    g_nLiveScenes_82DE44A8 = g_nLiveScenes_82DE44A8 - 1;
}

// Destructors that clear an embedded list and free the owned buffer (retail 82137888, 821CA788, 821CD0D8, 821BF3C0,
// 82439D68, 8245E770).
extern char Vtbl_82074DA4[]; // retail 82074DA4
extern char Vtbl_8207F8B0[]; // retail 8207F8B0
extern char Vtbl_8207F8C0[]; // retail 8207F8C0
extern char Vtbl_8207F864[]; // retail 8207F864
extern char Vtbl_8207F7F8[]; // retail 8207F7F8
extern char Vtbl_820ACB34[]; // retail 820ACB34
extern char Vtbl_820AD3EC[]; // retail 820AD3EC
extern void sub_821398F8(void* pList); // retail 821398F8 (std::list::clear)
extern void sub_8253EFC8(void* pThis); // retail 8253EFC8
extern void sub_821CB420(void* pThis); // retail 821CB420
extern void sub_8213BFF8(void* pStr, int, int); // retail 8213BFF8 (std::wstring::_Tidy)
int g_pBuffer_82D98EF8 = 0; // retail 82D98EF8
int g_n_82DE3E94 = 0; // retail 82DE3E94

void Dtor_82137888(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    pThis[0] = (unsigned)Vtbl_82074DA4;
    sub_821398F8(pThis + 1);
    if (pThis[2] != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)pThis[2], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pThis[2] = 0;
}

void Dtor_821CA788(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    pThis[0] = (unsigned)Vtbl_8207F8B0;
    sub_821398F8(pThis + 9);
    if (pThis[10] != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)pThis[10], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pThis[10] = 0;
    sub_821CB420(pThis);
}

void Dtor_821CD0D8(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    pThis[0] = (unsigned)Vtbl_8207F8C0;
    sub_821398F8(pThis + 9);
    if (pThis[10] != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)pThis[10], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pThis[10] = 0;
    sub_821CB420(pThis);
}

void Dtor_821BF3C0(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    pThis[0] = (unsigned)Vtbl_8207F864;
    sub_8253EFC8(pThis + 3);
    if (pThis[4] != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)pThis[4], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pThis[4] = 0;
    pThis[0] = (unsigned)Vtbl_8207F7F8;
}

void Dtor_82439D68(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    pThis[0] = (unsigned)Vtbl_820ACB34;
    if (pThis[0xC] != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)pThis[0xC], Fun_Runtime::eMemCtorType_ArrayNew);
        block.Deallocate();
        pThis[0xC] = 0;
    }
    sub_8213BFF8(pThis + 4, 1, 0);
}

void Dtor_8245E770(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    int nBuffer = g_pBuffer_82D98EF8;
    pThis[0] = (unsigned)Vtbl_820AD3EC;
    if (nBuffer != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)nBuffer, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        g_pBuffer_82D98EF8 = 0;
    }
    g_n_82DE3E94 = 0;
}

// retail 824ED550: unregisters the object's two player chunks (type 0xB) from the save game and clears the registered flag.
extern char Vtbl_820B3780[]; // retail 820B3780
SaveGame::cSaveGame* g_pSaveGame = 0; // retail 82DE3FB4 (PROVISIONAL name)
int g_bSaveChunkRegistered_82DE3F2C = 0; // retail 82DE3F2C

void Dtor_824ED550(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    pThis[0] = (unsigned)Vtbl_820B3780;
    SaveGame::cSaveGame* pSave = g_pSaveGame;
    if (pSave != 0)
    {
        pSave->Unregister(0xB, (SaveGame::cPlayerLoadSaveObject*)pThis, 0);
        g_pSaveGame->Unregister(0xB, (SaveGame::cPlayerLoadSaveObject*)pThis, 1);
        g_bSaveChunkRegistered_82DE3F2C = 0;
    }
}

// PROVISIONAL: D3D resource holder destructors (4 pairs of D3D resources released at +0x128..+0x13C)
extern char Vtbl_820D9648[]; // retail 820D9648
extern char Vtbl_820D9678[]; // retail 820D9678
extern char Vtbl_820D845C[]; // retail 820D845C
extern void D3DResource_Release(void* pResource); // retail D3DResource_Release
extern void StaticCall_8293F830(void* p); // retail 8293F830
extern void* g_pResourceHolder_82DE42EC; // retail 82DE42EC
extern void* g_pResourceHolder_82DE42F0; // retail 82DE42F0

void Dtor_825BF3B0(void* pObj)
{
    char* p = (char*)pObj;
    *(char**)p = Vtbl_820D9648;
    g_pResourceHolder_82DE42EC = 0;
    char* pCur = p + 0x138;
    unsigned n = 4;
    do {
        void* a = *(void**)(pCur - 0x10);
        if (a) D3DResource_Release(a);
        void* b = *(void**)pCur;
        if (b) D3DResource_Release(b);
        n--;
        pCur += 4;
    } while (n != 0);
    *(char**)p = Vtbl_820D845C;
    StaticCall_8293F830(*(void**)(p + 0x2C));
}

void Dtor_825BF720(void* pObj)
{
    char* p = (char*)pObj;
    *(char**)p = Vtbl_820D9678;
    g_pResourceHolder_82DE42F0 = 0;
    char* pCur = p + 0x138;
    unsigned n = 4;
    do {
        void* a = *(void**)(pCur - 0x10);
        if (a) D3DResource_Release(a);
        void* b = *(void**)pCur;
        if (b) D3DResource_Release(b);
        n--;
        pCur += 4;
    } while (n != 0);
    *(char**)p = Vtbl_820D845C;
    StaticCall_8293F830(*(void**)(p + 0x2C));
}

// PROVISIONAL: XACT engine-style destructor (82741950), reference-counted shared state
extern char Vtbl_82002458[]; // retail 82002458
extern char Vtbl_82002434[]; // retail 82002434
extern char Vtbl_82002250[]; // retail 82002250
extern int g_nRefCount_82D02774; // retail 82D02774
extern void FreeArray_823817B8(void* p); // retail 823817B8 (operator delete[])

void Dtor_82741950(void* pObj)
{
    char* p = (char*)pObj;
    *(char**)p = Vtbl_82002458;
    int nRefs = g_nRefCount_82D02774 - 1;
    g_nRefCount_82D02774 = nRefs;
    if (nRefs != 0)
        *(char*)(p + 0x10) = 1;
    *(char**)p = Vtbl_82002434;
    if (*(char*)(p + 0x10) == 0) {
        FreeArray_823817B8(*(void**)(p + 8));
        FreeArray_823817B8(*(void**)(p + 0xC));
    }
    *(char**)p = Vtbl_82002250;
}

// PROVISIONAL: XUI scene-resource object destructor (82621080)
extern char Vtbl_820E6DB4[]; // retail 820E6DB4
extern int* sub_82692580(); // retail 82692580 (XUIFE singleton accessor)
extern void XuiResourceClose(void* p); // retail XuiResourceClose

void Dtor_82621080(void* pObj)
{
    *(char**)pObj = Vtbl_820E6DB4;
    int* pSingleton = sub_82692580();
    (*(void (**)())(*pSingleton))();
    void* hRes = *(void**)((char*)pObj + 0x24);
    if (hRes != 0)
        XuiResourceClose(hRes);
    (*(void (**)(int*))(*pSingleton + 0xC))(pSingleton);
    sub_8213BFF8((char*)pObj + 8, 1, 0);
}

// PROVISIONAL: 82468AA8 / 82271DD8 / 821E9D08 - owners of a heap block released through cMemoryBlock
extern char Vtbl_820AE008[]; // retail 820AE008
extern char Vtbl_820AE078[]; // retail 820AE078
extern char Vtbl_820AE07C[]; // retail 820AE07C
extern int g_n_82DE3EA4; // retail 82DE3EA4
void Dtor_82463018(void* pObj); // retail 82463018

void Dtor_82468AA8(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820AE008;
    *(char**)&pThis[0x1F] = Vtbl_820AE078;
    *(char**)&pThis[0x21] = Vtbl_820AE07C;
    if (pThis[0xD4] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[0xD4], Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        pThis[0xD4] = 0;
    }
    g_n_82DE3EA4 = 0;
    Dtor_82463018(pObj);
}

extern char Vtbl_82087928[]; // retail 82087928
extern char Vtbl_8208796C[]; // retail 8208796C
extern char Vtbl_82087984[]; // retail 82087984
extern char Vtbl_8208799C[]; // retail 8208799C
extern void sub_8226F5A8(void* pThis); // retail 8226F5A8

void Dtor_82271DD8(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_82087928;
    *(char**)&pThis[6] = Vtbl_8208796C;
    *(char**)&pThis[8] = Vtbl_82087984;
    *(char**)&pThis[0xD] = Vtbl_8208799C;
    if (pThis[0x39] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[0x39], Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        pThis[0x39] = 0;
    }
    sub_8226F5A8(pObj);
}

extern char Vtbl_82081004[]; // retail 82081004
extern int LinearHelper_821FF1D0(int); // retail 821FF1D0

void Dtor_821E9D08(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    char* pOwned = (char*)pThis[4];
    *(char**)&pThis[0] = Vtbl_82081004;
    if (pOwned != 0) {
        LinearHelper_821FF1D0((int)(pOwned + 0x50));
        LinearHelper_821FF1D0((int)(pOwned + 0x40));
        sub_8213BFF8(pOwned + 0x18, 1, 0);
        Fun_Runtime::cMemoryBlock block(pOwned, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        pThis[4] = 0;
    }
}

// PROVISIONAL: 82561A68 - two list members, each with an owned block
extern char Vtbl_820C90CC[]; // retail 820C90CC
extern void sub_82561F40(void* pThis); // retail 82561F40

void Dtor_82561A68(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820C90CC;
    sub_82561F40(pObj);
    sub_8253EFC8(pThis + 6);
    if (pThis[7] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[7], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pThis[7] = 0;
    sub_8253EFC8(pThis + 3);
    if (pThis[4] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[4], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pThis[4] = 0;
}

// PROVISIONAL: 824592B0 - releases a reference-counted object at +4
extern char Vtbl_820ACBB8[]; // retail 820ACBB8

void Dtor_824592B0(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820ACBB8;
    int pRef = (int)pThis[1];
    if (pRef != 0) {
        *(int*)(pRef + 4) = *(int*)(pRef + 4) - 1;
        unsigned* pObjRef = (unsigned*)pThis[1];
        if (pObjRef[1] == 0) {
            if (pObjRef != 0) {
                (*(void (**)(unsigned*, int))*(unsigned*)pObjRef)(pObjRef, 1);
                pThis[1] = 0;
            }
            pThis[1] = 0;
        }
    }
}

// PROVISIONAL: 8264F4D8
extern char Vtbl_820E6358[]; // retail 820E6358
extern void sub_8269BA10(void* p); // retail 8269BA10

void Dtor_8264F4D8(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820E6358;
    if (pThis[10] != 0) {
        char* pSub = (pThis[2] != 0) ? (char*)pThis[2] + 4 : (char*)0;
        sub_8269BA10(pSub);
        pThis[10] = 0;
    }
    sub_8213BFF8(pThis + 3, 1, 0);
    *(char**)&pThis[0] = Vtbl_820E61E8;
    g_nLiveScenes_82DE44A8 = g_nLiveScenes_82DE44A8 - 1;
}

// PROVISIONAL: 82195B98 - script host owner, two owned objects deleted through vtable slot 0
extern char Vtbl_8207E4F8[]; // retail 8207E4F8
void Dtor_82190328(void* pObj); // retail 82190328

void Dtor_82195B98(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    unsigned* pOwned = (unsigned*)pThis[0x4D];
    *(char**)&pThis[0] = Vtbl_8207E4F8;
    if (pOwned != 0) {
        (*(void (**)(unsigned*, int))*(unsigned*)pOwned)(pOwned, 1);
        pThis[0x4D] = 0;
    }
    pOwned = (unsigned*)pThis[0x4E];
    if (pOwned != 0) {
        (*(void (**)(unsigned*, int))*(unsigned*)pOwned)(pOwned, 1);
        pThis[0x4E] = 0;
    }
    Dtor_82190328(pObj);
}

// PROVISIONAL: 8231F460 - base-chain destructor with a freed block at +0x10
extern char Vtbl_8208E10C[]; // retail 8208E10C
extern char Vtbl_8208E11C[]; // retail 8208E11C
extern char Vtbl_820E5958[]; // retail 820E5958
extern char Vtbl_820A1B44[]; // retail 820A1B44

struct sBlockVector_8231F460 // PROVISIONAL embedded cVector-like member (ptr/end/cap at +4/+8/+0xC)
{
    unsigned m_Unknown0;
    void* m_pData;
    void* m_pEnd;
    void* m_pCap;
    void Clear()
    {
        if (m_pData != 0) {
            Fun_Runtime::cMemoryBlock block(m_pData, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
        m_pData = 0;
        m_pEnd = 0;
        m_pCap = 0;
    }
};

void Dtor_8231F460(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_8208E10C;
    *(char**)&pThis[1] = Vtbl_8208E11C;
    ((sBlockVector_8231F460*)((char*)pObj + 0xC))->Clear();
    *(char**)&pThis[1] = Vtbl_820E5958;
    *(char**)&pThis[0] = Vtbl_820A1B44;
}

// PROVISIONAL: 824450F0 - achievement read queue-style destructor, owns a block and three strings
extern char Vtbl_820ACBF8[]; // retail 820ACBF8

void Dtor_824450F0(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820ACBF8;
    if (pThis[0x1C] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[0x1C], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        pThis[0x1C] = 0;
    }
    sub_8213BFF8(pThis + 0x12, 1, 0);
    sub_8213BFF8(pThis + 10, 1, 0);
    sub_8213BFF8(pThis + 3, 1, 0);
    *(char**)&pThis[0] = Vtbl_820E5958;
}

// PROVISIONAL: 825AFE48 - cNonGameBase-derived object owning a block at +0x110
extern char Vtbl_820D8490[]; // retail 820D8490
extern char Vtbl_820D8594[]; // retail 820D8594
extern char Vtbl_820D85AC[]; // retail 820D85AC
extern char Vtbl_820D85C4[]; // retail 820D85C4
extern char Vtbl_820D85CC[]; // retail 820D85CC
extern int g_n_82DE4224; // retail 82DE4224
extern void sub_82398E60(void* pThis); // retail 82398E60 (cNonGameBase::~cNonGameBase)

void Dtor_825AFE48(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820D8490;
    *(char**)&pThis[6] = Vtbl_820D8594;
    *(char**)&pThis[8] = Vtbl_820D85AC;
    *(char**)&pThis[0xD] = Vtbl_820D85C4;
    *(char**)&pThis[0x10] = Vtbl_820D85CC;
    g_n_82DE4224 = 0;
    if (pThis[0x44] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[0x44], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pThis[0x44] = 0;
    pThis[0x45] = 0;
    pThis[0x46] = 0;
    sub_82398E60(pObj);
}

// PROVISIONAL: 82136558 - object owning three heap blocks
extern char Vtbl_82074F28[]; // retail 82074F28

void Dtor_82136558(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_82074F28;
    if (pThis[1] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[1], Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        pThis[1] = 0;
    }
    if (pThis[2] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[2], Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        pThis[2] = 0;
    }
    if (pThis[4] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[4], Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        pThis[4] = 0;
    }
}

// PROVISIONAL: 823DC5C8 - HUD container owning five child elements
extern char Vtbl_820A8014[]; // retail 820A8014
extern char Vtbl_820A7B4C[]; // retail 820A7B4C
extern int g_n_82DE281C; // retail 82DE281C

void Dtor_823DC5C8(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    unsigned* pCur = pThis + 10;
    int n = 5;
    *(char**)&pThis[0] = Vtbl_820A8014;
    g_n_82DE281C = 0;
    do {
        unsigned* pChild = (unsigned*)*pCur;
        if (pChild != 0) {
            (*(void (**)(unsigned*, int))*(unsigned*)pChild)(pChild, 1);
            *pCur = 0;
        }
        n--;
        pCur++;
    } while (n != 0);
    *(char**)&pThis[0] = Vtbl_820A7B4C;
    ((sBlockVector_8231F460*)((char*)pObj + 0x18))->Clear();
}

// PROVISIONAL: 825E97C0 - pooled-allocation owner (returns its pooled bytes to the manager at 82D9D8F0)
extern char Vtbl_820DA42C[]; // retail 820DA42C
extern char Vtbl_820D9E08[]; // retail 820D9E08
extern void* g_p82D9D8F0; // retail 82D9D8F0 PROVISIONAL name
extern void sub_825E49D0(void* pManager, unsigned nHandle); // retail 825E49D0

void Dtor_825E97C0(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820DA42C;
    if (pThis[0x23] != 0) {
        char* pManager = (char*)g_p82D9D8F0;
        *(unsigned*)(pManager + 0x11C) = *(unsigned*)(pManager + 0x11C) - pThis[0x26];
        sub_825E49D0(pManager, pThis[0x25]);
        if (pThis[0x23] != 0) {
            Fun_Runtime::cMemoryBlock block((void*)pThis[0x23], Fun_Runtime::eMemCtorType_New);
            block.Deallocate();
            pThis[0x23] = 0;
        }
        if (pThis[0x24] != 0) {
            Fun_Runtime::cMemoryBlock block((void*)pThis[0x24], Fun_Runtime::eMemCtorType_New);
            block.Deallocate();
            pThis[0x24] = 0;
        }
    }
    *(char**)&pThis[0] = Vtbl_820D9E08;
}

// PROVISIONAL: 823C9238 - script-host-derived HUD object with an owned child at +0xE8 and three strings
extern char Vtbl_820A5114[]; // retail 820A5114
extern char Vtbl_820A512C[]; // retail 820A512C
extern char Vtbl_820A5134[]; // retail 820A5134
extern void sub_823C9148(void* p); // retail 823C9148
extern void sub_823C90D8(void* p); // retail 823C90D8
extern void sub_8213B6D8(void* pStr, int, int); // retail 8213B6D8 (std::string::_Tidy)
extern int LinearHelper_8255CF80(int); // retail 8255CF80

void Dtor_823C9238(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    unsigned* pOwned = (unsigned*)pThis[0x3A];
    *(char**)&pThis[0] = Vtbl_820A5114;
    *(char**)&pThis[5] = Vtbl_820A512C;
    *(char**)&pThis[7] = Vtbl_820A5134;
    if (pOwned != 0) {
        (*(void (**)(unsigned*, int))*(unsigned*)pOwned)(pOwned, 1);
        pThis[0x3A] = 0;
    }
    sub_823C9148(pThis + 0x3D4);
    sub_823C90D8(pThis + 0x52);
    *(char**)&pThis[0x3C] = Vtbl_820E5958;
    sub_8213BFF8(pThis + 0x2A, 1, 0);
    sub_8213BFF8(pThis + 0x23, 1, 0);
    sub_8213B6D8(pThis + 0x1A, 1, 0);
    LinearHelper_8255CF80((int)pObj);
}

// PROVISIONAL: 82712280 - object owning two blocks that unlinks itself from a global doubly linked list
extern char Vtbl_820EC56C[]; // retail 820EC56C
extern unsigned g_pListHead_82DE4FA0; // retail 82DE4FA0

void Dtor_82712280(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    pThis[5] = 0;
    *(char**)&pThis[0] = Vtbl_820EC56C;
    if (pThis[3] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[3], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        pThis[3] = 0;
    }
    if (pThis[4] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[4], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        pThis[4] = 0;
    }
    unsigned nNext = pThis[1];
    if (pThis[2] == 0) {
        g_pListHead_82DE4FA0 = nNext;
        if (nNext != 0)
            *(unsigned*)(nNext + 8) = 0;
    } else {
        *(unsigned*)(pThis[2] + 4) = nNext;
        if (nNext != 0)
            *(unsigned*)(nNext + 8) = pThis[2];
    }
}

// PROVISIONAL: 82463018 - base destructor of the 82468AA8 family
extern char Vtbl_820ADF00[]; // retail 820ADF00
extern char Vtbl_820ADF70[]; // retail 820ADF70
extern char Vtbl_820ADF74[]; // retail 820ADF74
extern char Vtbl_820ADFF8[]; // retail 820ADFF8
extern char Vtbl_820ADEDC[]; // retail 820ADEDC
extern void sub_8246D8F8(void* p); // retail 8246D8F8
extern void sub_8246E7C8(void* p); // retail 8246E7C8
extern void sub_8234E560(void* p); // retail 8234E560

void Dtor_82463018(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820ADF00;
    *(char**)&pThis[0x1F] = Vtbl_820ADF70;
    *(char**)&pThis[0x21] = Vtbl_820ADF74;
    ((sBlockVector_8231F460*)((char*)pObj + 0x300))->Clear();
    sub_8246D8F8(pThis + 0xAD);
    sub_8246D8F8(pThis + 0xA8);
    unsigned* pSub = pThis + 0x30;
    *(char**)pSub = Vtbl_820ADFF8;
    sub_8246E7C8(pSub);
    sub_8234E560(pSub);
    *(char**)&pThis[0x21] = Vtbl_820A1B44;
    *(char**)&pThis[0x1F] = Vtbl_820E5958;
    *(char**)&pThis[0] = Vtbl_820ADEDC;
}

// PROVISIONAL: 8252AE50 - cProp-derived object; unlinks from the dangerous-object chain (cProp.cpp m_pDangerousObject)
extern char Vtbl_820C2BA0[]; // retail 820C2BA0
extern char Vtbl_820C3018[]; // retail 820C3018
extern char Vtbl_820C3030[]; // retail 820C3030
extern char Vtbl_820C3048[]; // retail 820C3048
extern char Vtbl_820C3050[]; // retail 820C3050
extern char Vtbl_820C3068[]; // retail 820C3068
extern char Vtbl_820C3074[]; // retail 820C3074
extern char Vtbl_820C30A8[]; // retail 820C30A8
extern char Vtbl_820C35FC[]; // retail 820C35FC
extern char Vtbl_820C5FFC[]; // retail 820C5FFC
extern char Vtbl_820BE9DC[]; // retail 820BE9DC
extern unsigned g_pFirstDangerous_82DE3F84; // retail 82DE3F84
extern void sub_825171E0(void* pThis); // retail 825171E0

void Dtor_8252AE50(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820C2BA0;
    *(char**)&pThis[6] = Vtbl_820C3018;
    *(char**)&pThis[8] = Vtbl_820C3030;
    *(char**)&pThis[0xD] = Vtbl_820C3048;
    *(char**)&pThis[0x10] = Vtbl_820C3050;
    *(char**)&pThis[0x68] = Vtbl_820C3068;
    *(char**)&pThis[0xB4] = Vtbl_820C3074;
    *(char**)&pThis[0xC5] = Vtbl_820C30A8;
    *(char**)&pThis[0x120] = Vtbl_820C35FC;
    *(char**)&pThis[0x121] = Vtbl_820C5FFC;
    *(char**)&pThis[0x123] = Vtbl_820BE9DC;
    if (pThis[0x217] != 0)
        *(unsigned*)(pThis[0x217] + 0x860) = pThis[0x218];
    if (pThis[0x218] != 0) {
        *(unsigned*)(pThis[0x218] + 0x85C) = pThis[0x217];
        sub_825171E0(pObj);
        return;
    }
    if ((unsigned)pObj == g_pFirstDangerous_82DE3F84)
        g_pFirstDangerous_82DE3F84 = pThis[0x217];
    sub_825171E0(pObj);
}

// PROVISIONAL: 8251E270 - cProp-derived object (live-count decrement, danger-chain node unlink)
extern char Vtbl_820BEA30[]; // retail 820BEA30
extern char Vtbl_820BEEA8[]; // retail 820BEEA8
extern char Vtbl_820BEEC0[]; // retail 820BEEC0
extern char Vtbl_820BEED8[]; // retail 820BEED8
extern char Vtbl_820BEEE0[]; // retail 820BEEE0
extern char Vtbl_820BEEF8[]; // retail 820BEEF8
extern char Vtbl_820BEF04[]; // retail 820BEF04
extern char Vtbl_820BEF38[]; // retail 820BEF38
extern char Vtbl_8207B734[]; // retail 8207B734
extern char Vtbl_820E5958[]; // retail 820E5958
extern int g_nLive_82DE3F58; // retail 82DE3F58

void Dtor_8251E270(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820BEA30;
    *(char**)&pThis[6] = Vtbl_820BEEA8;
    *(char**)&pThis[8] = Vtbl_820BEEC0;
    *(char**)&pThis[0xD] = Vtbl_820BEED8;
    *(char**)&pThis[0x10] = Vtbl_820BEEE0;
    *(char**)&pThis[0x68] = Vtbl_820BEEF8;
    g_nLive_82DE3F58 = g_nLive_82DE3F58 - 1;
    *(char**)&pThis[0xB4] = Vtbl_820BEF04;
    *(char**)&pThis[0xC5] = Vtbl_820BEF38;
    *(char**)&pThis[0x120] = Vtbl_820C35FC;
    *(char**)&pThis[0x121] = Vtbl_820C5FFC;
    *(char**)&pThis[0x123] = Vtbl_820BE9DC;
    *(char**)&pThis[0x210] = Vtbl_8207B734;
    if (pThis[0x213] != 0) {
        *(unsigned*)(pThis[0x212] + 4) = pThis[0x211];
        *(unsigned*)(pThis[0x211] + 8) = pThis[0x212];
    }
    *(char**)&pThis[0x210] = Vtbl_820E5958;
    sub_825171E0(pObj);
}

// PROVISIONAL: 8253DAC8 - removes this from owner's pointer vector (+0x160..+0x164), then base dtor
extern char Vtbl_820C7058[]; // retail 820C7058
extern void Fn_82AB62C8(int d, int n);
extern void Dtor_82712280(void* pObj);

void Dtor_8253DAC8(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    unsigned pOwner = pThis[0x18];
    *(char**)&pThis[0] = Vtbl_820C7058;
    if (pOwner != 0) {
        unsigned* pIt = *(unsigned**)(pOwner + 0x160);
        unsigned* pEnd = *(unsigned**)(pOwner + 0x164);
        bool bEq = (pEnd == pIt);
        bool bNe = (bEq == 0);
        while (bNe && (void*)*pIt != pObj) {
            pIt++;
            bEq = (pEnd == pIt);
            bNe = (bEq == 0);
        }
        if (*(unsigned**)(pOwner + 0x164) != pIt) {
            int n = (int)((char*)*(unsigned**)(pOwner + 0x164) - (char*)(pIt + 1)) >> 2;
            if (0 < n)
                Fn_82AB62C8((int)pIt, n << 2);
            *(int*)(pOwner + 0x164) = *(int*)(pOwner + 0x164) - 4;
        }
    }
    Dtor_82712280(pObj);
}

// PROVISIONAL: 82429BF8 - cUpdate-derived object owning three memory blocks; unregisters from update manager
extern char Vtbl_820ACB58[]; // retail 820ACB58
extern char Vtbl_820ACB60[]; // retail 820ACB60
extern char Vtbl_820ACE50[]; // retail 820ACE50
extern char Vtbl_820AC9CC[]; // retail 820AC9CC
extern int LinearHelper_8245B938(int);
extern int LinearHelper_82458778_a0();
extern int LinearHelper_8243C460(int, int);
extern void sub_8244EBE0(void* p); // retail 8244EBE0

void Dtor_82429BF8(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820ACB58;
    *(char**)&pThis[1] = Vtbl_820ACB60;
    if (pThis[0xE] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[0xE], Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        pThis[0xE] = 0;
    }
    if (pThis[0xF] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[0xF], Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        pThis[0xF] = 0;
    }
    if (pThis[0x10] != 0) {
        Fun_Runtime::cMemoryBlock block((void*)pThis[0x10], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    *(char**)&pThis[0xC] = Vtbl_820ACE50;
    LinearHelper_8245B938((int)(pThis + 0xC));
    sub_8244EBE0(pThis + 3);
    *(char**)&pThis[1] = Vtbl_820E5958;
    *(char**)&pThis[0] = Vtbl_820AC9CC;
    int v = LinearHelper_82458778_a0();
    LinearHelper_8243C460(v, (int)pObj);
}

// PROVISIONAL: 8242B120 - cUpdate-derived object owning a two-level memory block; unregisters from update manager
extern char Vtbl_820ACB70[]; // retail 820ACB70
extern char Vtbl_820ACB74[]; // retail 820ACB74
extern char Vtbl_820ACB50[]; // retail 820ACB50
extern int LinearHelper_8267E1E0(int);
extern int LinearHelper_8245B890();
extern int LinearHelper_8245B938_a0();
extern void sub_82448358(void* p); // retail 82448358

void Dtor_8242B120(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820ACB70;
    *(char**)&pThis[1] = Vtbl_820ACB74;
    if (pThis[0x19] != 0) {
        unsigned pInner = *(unsigned*)(pThis[0x19] + 8);
        if (pInner != 0) {
            Fun_Runtime::cMemoryBlock block((void*)pInner, Fun_Runtime::eMemCtorType_New);
            block.Deallocate();
            *(unsigned*)(pThis[0x19] + 8) = 0;
        }
        if (pThis[0x19] != 0) {
            Fun_Runtime::cMemoryBlock block((void*)pThis[0x19], Fun_Runtime::eMemCtorType_New);
            block.Deallocate();
            pThis[0x19] = 0;
        }
    }
    LinearHelper_8267E1E0((int)(pThis + 0x14));
    *(char**)&pThis[0xD] = Vtbl_820ACB50;
    LinearHelper_8245B890();
    *(char**)&pThis[0xA] = Vtbl_820ACE50;
    LinearHelper_8245B938_a0();
    sub_82448358(pThis + 3);
    *(char**)&pThis[1] = Vtbl_820AC9CC;
    int v = LinearHelper_82458778_a0();
    LinearHelper_8243C460(v, (int)(pThis + 1));
    *(char**)&pThis[0] = Vtbl_820E5958;
}

// PROVISIONAL: 82607990 - game object registered in a manager's pointer array (+0x900, end at +0x8F0); removes itself, then base dtor
extern char Vtbl_820DB9D8[]; // retail 820DB9D8
extern char Vtbl_820DBBAC[]; // retail 820DBBAC
extern char Vtbl_820DBBC4[]; // retail 820DBBC4
extern char Vtbl_820DBBDC[]; // retail 820DBBDC
extern char Vtbl_820DBBE4[]; // retail 820DBBE4
extern char Vtbl_820DBBFC[]; // retail 820DBBFC
extern unsigned g_pManager_82DE4498; // retail 82DE4498
extern void sub_82395F48(void* p); // retail 82395F48

void Dtor_82607990(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    *(char**)&pThis[0] = Vtbl_820DB9D8;
    unsigned pMgr = g_pManager_82DE4498;
    *(char**)&pThis[6] = Vtbl_820DBBAC;
    *(char**)&pThis[8] = Vtbl_820DBBC4;
    *(char**)&pThis[0xD] = Vtbl_820DBBDC;
    *(char**)&pThis[0x10] = Vtbl_820DBBE4;
    *(char**)&pThis[0x68] = Vtbl_820DBBFC;
    if (pMgr != 0) {
        unsigned* pEnd = *(unsigned**)(pMgr + 0x8F0);
        unsigned* pIt = (unsigned*)(pMgr + 0x900);
        if (pIt != pEnd) {
            do {
                if ((void*)*pIt == pObj)
                    break;
                pIt++;
            } while (pIt != pEnd);
            if (pIt != pEnd) {
                pEnd = *(unsigned**)(pMgr + 0x8F0);
                if (pIt == pEnd) {
                    *(unsigned**)(pMgr + 0x8F0) = pEnd - 1;
                } else {
                    int n = (int)((char*)pEnd - (char*)(pIt + 1)) >> 2;
                    if (0 < n)
                        Fn_82AB62C8((int)pIt, n * 4);
                    *(unsigned**)(pMgr + 0x8F0) = pIt + n;
                }
            }
        }
    }
    *(char**)&pThis[0x68] = Vtbl_820E5958;
    sub_82395F48(pObj);
}

// PROVISIONAL: 821B9EE8 - owns a child object (+0xDC) and six intrusive-list nodes (+0xCC, and 5 at +0xB0..)
extern char Vtbl_8207E9F0[]; // retail 8207E9F0
extern char Vtbl_8208E040[]; // retail 8208E040

void Dtor_821B9EE8(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    void** pChild = (void**)pThis[0x37];
    *(char**)&pThis[0] = Vtbl_8207E9F0;
    if (pChild != 0) {
        ((void* (*)(void*, unsigned))(*(void***)pChild)[0])(pChild, 1);
        pThis[0x37] = 0;
    }
    *(char**)&pThis[0x33] = Vtbl_8207B734;
    if (pThis[0x36] != 0) {
        *(unsigned*)(pThis[0x35] + 4) = pThis[0x34];
        *(unsigned*)(pThis[0x34] + 8) = pThis[0x35];
    }
    int n = 4;
    *(char**)&pThis[0x33] = Vtbl_820E5958;
    unsigned* pIt = pThis + 0x30;
    do {
        unsigned* pNode = pIt - 5;
        *(char**)pNode = Vtbl_8207B734;
        if (pIt[-2] != 0) {
            *(unsigned*)(pIt[-3] + 4) = pIt[-4];
            *(unsigned*)(pIt[-4] + 8) = pIt[-3];
        }
        n = n - 1;
        *(char**)pNode = Vtbl_820E5958;
        pIt = pNode;
    } while (-1 < n);
    *(char**)&pThis[0] = Vtbl_8208E040;
}
