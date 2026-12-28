// RWStudio game_framework/source/framework/core/resourcemanager/cresourcemanager.cpp
extern char Glob_820EC4F8[]; // this file's path string
extern char Vtbl_820EC56C[]; // resource node vtable
extern char* g_pUnknown82DE4FA0; // head of the resource node list
extern char Glob_8328A5E0[];
extern char Glob_82C63248[];
extern char Vtbl_820C7058[]; // derived resource node vtable
extern char Glob_82C63190[]; // +0x68 / +0x6C: begin / end of a pointer table
extern void sub_8253F048(char* pObj, char** ppNode);

extern void* sub_82381650(unsigned nSize, unsigned nAlign, const char* szFile, int nLine);
extern void CResource_SetString_82711EC8(char* pThis, const char* pStr);
extern void CResource_SetString_82711FC0(char* pThis, const char* pStr);
extern void sub_82712DB0(char* pGlobal, const unsigned* pId, char** ppNode);
extern char* sub_82713568(const char* szName);
extern void sub_8253DD90(char* pHandler, const char* szPack, const unsigned* pId, const char* szName, int nA, void* pStream, unsigned nLen);
extern void* sub_8254ADC0(void* pStream, unsigned nBytes); // RwStreamSkip

char* cResourceManager_CreateNode_827123F0(const char* szPack, const unsigned* pId, const char* szName, int nA, int nB);

// retail 827120B8 PROVISIONAL name: loads a named resource through its registered handler.
// Returns the handler result, or 0.
int cResourceManager_LoadResource_827120B8(const char* szPack, const unsigned* pId, const char* szName, int nA, void* pStream, unsigned nLen)
{
    char* pHandler = sub_82713568(szName);
    if (pHandler == Glob_82C63248)
    {
        sub_8253DD90(pHandler, szPack, pId, szName, nA, pStream, nLen);
        return 0;
    }
    if (pHandler == 0)
    {
        sub_8254ADC0(pStream, nLen);
        return 0;
    }
    char* pNodeOut = 0;
    int nResult = (*(int (**)(char*, const char*, const char*, int, void*, unsigned, char**))(*(char**)pHandler + 0xC))(
        pHandler, szPack, szName, nA, pStream, nLen, &pNodeOut);
    if (nResult != 0)
        cResourceManager_CreateNode_827123F0(szPack, pId, szName, nResult, (int)pNodeOut);
    return nResult;
}

// retail 827121A0 PROVISIONAL name: asks pRequest's named handler to act on it; false when there is no handler
bool cResourceManager_HandleRequest_827121A0(char* pRequest)
{
    void* pData = *(void**)(pRequest + 0x18);
    const char* szName = *(const char**)(pRequest + 0x10);
    void* pValue = (*(void* (**)(char*))(*(char**)pRequest + 0x28))(pRequest);
    bool bResult = false;
    char* pHandler = sub_82713568(szName);
    if (pHandler != 0)
        bResult = (*(bool (**)(char*, const char*, void*, void*))(*(char**)pHandler + 0x10))(pHandler, szName, pValue, pData);
    return !!bResult;
}

// retail 827123F0 PROVISIONAL name: creates a resource node, links it at the head of the node list and registers it.
char* cResourceManager_CreateNode_827123F0(const char* szPack, const unsigned* pId, const char* szName, int nA, int nB)
{
    // ORIGINAL BUG: the allocation result is not checked before the node is filled in
    char* pNode = (char*)sub_82381650(0x30, 0x23, Glob_820EC4F8, 0x1DF);
    if (pNode != 0)
    {
        *(char**)pNode = Vtbl_820EC56C;
        char* pHead = g_pUnknown82DE4FA0;
        *(int*)(pNode + 8) = 0;
        *(int*)(pNode + 0xC) = 0;
        *(int*)(pNode + 0x10) = 0;
        *(int*)(pNode + 0x1C) = 0;
        *(int*)(pNode + 4) = 0;
        *(int*)(pNode + 0x20) = 0;
        *(int*)(pNode + 0x24) = 0;
        *(int*)(pNode + 0x28) = 0;
        *(int*)(pNode + 0x2C) = 0;
        g_pUnknown82DE4FA0 = pNode;
        if (pHead != 0)
        {
            *(char**)(pNode + 4) = pHead;
            *(char**)(pHead + 8) = pNode;
        }
    }
    char* pLocal = pNode;
    CResource_SetString_82711FC0(pNode, szPack);
    *(unsigned*)(pNode + 0x20) = pId[0];
    *(unsigned*)(pNode + 0x24) = pId[1];
    *(unsigned*)(pNode + 0x28) = pId[2];
    *(unsigned*)(pNode + 0x2C) = pId[3];
    CResource_SetString_82711EC8(pNode, szName);
    *(int*)(pNode + 0x14) = nA;
    *(int*)(pNode + 0x18) = nB;
    sub_82712DB0(Glob_8328A5E0, pId, &pLocal);
    return pNode;
}

// retail 827124F0 PROVISIONAL name: creates the 0x70-byte derived resource node and registers it with the
// entry selected by nIndex in the pointer table at 82C63190+0x68.
void cResourceManager_CreateTypedNode_827124F0(const char* szPack, const unsigned* pId, const char* szName, int nA, int nB, unsigned nIndex, int nC)
{
    // ORIGINAL BUG: the allocation result is not checked before szPack is applied
    char* pNode = (char*)sub_82381650(0x70, 0x23, Glob_820EC4F8, 0x1FC);
    char* pEntry = 0;
    if (pNode != 0)
    {
        *(int*)(pNode + 8) = 0;
        *(int*)(pNode + 0xC) = 0;
        *(int*)(pNode + 0x10) = 0;
        *(int*)(pNode + 0x1C) = 0;
        *(int*)(pNode + 4) = 0;
        *(char**)pNode = Vtbl_820EC56C;
        char* pHead = g_pUnknown82DE4FA0;
        *(int*)(pNode + 0x20) = 0;
        *(int*)(pNode + 0x24) = 0;
        *(int*)(pNode + 0x28) = 0;
        *(int*)(pNode + 0x2C) = 0;
        char* pNew = pNode;
        if (pHead != 0)
        {
            *(char**)(pNode + 4) = pHead;
            g_pUnknown82DE4FA0 = pNew;
            *(char**)(pHead + 8) = pNode;
            pNew = g_pUnknown82DE4FA0;
        }
        g_pUnknown82DE4FA0 = pNew;
        *(char**)pNode = Vtbl_820C7058;
        *(char**)(pNode + 0x30) = pNode + 0x40;
        char** pTableBegin = *(char***)(Glob_82C63190 + 0x68);
        char** pTableEnd = *(char***)(Glob_82C63190 + 0x6C);
        if (nIndex == 0xFFFFFFFF || nIndex == 0xEEEEEEEE || pTableBegin == 0 || nIndex >= (unsigned)(pTableEnd - pTableBegin))
        {
            *(int*)(pNode + 0x64) = nC;
            *(int*)(pNode + 0x60) = 0;
        }
        else
        {
            char* pTarget = pTableBegin[nIndex];
            *(int*)(pNode + 0x64) = nC;
            *(char**)(pNode + 0x60) = pTarget;
        }
    }
    CResource_SetString_82711FC0(pNode, szPack);
    *(unsigned*)(pNode + 0x20) = pId[0];
    *(unsigned*)(pNode + 0x24) = pId[1];
    *(unsigned*)(pNode + 0x28) = pId[2];
    *(unsigned*)(pNode + 0x2C) = pId[3];
    CResource_SetString_82711EC8(pNode, szName);
    *(int*)(pNode + 0x18) = nB;
    *(int*)(pNode + 0x1C) = nA;
    *(int*)(pNode + 0x14) = 0;
    char** pTableBegin = *(char***)(Glob_82C63190 + 0x68);
    char** pTableEnd = *(char***)(Glob_82C63190 + 0x6C);
    if (nIndex != 0xFFFFFFFF && nIndex != 0xEEEEEEEE && pTableBegin != 0 && nIndex < (unsigned)(pTableEnd - pTableBegin))
        pEntry = pTableBegin[nIndex];
    char* pLocal = pNode;
    sub_8253F048(pEntry + 0x15C, &pLocal);
    pLocal = pNode;
    sub_82712DB0(Glob_8328A5E0, pId, &pLocal);
}

extern char* sub_827133F8(); // retail 827133F8: returns the static handler list (std::list; +4 = head node)

// retail 82713568 (PROVISIONAL name): walks the registered CResourceHandler list and returns the first handler whose
// IsHandled (vtable slot 2) accepts szName, else 0.
char* sub_82713568(const char* szName)
{
    char* pNode = **(char***)(sub_827133F8() + 4);
    while (pNode != *(char**)(sub_827133F8() + 4))
    {
        char* pHandler = *(char**)(pNode + 8);
        if ((*(bool (**)(char*, const char*))(*(char**)pHandler + 8))(pHandler, szName))
            return *(char**)(pNode + 8);
        pNode = *(char**)pNode;
    }
    return 0;
}
