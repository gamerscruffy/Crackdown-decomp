// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/WarChest/XUIFE_S_WC_cWarChest.cpp (raw-offset pass; class not modelled)
// owner evidence: constructor 82656998 allocates with this assert path; members below sit between it and the next constructor

extern char* XUIFE_SingletonInstance_82693700();
extern char* XUIFE_SingletonInstance_826937C0();
extern char* XUIFE_SingletonInstance_823508F8();
extern void sub_8267DAA0(void* pList, void* pItem);

extern void* sub_82381650(unsigned size, unsigned align, const char* file, unsigned line); // operator_new
extern int g_n82DE44A8;                                                                       // retail 82DE44A8, instance counter
extern char Glob_820E61E8[], Glob_820E5FD4[], Glob_820E691C[], Glob_820E6044[], Glob_820E6068[], Glob_820E6040[], Glob_820E5F84[]; // vtables (retail addresses)
extern char Glob_820E6C4C[], Glob_820E69FC[], Glob_820E6A00[], Glob_820E58FC[], Glob_820E69CC[], Glob_820E681C[], Glob_820E650C[];
extern char Glob_820E38A8[];                                                                  // retail 820E38A8 (source path string)
extern void sub_82627528(void* pThis, int a, void* pB, int nZero); // base constructor
extern void* sub_8261E7B8(void* pMem, int a);                      // retail 8261E7B8
extern void* XUIFE_S_WC_cPlayer_Ctor_82654620(void* pMem, int a); // XUIFE_S_WC_cPlayer.cpp
extern void* sub_826547B0(void* pMem, void* pA, void* pRef, int a); // retail 826547B0 (todo)
extern void* XUIFE_S_WC_cPlayer_Ctor_82654A98(void* pMem, void* pRef, int a); // XUIFE_S_WC_cPlayer.cpp
extern void sub_82695258(void* pRef);                              // retail 82695258
extern void sub_82697740(void* pRef);                              // retail 82697740
extern void sub_82695300(void* pRef);                              // retail 82695300
extern void sub_82682EF0(void* pList, void* pWhere, void* pValue); // retail 82682EF0 (std::list::_Insert)
extern void sub_8267F958(void* pThis, void* pValue);               // retail 8267F958
extern void* Linear_826270D8(void* pMem, void* pB);                // retail 826270D8
extern void sub_82656E58();                                        // retail 82656E58 (callback stored at +0x108)

// retail 82656998: PROVISIONAL name; screen constructor (virtual base at +0x4). Creates the three cPlayer-style children held in refs at +0x88 / +0x90 / +0x98
// (0x1C / 0x1C / 0x18 bytes), registers the observer block at +0xFC and holds the 0x7C-byte helper in the ref at +0x120.
void* XUIFE_S_WC_cWarChest_Ctor_82656998(char* pThis, int a, char* pB)
{
    char* pHelper = 0;
    int local;
    ++g_n82DE44A8;
    *(void**)(pThis + 4) = Glob_820E5FD4;
    *(void**)(pThis + 0x12C) = Glob_820E61E8;
    *(int*)(pThis + 0x130) = 0;
    sub_82627528(pThis, a, pB, 0);
    *(void**)pThis = Glob_820E691C;
    char* pRef1 = pThis + 0x88;
    char* pRef2 = pThis + 0x90;
    char* pRef3 = pThis + 0x98;
    char* pSub = pThis + 0xAC;
    char* pObs = pThis + 0xFC;
    char* pRefH = pThis + 0x120;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E6044;
    *(void**)pRef1 = Glob_820E6068;
    *(int*)(pRef1 + 4) = 0;
    *(void**)pRef2 = Glob_820E6068;
    *(int*)(pRef2 + 4) = 0;
    *(void**)pRef3 = Glob_820E6040;
    *(int*)(pRef3 + 4) = 0;
    *(void**)(pThis + 0xA0) = Glob_820E5F84;
    *(int*)(pThis + 0xA4) = 0;
    sub_8261E7B8(pSub, 1);
    *(void**)(pObs + 4) = Glob_820E6C4C;
    *(void**)(pObs + 0x18) = Glob_820E61E8;
    ++g_n82DE44A8;
    *(int*)(pObs + 0x1C) = 0;
    *(void**)pObs = Glob_820E69FC;
    *(void**)(pObs + 4 + *(int*)(*(int*)(pObs + 4) + 4)) = Glob_820E6A00;
    *(void**)pObs = Glob_820E58FC;
    *(void**)(pObs + 4 + *(int*)(*(int*)(pObs + 4) + 4)) = Glob_820E6A00;
    *(void**)pObs = Glob_820E69CC;
    *(void**)(pObs + 4 + *(int*)(*(int*)(pObs + 4) + 4)) = Glob_820E650C;
    *(void**)pRefH = Glob_820E681C;
    *(int*)(pRefH + 4) = 0;

    char* pMem = (char*)sub_82381650(0x1C, 0x34, Glob_820E38A8, 0x1E);
    char* pObj = 0;
    if (pMem != 0)
        pObj = (char*)XUIFE_S_WC_cPlayer_Ctor_82654620(pMem, 1);
    sub_82695258(pRef1);
    *(char**)(pRef1 + 4) = pObj;
    if (pObj != 0)
    {
        char* pBase = pObj + *(int*)(*(int*)(pObj + 0x10) + 4);
        ++*(int*)(pBase + 0x14);
    }
    pMem = (char*)sub_82381650(0x1C, 0x34, Glob_820E38A8, 0x1F);
    pObj = 0;
    if (pMem != 0)
        pObj = (char*)sub_826547B0(pMem, pB, pRef1, 1);
    sub_82695258(pRef2);
    *(char**)(pRef2 + 4) = pObj;
    if (pObj != 0)
    {
        char* pBase = pObj + *(int*)(*(int*)(pObj + 0x10) + 4);
        ++*(int*)(pBase + 0x14);
    }
    pMem = (char*)sub_82381650(0x18, 0x34, Glob_820E38A8, 0x20);
    pObj = 0;
    if (pMem != 0)
        pObj = (char*)XUIFE_S_WC_cPlayer_Ctor_82654A98(pMem, pRef2, 1);
    sub_82697740(pRef3);
    *(char**)(pRef3 + 4) = pObj;
    if (pObj != 0)
    {
        char* pBase = pObj + *(int*)(*(int*)(pObj + 4) + 4);
        ++*(int*)(pBase + 8);
    }
    *(char**)(pObs + 8) = pThis;
    local = (int)pObs;
    *(void**)(pObs + 0xC) = (void*)&sub_82656E58;
    *(int*)(pObs + 0x10) = 0;
    *(int*)(pObs + 0x14) = 0;
    sub_82682EF0(pThis + 0xBC, *(void**)(pThis + 0xC0), &local);
    local = 3;
    *(unsigned*)(pSub + 0x30) |= 0xF;
    sub_8267F958(pThis + 0xE4, &local);
    pMem = (char*)sub_82381650(0x7C, 0x34, Glob_820E38A8, 0x29);
    if (pMem != 0)
        pHelper = (char*)Linear_826270D8(pMem, pB);
    sub_82695300(pRefH);
    *(char**)(pRefH + 4) = pHelper;
    if (pHelper != 0)
        ++*(int*)(pHelper + 4);
    return pThis;
}

// retail 82656EF0: PROVISIONAL name; fills the 82693700 singleton's request record (+0xC..+0x18) and pushes its
// (+0x10, +0x14) pair onto the 8-byte-element vector of the 826937C0 singleton
void XUIFE_S_WC_cWarChest_PushRequest_82656EF0(char* pThis)
{
    int pair[2];
    *(int*)(XUIFE_SingletonInstance_82693700() + 0xC) = 0;
    char* pMgr = XUIFE_SingletonInstance_823508F8();
    int nScene = *(int*)(*(char**)(*(char**)(pMgr + 0x2C) - 4) + 0x80);
    *(int*)(XUIFE_SingletonInstance_82693700() + 0x10) = nScene;
    *(char**)(XUIFE_SingletonInstance_82693700() + 0x14) = pThis;
    *(int*)(XUIFE_SingletonInstance_82693700() + 0x18) = 0;
    pair[0] = *(int*)(XUIFE_SingletonInstance_82693700() + 0x10);
    pair[1] = *(int*)(XUIFE_SingletonInstance_82693700() + 0x14);
    sub_8267DAA0(XUIFE_SingletonInstance_826937C0() + 4, pair);
}

// retail 82656F68: PROVISIONAL name; fills the request record with the scene and the top entry of the 826937C0
// singleton's vector, then pops that vector (if non-empty)
void XUIFE_S_WC_cWarChest_PopRequest_82656F68()
{
    *(int*)(XUIFE_SingletonInstance_82693700() + 0xC) = 1;
    char* pMgr = XUIFE_SingletonInstance_823508F8();
    int nScene = *(int*)(*(char**)(*(char**)(pMgr + 0x2C) - 4) + 0x80);
    *(int*)(XUIFE_SingletonInstance_82693700() + 0x10) = nScene;
    int nTop = *(int*)(*(char**)(XUIFE_SingletonInstance_826937C0() + 0xC) - 8);
    *(int*)(XUIFE_SingletonInstance_82693700() + 0x14) = nTop;
    *(int*)(XUIFE_SingletonInstance_82693700() + 0x18) = 0;
    XUIFE_SingletonInstance_826937C0(); // ORIGINAL BUG: result of the first call is discarded
    char* pVec = XUIFE_SingletonInstance_826937C0() + 4;
    int nCount = *(int*)(pVec + 4);
    if (nCount != 0)
        nCount = (*(int*)(pVec + 8) - nCount) >> 3;
    if (nCount != 0)
        *(int*)(pVec + 8) = *(int*)(pVec + 8) - 8;
}
