// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Filters.
#include <stddef.h>

extern void* sub_82185520(unsigned int nSize); // Kynapse's allocator (retail 82185520)

// Base of CUnconditionalFilter; PROVISIONAL name; constructor 82A1CF58 (not decompiled yet), size 0x8 as far as known.
class CUnconditionalFilterBase
{
public:
    CUnconditionalFilterBase(void* pParam);
    virtual void Unknown00();

    unsigned char m_Unknown04[0x8 - 4];
};

class CUnconditionalFilter : public CUnconditionalFilterBase
{
public:
    CUnconditionalFilter(void* pParam) : CUnconditionalFilterBase(pParam)
    {
    }
    virtual void Unknown00(); // slot 0, not identified
    void* operator new(size_t nSize) throw() { return sub_82185520(nSize); }
    static CUnconditionalFilter* Create(void* pParam);

};

// retail 82A1FCA8
CUnconditionalFilter* CUnconditionalFilter::Create(void* pParam)
{
    return new CUnconditionalFilter(pParam);
}

extern "C" void (*g_pKynapseFree)(void* p); // retail PTR_sub_82A1BE18 slot at 82BA2BFC
// retail 82A1CF58: CUnconditionalFilterBase constructor body; keeps a heap copy of the name string at +4 (0 when no name is given).
extern "C" void* sub_82A1CF58(void* pThis, const char* pName)
{
    char* p = (char*)pThis;
    *(unsigned*)p = 0x82053F28;
    if (!pName)
    {
        *(void**)(p + 4) = 0;
    }
    else
    {
        const char* q = pName;
        while (*q++) {}
        char* pCopy = (char*)sub_82185520((size_t)(q - pName));
        *(char**)(p + 4) = pCopy;
        char c;
        do
        {
            c = *pName++;
            *pCopy++ = c;
        } while (c);
    }
    return pThis;
}

// retail 82A1D080: CUnconditionalFilterBase destructor body; sets the intermediate vtable, frees the owned buffer at +4, then the root vtable.
extern "C" void sub_82A1D080(void* pThis)
{
    char* p = (char*)pThis;
    *(unsigned*)p = 0x82053F28;
    if (*(void**)(p + 4))
        g_pKynapseFree(*(void**)(p + 4));
    *(unsigned*)p = 0x8207CAEC;
}

// retail 82A1FC40 scalar deleting destructor (PROVISIONAL free-function form; vtable 82054220 is the one CUnconditionalFilter::Create stores)
void* CUnconditionalFilter_DeletingDtor(void* pThis, unsigned nFlags)
{
    *(unsigned*)pThis = 0x82054220;
    sub_82A1D080(pThis);
    if (nFlags & 1)
        g_pKynapseFree(pThis);
    return pThis;
}

// retail 82A1F758 (PROVISIONAL name): returns the class key (retail 82D23250) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CFrustumFilter_GetClassKey_82A1F758()
{
    return (const void*)0x82D23250;
}

// retail 82A1FC30 (PROVISIONAL name): returns the class key (retail 82D23364) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CUnconditionalFilter_GetClassKey_82A1FC30()
{
    return (const void*)0x82D23364;
}

// retail 82A1FD88 (PROVISIONAL name): returns the class key (retail 82D23478) the Kynapse property lookups use; free-function form (class layout not modelled here)
const void* CDistanceFilter_GetClassKey_82A1FD88()
{
    return (const void*)0x82D23478;
}
