// Destructors of small pooled arrays (vptr reset to the generic base vtable 820E5958; the storage is returned to the
// calling thread's pool allocator unless the capacity word has its top bit set = static storage). PROVISIONAL names.
class cThreadPool;
extern void sub_8294E7F0(cThreadPool* pPool, void* pBlock, unsigned nSize, int nType); // retail 8294E7F0 (pool free)
extern __declspec(thread) cThreadPool* t_pThreadPool; // TLS slot 1 (offset 4)
extern char Vtbl_820E5958[]; // retail 820E5958

// retail 8295BDF0: elements of 32 bytes
void PooledArrayDtor_8295BDF0(char* pThis)
{
    unsigned nCapacity = *(unsigned*)(pThis + 0x14);
    if (!(nCapacity & 0x80000000))
        sub_8294E7F0(t_pThreadPool, *(void**)(pThis + 0xC), nCapacity << 5, 0x14);
    *(char**)pThis = Vtbl_820E5958;
}
