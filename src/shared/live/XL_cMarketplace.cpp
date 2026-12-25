// Live marketplace manager (live/XL_cMarketplace.cpp). Class not modeled; raw offsets.

extern void sub_8243C318(void* pThis);                       // Live::cUpdate::cUpdate
extern void* sub_82744568(int nAreas);                       // notification listener create
extern char* Live_cSingleton_cLocalPlayer_Instance_823C65A0();
extern void sub_8245A110(void* pList, void** ppListener);    // register listener
void sub_82438080(char* pThis);                                  // delegate target
extern char Glob_820E68F4[];
extern char Glob_820AC960[];
extern char Glob_820AC964[];
extern char Glob_820AC96C[];
extern char Glob_820AC9D8[];

// retail 82437E70 - PROVISIONAL name: marketplace constructor (cUpdate is a virtual base at +0x94).
char* XL_cMarketplace_Construct_82437E70(char* pThis)
{
    *(void**)(pThis + 4) = Glob_820E68F4;
    sub_8243C318(pThis + 0x94);
    *(void**)pThis = Glob_820AC960;
    *(void**)(pThis + *(int*)(*(char**)(pThis + 4) + 4) + 4) = Glob_820AC964;
    int nVirtualBase = *(int*)(*(char**)(pThis + 4) + 4);
    *(int*)(pThis + nVirtualBase) = nVirtualBase - 0x90;

    char* pListener = pThis + 0x48;
    char* pQueue = pThis + 0x64;
    *(void**)pListener = Glob_820AC96C;
    *(void**)pQueue = Glob_820AC9D8;
    *(int*)(pQueue + 8) = 0;
    *(int*)(pQueue + 0xc) = 0;
    *(int*)(pQueue + 0x10) = 0;
    *(int*)(pQueue + 0x18) = 0;
    *(int*)(pQueue + 0x1c) = 0;
    *(int*)(pQueue + 0x20) = 0;
    pThis[0x10] = 0;
    pThis[0x18] = 1;
    *(int*)(pThis + 0x14) = 0;
    pThis[0x19] = 0;
    pThis[0x1a] = 0;
    *(void**)(pThis + 0x60) = sub_82744568(2);
    void* pRegister = pListener;
    sub_8245A110(Live_cSingleton_cLocalPlayer_Instance_823C65A0() + 0x20, &pRegister);

    *(void**)(pListener + 4) = pThis;
    char* pDelegate = pListener + 0xc;
    *(int*)(pDelegate + 8) = 0;
    *(int*)(pDelegate + 4) = 0;
    *(void**)pDelegate = (void*)sub_82438080;
    return pThis;
}

// retail 82438080 (PROVISIONAL name): delegate target - sets the done flag at +0x18
void sub_82438080(char* pThis) { *(char*)(pThis + 0x18) = 1; }
