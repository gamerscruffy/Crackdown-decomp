#include "fundamental/Memory.h"
// z:\rtw\depts\prog\libraries\shared\speedtree\cSpeedTree.cpp (part)
#include "cSpeedTree.h"

// retail 8254C568 (no .pdata, other module) PROVISIONAL name: the time step of the running tick (also declared in
// cGameObjectManager.cpp and cSkidMarks.cpp until its owner is known).
float RetFrameTime8254C568();

int LoadSpeedTrees();

Fun_Runtime::cVectorip<cSpeedTree*, 16> g_SpeedTrees;
cSpeedTreeForest* cSpeedTreeForest::ms_pInstance;

struct cBundleReader
{
    void* m_pBundle;
    cBundleReader();
};
extern void cBundleReader_LoadFile_8271F900(cBundleReader* pThis, const char* pFile);
extern void SpeedTreeShader_EnsureInitialised_8271E500(cBundleReader* pThis);
extern void sub_8271F5F8(cBundleReader* pThis, const char* pExt, int nMax, int* pnCount, char** ppNames); // retail 8271F5F8
extern void sub_8271F850(cBundleReader* pThis);                                  // retail 8271F850
extern void cSpeedTreeBodySlots_Reset(void* pTree);
extern void Linear_8271D9E0(void* p);
extern void sub_825680E0(void* pTree, cBundleReader* pReader, const char* pName); // retail 825680E0
extern void sub_8271DDA0(void* p, cBundleReader* pReader, const char* pTexture);  // retail 8271DDA0

// retail 825684C8 - PROVISIONAL name: reads d:\SpeedTree\SpeedTree.bnd, creates each .stfb tree (0x246A0 bytes,
// class not modelled) and adds it to g_SpeedTrees.
int LoadSpeedTrees()
{
    cBundleReader reader;
    cBundleReader_LoadFile_8271F900(&reader, "d:\\SpeedTree\\SpeedTree.bnd");
    SpeedTreeShader_EnsureInitialised_8271E500(&reader);

    int nCount = 0;
    char* apNames[10];
    sub_8271F5F8(&reader, ".stfb", 10, &nCount, apNames);
    for (int i = 0; i < nCount; i++) {
        char szDrive[0x38];
        char szDir[0x100];
        char szName[0x100];
        char szExt[0x100];
        char szTexture[0xF0];
        _splitpath(apNames[i], szDrive, szDir, szName, szExt);
        _makepath(szTexture, szDrive, "", szName, "dds");

        char* pTree = (char*)operator new(0x246A0, 0x3E,
                                          "\\Rtw\\Depts\\Prog\\Libraries\\Shared\\SpeedTree\\cSpeedTree.cpp", 0x194);
        if (pTree != 0) {
            for (int n = 0; n < 0x1000; n++) {
                float* pSlot = (float*)(pTree + 0x14A0 + n * 0x20);
                pSlot[0] = 0.0f;
                pSlot[1] = 0.0f;
                pSlot[2] = 0.0f;
            }
            cSpeedTreeBodySlots_Reset(pTree);
            Linear_8271D9E0(pTree + 0x21490);
            *(int*)(pTree + 0x24608) = 0;
            *(int*)(pTree + 0x2460C) = 0;
            *(int*)(pTree + 0x24610) = 0;
            pTree[0x24601] = 1;
            pTree[0x24602] = 1;
        }
        sub_825680E0(pTree, &reader, apNames[i]);
        sub_8271DDA0(pTree + 0x21490, &reader, szTexture);
        g_SpeedTrees.push_back((cSpeedTree*)pTree);
    }
    sub_8271F850(&reader);
    sub_8271F850(&reader);
    return 0;
}

// retail 82B39938: static initialiser registering the class with the RWS class factory (object 830C3CA4).
RWS_REGISTERCLASS(cSpeedTreeForest, 0x20);

const char* cSpeedTreeForest::RetName()
{
    return "cSpeedTreeForest";
}

void cSpeedTreeForest::HandleAttributes(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cSpeedTreeForest";
    cursor.Step(0);
    while (cursor.m_pEntry->m_nNextOffset != 0)
    {
        // Type 0: the forest's bundle; load it once.
        if (cursor.m_pEntry->m_nType == 0 && g_SpeedTrees.empty())
        {
            LoadSpeedTrees();
        }
        cursor.m_pEntry = (const RWS::CAttributePacket*)((const char*)cursor.m_pEntry + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

void cSpeedTreeForest::HandleEvents(RWS::CMsg& msg)
{
    if (msg.Id == RWS::iMsgRunningTick.pEventId)
    {
        TickUpdate(RetFrameTime8254C568());
    }
}

extern char Vtbl_820C9AA4[]; // retail 820C9AA4
extern char Vtbl_820C9ADC[]; // retail 820C9ADC
extern char Vtbl_82080E3C[]; // retail 82080E3C
extern char Vtbl_82075144[]; // retail 82075144
extern void sub_827101E0(void* pHandler, void* pMsg); // retail 827101E0 (cEventHandler::UnLinkMsg)
extern void sub_8270E458(void* pThis); // retail 8270E458 (attribute handler base cleanup)
extern int g_nUnknown831A4680; // retail 831A4680: the message id the handler at +0x18 listens for

// retail 82568420: cSpeedTreeForest scalar deleting destructor (compiler-generated; the base chain is not modelled yet).
void* cSpeedTreeForest_DeletingDtor(void* pThis, unsigned int nFlags)
{
    char* p = (char*)pThis;
    *(void**)p = Vtbl_820C9AA4;
    *(void**)(p + 0x18) = Vtbl_820C9ADC;
    sub_827101E0(p + 0x18, &g_nUnknown831A4680);
    *(void**)(p + 0x18) = Vtbl_82080E3C;
    *(void**)p = Vtbl_82075144;
    sub_8270E458(p + 0x8);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

// PROVISIONAL types for TickUpdate: a 16-byte vector and the object at +0x20 of the singleton objects 82DE2574 returns,
// whose slot +0x0C returns it by value.
struct cSpeedTreeVec16
{
    float x, y, z, w;
};
class cSpeedTreePosSource
{
public:
    virtual void Unknown00();
    virtual void Unknown04();
    virtual void Unknown08();
    virtual cSpeedTreeVec16 RetPos();
};
extern char* g_pSpeedTreeGlobal82DE27E4; // retail 82DE27E4 (game state; +0x41C -> object whose +0x1DC is the flag)
extern void* g_pSpeedTreeGlobal82DE2574; // retail 82DE2574
extern float g_fSpeedTreeConst82C63A70;  // retail 82C63A60 + 0x10
extern char* sub_82284BE0(void* pObj);   // retail 82284BE0
extern char* sub_82284C40(void* pObj);   // retail 82284C40
extern void sub_825683A0(cSpeedTree* pTree); // retail 825683A0
extern void sub_825694F0(cSpeedTree* pTree, cSpeedTreeVec16* pPos, void* pExtra, int nFlag); // retail 825694F0

extern void sub_82989CC8(void* pBody, float* pVec4); // retail 82989CC8 (sets the rigid body position)
extern float g_f820722DC;                            // retail 820722DC (0.0f)

struct __declspec(align(16)) cSpeedTreeBodyVec
{
    float x, y, z, w;
};

// retail 825699C8 (PROVISIONAL name): moves the first of the 20 bodies of type nType that is further than fMaxDistSq from both
// points onto the entry's position and hands it to the entry; returns it, or 0
void* cSpeedTreeBodySlots_Claim_825699C8(char* pSlots, char* pEntry, char nType, int /*nUnused*/, const __vector4* pPosA,
                                          const __vector4* pPosB, unsigned char bTwoPoints, float fMaxDistSq)
{
    char** ppBody = reinterpret_cast<char**>(pSlots + nType * 0x50 + 8);
    for (int i = 0; i < 0x14; ++i, ++ppBody)
    {
        const float* pMotion = reinterpret_cast<const float*>(*reinterpret_cast<char**>(*ppBody + 0x50) + 0x40);
        cSpeedTreeBodyVec vBody;
        vBody.x = pMotion[0];
        vBody.y = pMotion[1];
        vBody.z = pMotion[2];
        __vector4 v = *reinterpret_cast<__vector4*>(&vBody);
        __vector4 d = __vsubfp(*pPosA, v);
        cSpeedTreeBodyVec vSq;
        *reinterpret_cast<__vector4*>(&vSq) = __vmsum3fp(d, d);
        float fDistSq = vSq.x;
        if (bTwoPoints)
        {
            __vector4 d2 = __vsubfp(*pPosB, v);
            cSpeedTreeBodyVec vSq2;
            *reinterpret_cast<__vector4*>(&vSq2) = __vmsum3fp(d2, d2);
            if (vSq2.x < fDistSq)
                fDistSq = vSq2.x;
        }
        if (fDistSq > fMaxDistSq)
        {
            char** ppSlot = reinterpret_cast<char**>(pSlots + (nType * 0x14 + i + 2) * 4);
            *(*reinterpret_cast<char**>(*ppSlot + 0xC) + 1) = -1;
            pEntry[1] = static_cast<char>(i);
            cSpeedTreeBodyVec vPos;
            vPos.x = *reinterpret_cast<float*>(pEntry + 0x10);
            vPos.y = *reinterpret_cast<float*>(pEntry + 0x14);
            vPos.z = *reinterpret_cast<float*>(pEntry + 0x18);
            vPos.w = g_f820722DC;
            sub_82989CC8(*ppSlot, &vPos.x);
            *reinterpret_cast<char**>(*ppSlot + 0xC) = pEntry;
            return *ppSlot;
        }
    }
    return 0;
}

extern void sub_82569370(char* pTree);              // retail 82569370 (cSpeedTreeBodySlots::Reset on the tree's slot table at +0)
extern void sub_82569B28(char* pTree, int nEntry);   // retail 82569B28 (collision-shape builder, Physics.cpp, deferred)

// retail 825683A0 PROVISIONAL name: per-tree tick step. When the dirty flag (+0x24602) is set, clears it, resets the tree's body-slot table and rebuilds the physics for every entry of the tree's vector (end pointer at +0x214B0, entries from +0x214C0).
void cSpeedTree_RebuildBodies_825683A0(char* pThis)
{
    if (*(pThis + 0x24602) != 0)
    {
        *(pThis + 0x24602) = 0;
        sub_82569370(pThis);
        int nCount = (*(int*)(pThis + 0x214B0) - (int)(pThis + 0x214B0) - 0x10) >> 2;
        int* pEntry = (int*)(pThis + 0x214C0);
        while (nCount > 0)
        {
            sub_82569B28(pThis, *pEntry);
            nCount--;
            pEntry++;
        }
    }
}

// retail 82568798: per-tick update; gathers the player position (and a second one when the +0x1DC flag is set) and
// passes them to every loaded tree.
void cSpeedTreeForest::TickUpdate(float fTime)
{
    char* pState = *(char**)(g_pSpeedTreeGlobal82DE27E4 + 0x41C);
    int nFlag = pState ? *(int*)(pState + 0x1DC) : 0;
    cSpeedTreeVec16 vPos = reinterpret_cast<cSpeedTreePosSource*>(sub_82284BE0(g_pSpeedTreeGlobal82DE2574) + 0x20)->RetPos();
    float vExtra[4];
    if (nFlag != 0)
    {
        cSpeedTreeVec16 vSecond = reinterpret_cast<cSpeedTreePosSource*>(sub_82284C40(g_pSpeedTreeGlobal82DE2574) + 0x20)->RetPos();
        *(cSpeedTreeVec16*)vExtra = vSecond;
        for (unsigned int i = 0; i < g_SpeedTrees.size(); i++)
        {
            sub_825683A0(g_SpeedTrees.begin()[i]);
            sub_825694F0(g_SpeedTrees.begin()[i], &vPos, vExtra, 1);
        }
    }
    else
    {
        vExtra[0] = vExtra[1] = vExtra[2] = g_fSpeedTreeConst82C63A70;
        for (unsigned int i = 0; i < g_SpeedTrees.size(); i++)
        {
            sub_825683A0(g_SpeedTrees.begin()[i]);
            sub_825694F0(g_SpeedTrees.begin()[i], &vPos, vExtra, 0);
        }
    }
}

// retail 82569220 (PROVISIONAL name): secondary-vtable adjustor thunk, this -= 24, tail-call the deleting destructor
void* cSpeedTreeForest_DtorThunk_82569220(char* pThis, unsigned int nFlags)
{
    return cSpeedTreeForest_DeletingDtor(pThis - 24, nFlags);
}
