// Hand-decompiled small functions, batch 5 (PROVISIONAL names).

struct IEmbedded { virtual void v0(); virtual void v1(); virtual void Reset(); };
struct ResetPair {
    char pad0[0x28];
    IEmbedded m_a;          // 0x28
    char pad1[0x58 - 0x28 - sizeof(IEmbedded)];
    IEmbedded m_b;          // 0x58
    char pad2[0x200 - 0x58 - sizeof(IEmbedded)];
    char m_flag;            // 0x200
};
void ResetEmbeddedPair(ResetPair* p) // retail 823E9B78
{
    p->m_a.Reset();
    p->m_b.Reset();
    p->m_flag = 0;
}

struct ILazyHandle { char pad[8]; };
extern unsigned Create_826B3338(void* arg);
void EnsureHandle(unsigned* p) // retail 8293C198
{
    if (*p == 0) {
        *p = Create_826B3338(p + 2);
    }
}

struct IRef { virtual void v0(); virtual void v1(); virtual void AddRef(); virtual void Release(); };
struct RefHolder : IRef { int m_target; };
void SetTarget(RefHolder* p, int v) // retail 821F6EC8
{
    if (v != p->m_target) {
        if (p->m_target != 0) {
            p->Release();
        }
        p->m_target = v;
        if (v != 0) {
            p->AddRef();
        }
    }
}

struct IFlagsQuery { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual unsigned char Query(); };
struct FlagsOwner { char pad[0x28]; IFlagsQuery* m_q; };
bool QueryUnlessFlagged(FlagsOwner* p) // retail 8257F520 (vtable slot 49 = +0xc4)
{
    IFlagsQuery* q = p->m_q;
    if ((*(unsigned char*)((char*)q + 0x1551) & 0x10) != 0) {
        return false;
    }
    return (q->Query() == 0) ^ 1;
}

struct RcObj { void** vtbl; short m_count; short m_refs; };
void ReleaseRcMember(char* p) // retail 82527260 (member at +0x880 holds a manually refcounted object)
{
    RcObj* o = *(RcObj**)(p + 0x880);
    if (o != 0) {
        if (o->m_count != 0) {
            short n = o->m_refs - 1;
            o->m_refs = n;
            if (n == 0) {
                ((void (*)(RcObj*, int))o->vtbl[0])(o, 1);
            }
        }
        *(RcObj**)(p + 0x880) = 0;
    }
}

struct HandleSlot { int pad; int m_handle; };
extern HandleSlot g_HandleSlot_82C62B20;
extern char g_Flag_82DE3F49;
extern void CloseHandle_82742480(int h);
void CloseGlobalHandle() // retail 825067F0
{
    int invalid = g_HandleSlot_82C62B20.m_handle == -1;
    if ((invalid ^ 1) && g_HandleSlot_82C62B20.m_handle != -1) {
        CloseHandle_82742480(g_HandleSlot_82C62B20.m_handle);
        g_HandleSlot_82C62B20.m_handle = -1;
    }
    g_Flag_82DE3F49 = 0;
}
