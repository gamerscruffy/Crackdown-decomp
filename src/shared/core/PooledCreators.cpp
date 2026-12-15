#pragma optimize("s", on)
// Pooled object factories (PROVISIONAL names): allocate a block of fixed size from the global pool allocator (82D1AEE8,
// Not byte-matched: retail compares the initialiser result with cr0 (ours uses cr6) around the +8 adjustment.
// virtual slot 4), stamp the size at +4, run the instantiation's initialiser and return the object past its 8-byte header.
class cPoolAllocator { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual char* Alloc(int nSize, int nTag); };
extern cPoolAllocator* g_pPoolAllocator_82D1AEE8; // retail 82D1AEE8

extern char* PooledInit_829DE020(char* pBlock, void* pArg); // retail 829DE020
extern char* PooledInit_829DE308(char* pBlock, void* pArg); // retail 829DE308
extern char* PooledInit_829DE980(char* pBlock, void* pArg); // retail 829DE980
extern char* PooledInit_829DFA68(char* pBlock, void* pArg); // retail 829DFA68
extern char* PooledInit_829E0AB0(char* pBlock, void* pArg); // retail 829E0AB0
extern char* PooledInit_829E19E0(char* pBlock, void* pArg); // retail 829E19E0
extern char* PooledInit_829E2880(char* pBlock, void* pArg); // retail 829E2880
extern char* PooledInit_829E36A0(char* pBlock, void* pArg); // retail 829E36A0
extern char* PooledInit_829E3BE0(char* pBlock, void* pArg); // retail 829E3BE0
extern char* PooledInit_829E4CD8(char* pBlock, void* pArg); // retail 829E4CD8
extern char* PooledInit_829E5358(char* pBlock, void* pArg); // retail 829E5358
extern char* PooledInit_829E5950(char* pBlock, void* pArg); // retail 829E5950
extern char* PooledInit_829E5E40(char* pBlock, void* pArg); // retail 829E5E40
extern char* PooledInit_829FAD80(char* pBlock, void* pArg); // retail 829FAD80
extern char* PooledInit_829FB900(char* pBlock, void* pArg); // retail 829FB900

char* PooledCreate_829DE0B0(void* pArg) // retail 829DE0B0
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(80, 50);
    *(short*)(pBlock + 4) = 80;
    char* pObj = PooledInit_829DE020(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829DE588(void* pArg) // retail 829DE588
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(52, 50);
    *(short*)(pBlock + 4) = 52;
    char* pObj = PooledInit_829DE308(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829DEC50(void* pArg) // retail 829DEC50
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(72, 50);
    *(short*)(pBlock + 4) = 72;
    char* pObj = PooledInit_829DE980(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829DFCC8(void* pArg) // retail 829DFCC8
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(72, 50);
    *(short*)(pBlock + 4) = 72;
    char* pObj = PooledInit_829DFA68(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829E0D90(void* pArg) // retail 829E0D90
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(60, 50);
    *(short*)(pBlock + 4) = 60;
    char* pObj = PooledInit_829E0AB0(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829E1C58(void* pArg) // retail 829E1C58
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(60, 50);
    *(short*)(pBlock + 4) = 60;
    char* pObj = PooledInit_829E19E0(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829E2B70(void* pArg) // retail 829E2B70
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(64, 50);
    *(short*)(pBlock + 4) = 64;
    char* pObj = PooledInit_829E2880(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829E38B8(void* pArg) // retail 829E38B8
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(60, 50);
    *(short*)(pBlock + 4) = 60;
    char* pObj = PooledInit_829E36A0(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829E3EE0(void* pArg) // retail 829E3EE0
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(60, 50);
    *(short*)(pBlock + 4) = 60;
    char* pObj = PooledInit_829E3BE0(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829E4E28(void* pArg) // retail 829E4E28
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(44, 50);
    *(short*)(pBlock + 4) = 44;
    char* pObj = PooledInit_829E4CD8(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829E5518(void* pArg) // retail 829E5518
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(44, 50);
    *(short*)(pBlock + 4) = 44;
    char* pObj = PooledInit_829E5358(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829E5D30(void* pArg) // retail 829E5D30
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(56, 14);
    *(short*)(pBlock + 4) = 56;
    char* pObj = PooledInit_829E5950(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829E6030(void* pArg) // retail 829E6030
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(56, 14);
    *(short*)(pBlock + 4) = 56;
    char* pObj = PooledInit_829E5E40(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829FAF58(void* pArg) // retail 829FAF58
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(48, 50);
    *(short*)(pBlock + 4) = 48;
    char* pObj = PooledInit_829FAD80(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

char* PooledCreate_829FC0B8(void* pArg) // retail 829FC0B8
{
    char* pBlock = g_pPoolAllocator_82D1AEE8->Alloc(68, 50);
    *(short*)(pBlock + 4) = 68;
    char* pObj = PooledInit_829FB900(pBlock, pArg);
    return pObj != 0 ? pObj + 8 : 0;
}

