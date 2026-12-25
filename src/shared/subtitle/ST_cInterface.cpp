// z:\rtw\depts\prog\libraries\shared\subtitle\ST_cInterface.cpp
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // operator new (file/line)
extern void* ST_cInterface_Ctor_8256F4E8(char* pThis);

static const char s_ST_cInterface_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\subtitle\\ST_cInterface.cpp";

void* g_pSubtitleInterface = 0; // 82DE4058

// 8256F128
char* ST_cInterface_Create()
{
    if (g_pSubtitleInterface == 0) {
        void* p = sub_82381650(0x3C, 0x23, s_ST_cInterface_File, 0x28);
        if (p)
            g_pSubtitleInterface = ST_cInterface_Ctor_8256F4E8((char*)p);
        else
            g_pSubtitleInterface = 0;
    }
    return (char*)g_pSubtitleInterface;
}

extern void* cAllocator_Allocate_82573980(void* pThis, unsigned n);
extern void sub_8256BE60(void* pThis);
extern void sub_8256F640();
extern void sub_82321728(void* pThis, void* pA, void* pFn, void* pOwner, void* pB, void* pC, int nD, int nE);
extern char Vtbl_820CA434[];
extern char Glob_820CA380[];
extern char Glob_820CA398[];

// retail 8256F4E8 (PROVISIONAL name): subtitle interface constructor; sets up the empty list sentinel node at +0x28 and registers the "subtitle" console command at +4.
void* ST_cInterface_Ctor_8256F4E8(char* pThis)
{
    *(void**)pThis = Vtbl_820CA434;
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 0x10) = 0;
    *(int*)(pThis + 0x14) = 0;
    *(int*)(pThis + 8) = 0;
    *(int*)(pThis + 0xC) = 0;
    *(int*)(pThis + 0x18) = 0;
    pThis[0x21] = 0;
    *(int*)(pThis + 0x1C) = 0;
    int* pNode = (int*)cAllocator_Allocate_82573980(pThis + 0x25, 1);
    if (pNode)
        pNode[0] = 0;
    if (pNode + 1)
        pNode[1] = 0;
    if (pNode + 2)
        pNode[2] = 0;
    ((char*)pNode)[0x11] = 0;
    ((char*)pNode)[0x10] = 1;
    *(int**)(pThis + 0x28) = pNode;
    ((char*)pNode)[0x11] = 1;
    *(int*)(*(char**)(pThis + 0x28) + 4) = *(int*)(pThis + 0x28);
    **(int**)(pThis + 0x28) = *(int*)(pThis + 0x28);
    *(int*)(*(char**)(pThis + 0x28) + 8) = *(int*)(pThis + 0x28);
    *(int*)(pThis + 0x2C) = 0;
    sub_8256BE60(pThis + 0x30);
    sub_82321728(pThis + 4, Glob_820CA380, (void*)sub_8256F640, pThis, Glob_820CA398, Glob_820CA380, 0, 0);
    return pThis;
}

extern char* XL_SingletonInstance_821FA3D8();
extern char sub_8256BFC0(void* pList, void* pArg);
extern void* sub_8256EFA8(void* pOut, void* pArg);
extern void sub_8256AE10(void* pThis, void* pArg, int nFlag);
extern void ContainerClear_82570478(void* pContainer);
extern void ContainerClear_82570130(void* pContainer);
extern void sub_8213BFF8(void* pString, int nFlag, int nZero);   // std::basic_string::_Tidy
extern void sub_82570DB0(void* pOut, void* pList, void* pValue);  // list push_back
extern char Vtbl_820CA438[];
extern char Vtbl_820CA41C[];
extern char Glob_82C63B9C[];

// retail 8256F190 (PROVISIONAL name): creates a subtitle entry for the given file when the subtitle option (+0x6BD of
// the XL singleton) is on and the list at pThis+0x30 accepts it; the new object is appended to the list at pThis+0x24.
void* ST_cInterface_CreateEntry(char* pThis, void* pArg)
{
    void* pNew = 0;
    if (*(char*)(XL_SingletonInstance_821FA3D8() + 0x6BD) == 0)
        return 0;
    if (sub_8256BFC0(pThis + 0x30, pArg) == 0)
        return 0;
    char* p = (char*)sub_82381650(0x80, 0x23, s_ST_cInterface_File, 0x41);
    if (p)
    {
        char tmp[0x50];
        void* pTmp = sub_8256EFA8(tmp, pArg);
        sub_8256AE10(p, pTmp, 0);
        *(void**)p = Vtbl_820CA438;
        *(void**)(p + 0x70) = Vtbl_820CA41C;
        *(float*)(p + 0x74) = *(float*)(Glob_82C63B9C + 0x10);
        *(void**)p = Vtbl_820CA438;
        ContainerClear_82570478(tmp + 0x3C);
        ContainerClear_82570130(tmp + 0x30);
        sub_8213BFF8(tmp, 1, 0);
    }
    pNew = p;
    char out[0x10];
    sub_82570DB0(out, pThis + 0x24, &pNew);
    return p;
}

extern void sub_827102D0(void* pObj, void* pTable, int nFlags);
extern char Glob_831A4680[];
extern int g_n831A4BD8;
extern char Vtbl_820CA464[];
extern char Vtbl_820CA444[];
extern char Vtbl_820CA44C[];
extern char Glob_82080E3C[];

// retail 8256F2B0 (PROVISIONAL name): same as ST_cInterface_CreateEntry but builds the other entry class (vtable
// 820CA464, extra sub-object at +0x70) and forwards a second argument to the base constructor.
void* ST_cInterface_CreateEntryEx(char* pThis, void* pArg, void* pArg2)
{
    void* pNew = 0;
    if (*(char*)(XL_SingletonInstance_821FA3D8() + 0x6BD) == 0)
        return 0;
    if (sub_8256BFC0(pThis + 0x30, pArg) == 0)
        return 0;
    char* p = (char*)sub_82381650(0x80, 0x23, s_ST_cInterface_File, 0x56);
    if (p)
    {
        char tmp[0x50];
        void* pTmp = sub_8256EFA8(tmp, pArg);
        sub_8256AE10(p, pTmp, (int)pArg2);
        char* pSub = p + 0x70;
        *(void**)p = Vtbl_820CA464;
        *(int*)(pSub + 8) = 1;
        *(void**)(pSub + 4) = Glob_82080E3C;
        *(void**)pSub = Vtbl_820CA444;
        *(void**)(pSub + 4) = Vtbl_820CA44C;
        *(float*)(pSub + 0xC) = *(float*)(Glob_82C63B9C + 0x10);
        if (*(int*)Glob_831A4680 != g_n831A4BD8)
            sub_827102D0(pSub + 4, Glob_831A4680, -0x8000);
        *(void**)p = Vtbl_820CA464;
        ContainerClear_82570478(tmp + 0x3C);
        ContainerClear_82570130(tmp + 0x30);
        sub_8213BFF8(tmp, 1, 0);
    }
    pNew = p;
    char out[0x10];
    sub_82570DB0(out, pThis + 0x24, &pNew);
    return p;
}

// retail 8256B4E0: destructor body of the entry object ST_cInterface_CreateEntryEx builds (vtables 820CA444 / 820CA44C). Releases the
// +4 sub-object's list registration, then resets both vtables to the base ones (820CA414 / 82080E3C).
extern void sub_827101E0(void* pList, void* pArg);
extern char Vtbl_820CA414[];
void Dtor_8256B4E0(void* pThis)
{
    char* p = (char*)pThis;
    *(void**)p = Vtbl_820CA444;
    *(void**)(p + 4) = Vtbl_820CA44C;
    sub_827101E0(p + 4, Glob_831A4680);
    *(void**)(p + 4) = Glob_82080E3C;
    *(void**)p = Vtbl_820CA414;
}

extern char g_Glob_820C9F50[]; // retail 820C9F50 (data object)
extern char g_Glob_82C63C18[]; // retail 82C63C18 (data object)
extern unsigned g_n831A4680;   // retail 831A4680
extern char* sub_8254C568();   // retail 8254C568 (here: result consumed as an object address, +8 float updated)

// retail 8256AB30: vtable 820CA464 slot 3 - returns the address of the data object at 820C9F50 (PROVISIONAL name)
void* ST_cInterface_Slot3_8256AB30()
{
    return g_Glob_820C9F50;
}

// retail 8256B540: vtable 820CA44C slot 5 - when the key equals the global at 831A4680, adds the float to the field at +8 of the object returned by 8254C568 (PROVISIONAL name)
void ST_cInterface_Slot5_8256B540(void* pThis, unsigned* pKey, float fValue)
{
    if (*pKey == g_n831A4680)
    {
        char* p = sub_8254C568();
        *(float*)(p + 8) = fValue + *(float*)(p + 8);
    }
}

// retail 8256F078: vtable 820CA434 slot 0 - returns the address of the data object at 82C63C18 (PROVISIONAL name)
void* ST_cInterface_Slot0_8256F078()
{
    return g_Glob_82C63C18;
}
