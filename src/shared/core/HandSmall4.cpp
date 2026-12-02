// Hand-decompiled small functions, batch 4 (PROVISIONAL names).

struct CallbackHolder { char pad[0x1c]; void (*m_callback)(); };
void InvokeAndClearCallback(CallbackHolder* p) // retail 822DF1A0
{
    if (p->m_callback != 0) {
        p->m_callback();
        p->m_callback = 0;
    }
}

struct RangePair { int pad; int m_a; int m_b; };
int SetRangeEnd(RangePair* p, int v, int unused, ...) // retail 82A9B068 (variadic: retail spills r6-r10)
{
    p->m_a = v;
    if (p->m_b == v) {
        return v;
    }
    p->m_b = v;
    return v;
}

struct IStream2 { virtual void v0(); virtual void Write(void* data, int size); };
void WriteTwoFields(char* obj, IStream2* s) // retail 8241EB48
{
    s->Write(obj + 4, 1);
    s->Write(obj + 8, 8);
}

struct IRelease1 { virtual void v0(); virtual void Release(); };
extern void FreeBuffer_82742480(void* buf);
void ReleaseOwnerAndBuffer(unsigned* p) // retail 823C5F08
{
    if (p[0] != 0) {
        ((IRelease1*)p[0])->Release();
        p[0] = 0;
    }
    if (p[0x70] != 0) {
        FreeBuffer_82742480((void*)p[0x70]);
    }
}
