// Kynapse (Kynogon) AI middleware: the create functions its metaclass registrars are handed (retail
// StaticInit_Call_* passes the class name and the function's address). PROVISIONAL names: "Create", and every
// member; the class names are retail's strings. Filters.
#include <stddef.h>

extern "C" void* sub_82185520(size_t nSize); // Kynapse's allocator (retail 82185520)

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
