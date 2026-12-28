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

// retail 8295EEE0: vtable 82047E94 slot 3 (PROVISIONAL name): asks the height field, adding this shape's radius.
void hkTriSampledHeightFieldCollection_Slot3_8295EEE0(const char* pThis, float fTolerance)
{
    void* pField = *(void* const*)(pThis + 0x10);
    (*(void (**)(void*, float))(*(char**)pField + 0xC))(pField, *(const float*)(pThis + 0x14) + fTolerance);
}

// retail 8295EF00: vtable 82047E94 slot 9 (PROVISIONAL name): the key after nKey.
unsigned int hkTriSampledHeightFieldCollection_Slot9_8295EF00(const char* pThis, unsigned int nKey)
{
    if (!(nKey & 1))
        return nKey | 1;
    const char* pField = *(const char* const*)(pThis + 0x10);
    int nZ = ((nKey >> 1) & 0x7FFF) + 1;
    int nX = nKey >> 16;
    if (nZ == *(const int*)(pField + 0xC) - 1)
    {
        ++nX;
        nZ = 0;
        if (nX == *(const int*)(pField + 0x10) - 1)
            return 0xFFFFFFFF;
    }
    return ((nX << 15) + nZ) << 1;
}
