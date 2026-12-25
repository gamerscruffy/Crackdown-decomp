// rtw\depts\prog\libraries\shared\rwlegacy\tool\fsyst\xenon\rtfsxenon.cpp
// RenderWare file system, Xbox 360 device list. Raw-offset style: the device record is not modeled.

extern char Glob_820C7780[]; // retail 820C7780: "xbox"
extern char Glob_820C777C[]; // retail 820C777C: device type string
extern char Glob_820C7828[]; // retail 820C7828: this file's path string
extern char Glob_82D990E8[]; // retail 82D990E8: last device record
extern char Glob_82D990EC[]; // retail 82D990EC: device list head
extern char Glob_82D990F0[]; // retail 82D990F0
extern char Glob_82D990F4[]; // retail 82D990F4: device count
extern char Glob_82D990F8[]; // retail 82D990F8
extern char Glob_82D99100[]; // retail 82D99100
extern char Glob_82D9910C[]; // retail 82D9910C: lock (initialized by 82B672E4)

extern void sub_82B672E4(void* pLock);
extern char* sub_8254C270();
extern int sub_8254B178();
extern int sub_8254B1D8(void* pDevice);

// retail 8254A2A8 PROVISIONAL name: initializes the device list and registers the default "xbox" device.
void rtfsxenon_InitDevices_8254A2A8()
{
    *(int*)Glob_82D990F4 = 0;
    *(int*)Glob_82D990F0 = -1;
    *(int*)Glob_82D99100 = 0;
    *(char**)Glob_82D990E8 = 0;
    *(char**)Glob_82D990EC = 0;
    sub_82B672E4(Glob_82D9910C);
    *(int*)Glob_82D990F8 = 1;
    char* pDevice = sub_8254C270();
    if (pDevice != 0 && sub_8254B178() != 0)
    {
        if (sub_8254B1D8(pDevice + 0x50) == 0)
        {
            void (*pfnInit)(void*) = *(void (**)(void*))(pDevice + 0x20);
            if (pfnInit != 0)
                pfnInit(pDevice + 0x50);
            *(char**)Glob_82D990E8 = pDevice;
            *(char**)pDevice = *(char**)Glob_82D990EC;
            *(int*)Glob_82D990F4 = *(int*)Glob_82D990F4 + 1;
            *(char**)Glob_82D990EC = pDevice;
        }
    }
}

extern void* g_pfnUnknown82D07E30; // retail 82D07E30: allocator callback
extern void* g_pfnUnknown82D07E38; // retail 82D07E38: free callback
extern void* sub_82380E50(unsigned nSize, unsigned nAlign, int nMemType, int bZero, int nCtor, const char* szFile, int nLine);
extern void sub_82ABDE40(void* p, int nValue, unsigned nSize);
extern int sub_8254B648(char* pDevice);
extern void sub_8254B9E8(), sub_8254BB60(), sub_8254BDF0();
extern void sub_8254C028(), sub_8254C090(), sub_8254C1B8(), sub_8254C1F8();
extern char* sub_8254B9A0(char* pDevice, unsigned nIndex);
extern void sub_8254B9D0(char* pDevice);
extern void sub_8254BB48(char* pSlot);
extern int sub_8254C1A0(char* pSlot);
extern int sub_8254B8F0(unsigned* pSlot);

// retail 8254C270 PROVISIONAL name: creates the "xbox" file system device (0x5C bytes + 0x14 slots of 0x60) unless it
// already exists.
char* sub_8254C270()
{
    if (sub_8254B1D8(Glob_820C7780) != 0)
        return 0;
    char* pDevice = (char*)sub_82380E50(0x5C, 0, 3, 0, 0, Glob_820C7828, 0x2CE);
    *(void**)(pDevice + 0x2C) = (void*)sub_8254BB48;
    *(void**)(pDevice + 0x14) = (void*)sub_8254B9A0;
    *(void**)(pDevice + 0x18) = (void*)sub_8254B9D0;
    *(void**)(pDevice + 0x28) = (void*)sub_8254B9E8;
    *(void**)(pDevice + 0x30) = (void*)sub_8254BB60;
    *(void**)(pDevice + 0x34) = (void*)sub_8254BDF0;
    *(void**)(pDevice + 0x38) = (void*)sub_8254C028;
    *(void**)(pDevice + 0x3C) = (void*)sub_8254C090;
    *(void**)(pDevice + 0x40) = (void*)sub_8254C1A0;
    *(void**)(pDevice + 0x44) = (void*)sub_8254B8F0;
    *(void**)(pDevice + 0x48) = (void*)sub_8254C1B8;
    *(void**)(pDevice + 0x4C) = (void*)sub_8254C1F8;
    char* pSlots = (*(char* (**)(int))&g_pfnUnknown82D07E30)(0x780);
    sub_82ABDE40(pSlots, 0, 0x780);
    *(char**)(pDevice + 0x58) = pSlots;
    char* pSlot = pSlots + 0x58;
    for (int i = 0x14; i != 0; --i)
    {
        *(char**)(pSlot - 0x20) = pDevice;
        *(int*)pSlot = 0;
        pSlot += 0x60;
    }
    if (sub_8254B648(pDevice) == 1)
        return pDevice;
    (*(void (**)(void*))&g_pfnUnknown82D07E38)(*(void**)(pDevice + 0x58));
    (*(void (**)(void*))&g_pfnUnknown82D07E38)(pDevice);
    return 0;
}
