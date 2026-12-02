// Hand-decompiled small functions, batch 3 (PROVISIONAL names).

extern void InnerRelease_82745F90(void* inner);
extern void MemFree_82AB81A0(void* p);
void StateHolderReset(char* p) // retail 82718388
{
    if (*(unsigned*)(p + 0x30) == 2) {
        InnerRelease_82745F90(p + 0x3c);
    }
    if (*(unsigned*)(p + 0x58) != 0) {
        MemFree_82AB81A0(*(void**)(p + 0x58));
        *(unsigned*)(p + 0x58) = 0;
    }
    *(unsigned*)(p + 0x30) = 0;
}

struct IVirtBase { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void Slot8(); };
extern void Destroy_82161760(unsigned* p);
void ConditionalDestroy(unsigned* p) // retail 8252A9A0 (virtual slot 8 = +0x20)
{
    if (p[1] != 0) {
        (*(void (**)(unsigned*))(*(char**)p + 0x20))(p);
        Destroy_82161760(p);
    }
}

extern void AddRef_826ACC90(unsigned p);
// Not byte-matched: retail (LTCG) keeps the out pointer in a volatile register across the call.
void GetMember3080AddRef(char* p, unsigned* out) // retail 826B3A18
{
    unsigned v = *(unsigned*)(p + 0x3080);
    if (v != 0) {
        AddRef_826ACC90(v);
    }
    *out = v;
}

extern unsigned g_Current_82D09DB8;
extern void Clear_829387E8(unsigned x);
extern void Release_826ACD08(unsigned h);
void ReleaseHandle(unsigned* h) // retail 8293C3F0
{
    if (*h != 0) {
        if (g_Current_82D09DB8 == *h) {
            Clear_829387E8(0);
        }
        Release_826ACD08(*h);
    }
    *h = 0;
}

extern unsigned g_Flag_82DE42A8;
extern void Begin_824C64F0();
extern void Process_824C6380(void* owner, void* data, int count);
void ProcessTables(char* p) // retail 824BB100
{
    Begin_824C64F0();
    if (g_Flag_82DE42A8 != 0) {
        Process_824C6380(p, p + 0x1bd4, 10);
        Process_824C6380(p, p + 0x1bfc, 6);
    }
}
