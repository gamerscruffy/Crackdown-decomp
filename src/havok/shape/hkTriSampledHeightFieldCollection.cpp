// hkcollide/shape/heightfield/hkTriSampledHeightFieldCollection.cpp (owner evidenced by the class registration for
// vtable 82047E94).

extern void* g_vtbl_820E5958[]; // hkBaseObject vtable

struct hkRefCounted
{
    virtual void DeleteThis(int nFlags);
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;

    __forceinline void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            --m_referenceCount;
            if (m_referenceCount == 0)
                DeleteThis(1);
        }
    }
};

extern void* g_vtbl_82047E94[];

// retail 8295EFA0 (PROVISIONAL name): destructor
void hkTriSampledHeightFieldCollection_Dtor_8295EFA0(char* pThis)
{
    *(void**)pThis = g_vtbl_82047E94;
    char* p10 = *(char**)(pThis + 0x10);
    ((hkRefCounted*)p10)->removeReference();
    *(void**)pThis = g_vtbl_820E5958;
}
