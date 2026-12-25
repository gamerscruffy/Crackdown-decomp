// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/WarChest/XUIFE_S_WC_cWarChest.cpp (raw-offset pass; class not modelled)
// owner evidence: constructor 82656998 allocates with this assert path; members below sit between it and the next constructor

extern char* XUIFE_SingletonInstance_82693700();
extern char* XUIFE_SingletonInstance_826937C0();
extern char* XUIFE_SingletonInstance_823508F8();
extern void sub_8267DAA0(void* pList, void* pItem);

// retail 82656EF0: PROVISIONAL name; fills the 82693700 singleton's request record (+0xC..+0x18) and pushes its
// (+0x10, +0x14) pair onto the 8-byte-element vector of the 826937C0 singleton
void XUIFE_S_WC_cWarChest_PushRequest_82656EF0(char* pThis)
{
    int pair[2];
    XUIFE_SingletonInstance_82693700()[0xC] = 0;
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
