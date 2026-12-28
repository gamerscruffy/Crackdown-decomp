// hkConvexPieceMeshShape serialization (Havok 4.x), raw-offset style. PROVISIONAL name from the "CvxPieceMesh"
// string (8204798C). The shape owns a stream object at +0x10 holding three int arrays (data/size/capacity|flags).

extern const char Glob_8204798C[]; // "CvxPieceMesh"
extern const char Glob_82047984[]; // "Stream"
extern const char Glob_82047978[]; // member name (value at +0x14)

typedef void (*PFN_PmArr)(void* pThis, const char* pName, int nFlag, void* pData, int nUsedBytes, int nCapBytes);

static void ReportIntArray(char* pVisitor, char* pStream, int nDataOff)
{
    unsigned nCap = *(unsigned*)(pStream + nDataOff + 8);
    if (!(nCap & 0x80000000))
    {
        ((PFN_PmArr)(*(void***)pVisitor)[1])(pVisitor, Glob_82047984, 1, *(void**)(pStream + nDataOff),
            *(int*)(pStream + nDataOff + 4) << 2, (int)(nCap << 2));
    }
}

// retail 8295A0C0
void hkConvexPieceMeshShape_Accept_8295A0C0(char* pThis, char* pVisitor)
{
    ((void (*)(void*, const char*, int, void*))(*(void***)pVisitor)[0])(pVisitor, Glob_8204798C, 1, pThis);
    ReportIntArray(pVisitor, *(char**)(pThis + 0x10), 0x14);
    ReportIntArray(pVisitor, *(char**)(pThis + 0x10), 0x20);
    ReportIntArray(pVisitor, *(char**)(pThis + 0x10), 0x08);
    ((void (*)(void*, const char*, int, int))(*(void***)pVisitor)[2])(pVisitor, Glob_82047978, 1, *(int*)(pThis + 0x14));
    ((void (*)(void*))(*(void***)pVisitor)[5])(pVisitor);
}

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

extern void* g_vtbl_82047948[];

// retail 82959C28 (PROVISIONAL name): destructor
void hkConvexPieceMeshShape_Dtor_82959C28(char* pThis)
{
    *(void**)pThis = g_vtbl_82047948;
    char* p14 = *(char**)(pThis + 0x14);
    if (p14)
        ((hkRefCounted*)p14)->removeReference();
    char* p10 = *(char**)(pThis + 0x10);
    ((hkRefCounted*)p10)->removeReference();
    *(void**)pThis = g_vtbl_820E5958;
}
