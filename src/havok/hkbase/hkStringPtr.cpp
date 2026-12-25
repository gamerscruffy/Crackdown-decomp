// hkStringPtr (Havok 4.x) deleting destructor, raw style. PROVISIONAL owner name from the existing comment in
// hkVisualDebugger.cpp (sub_829F1B88 is its string-member destructor). Object = pointer to counted string (count at -4 of data).
extern void sub_8294E0C0(void* pCountedString); // retail 8294E0C0 (frees a counted string buffer when its count drops below 0)
extern void** g_pUnknown82D1AEE8;               // retail 82D1AEE8: the Havok allocator (vslot 5 free(ptr, size, type))

// retail 829F1B88
void sub_829F1B88(void* pString, int nFlags)
{
    char* pThis = (char*)pString;
    char* pBuf = *(char**)pThis - 0xC;
    int nCount = *(int*)(pBuf + 8) - 1;
    *(int*)(pBuf + 8) = nCount;
    if (nCount < 0)
        sub_8294E0C0(pBuf);
    if (nFlags & 1)
        ((void (*)(void*, void*, int, int))(*(void***)g_pUnknown82D1AEE8)[5])(g_pUnknown82D1AEE8, pThis, 4, 0x13);
}
