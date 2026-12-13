// Destructor thunks (registered with atexit) of the cString[N] part-name arrays: destroy elements last to first.
// Each element: free the heap buffer when capacity >= 8, then reset to the empty small string. PROVISIONAL names.
extern void StaticCall_82380BC0(void* pTemp, void* pBuf, int n); // retail 82380BC0 (deallocate via cAllocator)
extern void StaticCall_82380C78(void* pTemp); // retail 82380C78
struct PartNameElem { union { char* m_Ptr; short m_Chars; }; char pad[12]; unsigned m_Len; unsigned m_Cap; }; // string +4

extern char g_PartNames_82DEBFB8[]; // retail 82DEBFB8
extern char g_PartNames_83082E38[]; // retail 83082E38
extern char g_PartNames_830CCAE0[]; // retail 830CCAE0
extern char g_PartNames_830CE8C0[]; // retail 830CE8C0
extern char g_PartNames_835D8978[]; // retail 835D8978

void StaticDtorArray_82B52110() // retail 82B52110
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_835D8978 + 0xABC);
    int n = 97;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B528E8() // retail 82B528E8
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_82DEBFB8 + 0xC8);
    int n = 6;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B5C880() // retail 82B5C880
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_83082E38 + 0x250);
    int n = 20;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B63188() // retail 82B63188
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830CCAE0 + 0x1DE0);
    int n = 272;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

void StaticDtorArray_82B63200() // retail 82B63200
{
    PartNameElem* p = (PartNameElem*)(g_PartNames_830CE8C0 + 0x1DC4);
    int n = 271;
    do {
        p = (PartNameElem*)((char*)p - 0x1C);
        if (p->m_Cap >= 8 && p->m_Ptr != 0)
        {
            char tmp[0x40];
            StaticCall_82380BC0(tmp, p->m_Ptr, 0);
            StaticCall_82380C78(tmp);
        }
        n--;
        p->m_Cap = 7;
        p->m_Len = 0;
        p->m_Chars = 0;
    } while (n >= 0);
}

