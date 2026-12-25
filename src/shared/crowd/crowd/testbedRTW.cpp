#include "crowdConcatRead.h"
#include "crowd/hierarchy/hierarchyrtw.h"

// Crowd test bed (Crowd/Crowd/testbedRTW.cpp). Not modeled yet.

// retail 823458B8 - PROVISIONAL name: same body as 82332488 (reads the next crowdConcat.ccf record into a new physical block).
void* CrowdTestbed_ReadConcatRecord_823458B8()
{
    return CrowdConcat_ReadNext();
}

extern const char* g_apszBasePoseNames_82BAA240[6];           // retail 82BAA240 (writable data: base pose file names)
extern char* g_apBasePoseData_83057BA0[6];                    // retail 83057BA0 (loaded base pose records)
extern const char g_szBasePoseDir_82096A98[0x20];             // retail 82096A98 "game:\crowd\crowd\baseposeanim\"

// retail 82345DB8 - PROVISIONAL name: loads the six base pose animation records from crowdConcat.ccf and relocates their internal offsets (header +8 and +0xC, then each +0xC entry) to absolute pointers.
void CrowdTestbed_LoadBasePoses_82345DB8()
{
    char szDir[0x20];
    char szPath[0x100];
    memcpy(szDir, g_szBasePoseDir_82096A98, 0x20);
    for (unsigned int i = 0; i < 6; i++)
    {
        char* d = szPath;
        const char* s = szDir;
        char c;
        do { c = *s++; *d++ = c; } while (c != '\0');
        d = szPath;
        while (*d != '\0') d++;
        s = g_apszBasePoseNames_82BAA240[i];
        do { c = *s++; *d++ = c; } while (c != '\0');

        unsigned int* p = (unsigned int*)CrowdTestbed_ReadConcatRecord_823458B8();
        p[2] += (unsigned int)p;
        p[3] += (unsigned int)p;
        for (unsigned int j = 0; j < p[0]; j++)
        {
            unsigned int* q = (unsigned int*)(p[3] + j * 4);
            *q += (unsigned int)p;
        }
        g_apBasePoseData_83057BA0[i] = (char*)p;
    }
}

extern const char g_szCustomLod4Dir_82096AB8[0x25];           // retail 82096AB8 "game:\crowd\crowd\CUSTOMlod4andlod5\"
extern const char* g_apszCustomLod4Names_82BAA258[6];          // retail 82BAA258 (writable data: skin, lod5 skin, skeleton, lod5 skeleton, walk anim, run anim file names)
extern void* sub_82339F68(void* pSkin);                        // retail 82339F68
extern void* g_pCustomLod4Skin_83058AA0;                       // retail 83058AA0
extern void* g_pCustomLod4Skeleton_83058AA4;                   // retail 83058AA4
extern void* g_pCustomLod4Lod5Skin_83058AA8;                   // retail 83058AA8
extern void* g_pCustomLod4Lod5Skeleton_83058AAC;               // retail 83058AAC
extern void* g_pCustomLod4WalkAnim_83058AB4;                   // retail 83058AB4
extern void* g_pCustomLod4RunAnim_83058AB8;                    // retail 83058AB8

static __forceinline void CrowdTestbed_BuildCustomPath(char* szPath, const char* szDir, const char* pName)
{
    char* d = szPath;
    const char* s = szDir;
    char c;
    do { c = *s++; *d++ = c; } while (c != '\0');
    d = szPath;
    while (*d != '\0') d++;
    s = pName;
    do { c = *s++; *d++ = c; } while (c != '\0');
}

static __forceinline void CrowdTestbed_FreeBlock(void* p)
{
    if (p != 0)
    {
        Fun_Runtime::cMemoryBlock block(p, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
}

// retail 82346078 - PROVISIONAL name: loads the "CUSTOMlod4andlod5" crowd resources (lod4 and lod5 reduced skins and skeletons, walk and run animations)
// from crowdConcat.ccf into globals. The skin records are fixed up and converted, then their source block is released.
void CrowdTestbed_LoadCustomLod4_82346078()
{
    char szDir[0x25];
    char szPath[0x100];
    memcpy(szDir, g_szCustomLod4Dir_82096AB8, 0x25);
    void* p;

    CrowdTestbed_BuildCustomPath(szPath, szDir, g_apszCustomLod4Names_82BAA258[0]);
    p = CrowdTestbed_ReadConcatRecord_823458B8();
    HierarchyFixupPSKN_Reduced(p);
    g_pCustomLod4Skin_83058AA0 = sub_82339F68(p);
    CrowdTestbed_FreeBlock(p);

    CrowdTestbed_BuildCustomPath(szPath, szDir, g_apszCustomLod4Names_82BAA258[1]);
    p = CrowdTestbed_ReadConcatRecord_823458B8();
    HierarchyFixupPSKN_Reduced(p);
    g_pCustomLod4Lod5Skin_83058AA8 = sub_82339F68(p);
    CrowdTestbed_FreeBlock(p);

    CrowdTestbed_BuildCustomPath(szPath, szDir, g_apszCustomLod4Names_82BAA258[2]);
    p = CrowdTestbed_ReadConcatRecord_823458B8();
    HierarchyFixupPSKL(p);
    g_pCustomLod4Skeleton_83058AA4 = p;

    CrowdTestbed_BuildCustomPath(szPath, szDir, g_apszCustomLod4Names_82BAA258[3]);
    p = CrowdTestbed_ReadConcatRecord_823458B8();
    HierarchyFixupPSKL(p);
    g_pCustomLod4Lod5Skeleton_83058AAC = p;

    CrowdTestbed_BuildCustomPath(szPath, szDir, g_apszCustomLod4Names_82BAA258[4]);
    g_pCustomLod4WalkAnim_83058AB4 = HierarchyFixupPANM(CrowdTestbed_ReadConcatRecord_823458B8());

    CrowdTestbed_BuildCustomPath(szPath, szDir, g_apszCustomLod4Names_82BAA258[5]);
    g_pCustomLod4RunAnim_83058AB8 = HierarchyFixupPANM(CrowdTestbed_ReadConcatRecord_823458B8());
}

extern void* CrowdCar_ReadConcatRecord_82332488();            // crowdCarRTW.cpp
extern void sub_8233A468();
extern void sub_8233B2A0();
extern void sub_82331E60();
extern void sub_82345EB8();
extern void sub_8233F800(void* pBasePoses);
extern void sub_82332898();
extern void objectRender_FixupBuffers_82332930(void* pRecord);
extern void sub_82742480(HANDLE hFile);
// retail 82321728: Cmd::cConsoleCommand::Add(this, name, handler, 0, help, category, 0, 0)
extern void sub_82321728(void* pCmd, const wchar_t* pName, void (*pHandler)(), int nA, const wchar_t* pHelp, const wchar_t* pCategory, int nB, int nC);
extern void sub_8232F730();                                   // handler of "togglecrowdblue"
extern void sub_8232F798();                                   // handler of "togglecrowdcars"
extern const wchar_t g_wszBlueName_82096A20[];                // retail 82096A20
extern const wchar_t g_wszBlueHelp_820969F0[];                // retail 820969F0
extern const wchar_t g_wszCarsName_82096A78[];                // retail 82096A78
extern const wchar_t g_wszCarsHelp_82096A40[];                // retail 82096A40
extern const wchar_t g_wszCrowd_820937C8[];                   // retail 820937C8 L"crowd"
extern int g_nUnknown82DE2628;                                // retail 82DE2628
extern int g_nUnknown82D7B620;                                // retail 82D7B620
extern void* g_pCrowdCarRecord_83058CE0;                      // retail 83058CE0 (83058B00 + 0x1E0)

// retail 82345688 - PROVISIONAL name: crowd test bed start-up. Resets the concat reader state, loads the crowd shaders/cars/base poses, reads the crowd car record
// and registers the "togglecrowdblue" and "togglecrowdcars" console commands. Closes the reader's file if it was opened.
void CrowdTestbed_Init_82345688()
{
    g_CrowdConcat_8305DEF0.m_bInitialised = 0;
    g_CrowdConcat_8305DEF0.m_nRecord = 0;
    g_CrowdConcat_8305DEF0.m_nBufferSize = 0;
    g_CrowdConcat_8305DEF0.m_nCount = 0;
    g_CrowdConcat_8305DEF0.m_nFile = -1;
    g_nUnknown82DE2628 = g_nUnknown82DE2628 + 1;
    g_nUnknown82D7B620 = 0;
    CrowdTestbed_LoadCustomLod4_82346078();
    sub_8233A468();
    sub_8233B2A0();
    sub_82331E60();
    CrowdTestbed_LoadBasePoses_82345DB8();
    sub_82345EB8();
    sub_8233F800(g_apBasePoseData_83057BA0);
    g_pCrowdCarRecord_83058CE0 = CrowdCar_ReadConcatRecord_82332488();
    sub_82332898();
    objectRender_FixupBuffers_82332930(g_pCrowdCarRecord_83058CE0);
    sub_82321728(g_CrowdConcat_8305DEF0.m_Unknown00 + 4, g_wszBlueName_82096A20, sub_8232F730, 0, g_wszBlueHelp_820969F0, g_wszCrowd_820937C8, 0, 0);
    sub_82321728(g_CrowdConcat_8305DEF0.m_Unknown00 + 0x24, g_wszCarsName_82096A78, sub_8232F798, 0, g_wszCarsHelp_82096A40, g_wszCrowd_820937C8, 0, 0);
    *(int*)g_CrowdConcat_8305DEF0.m_Unknown00 = 0;
    // ORIGINAL BUG: m_bInitialised was cleared at the top and ReadNext is out of line here, so this close only runs if a reader set it.
    if (g_CrowdConcat_8305DEF0.m_bInitialised == 1)
    {
        sub_82742480(g_ahCrowdFiles_82D805F0[g_CrowdConcat_8305DEF0.m_nFile]);
        g_CrowdConcat_8305DEF0.m_bInitialised = 0;
        g_CrowdConcat_8305DEF0.m_nRecord = 0;
        g_CrowdConcat_8305DEF0.m_nBufferSize = 0;
        g_CrowdConcat_8305DEF0.m_nCount = 0;
        g_CrowdConcat_8305DEF0.m_nFile = -1;
    }
}
