// Scalar deleting destructors of vtable-only classes that free through the plain global operator delete (retail 82381778)
// without a null check (PROVISIONAL class names). Retail keeps operator delete out of line, so it is declared extern.
#include "fundamental/Memory.h"
extern void sub_82381778(void* p); // retail 82381778 = operator_delete

struct cPlainVirtual_827272F0 // retail 827272F0
{
    virtual ~cPlainVirtual_827272F0() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_827272F0* NewPlainVirtual_827272F0() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_827272F0; }

struct cPlainVirtual_827400B8 // retail 827400B8
{
    virtual ~cPlainVirtual_827400B8() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_827400B8* NewPlainVirtual_827400B8() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_827400B8; }

#pragma optimize("s", on)
struct cPlainVirtual_8274CCF0 // retail 8274CCF0
{
    virtual ~cPlainVirtual_8274CCF0() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_8274CCF0* NewPlainVirtual_8274CCF0() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_8274CCF0; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_827CB3F0 // retail 827CB3F0
{
    virtual ~cPlainVirtual_827CB3F0() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_827CB3F0* NewPlainVirtual_827CB3F0() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_827CB3F0; }
#pragma optimize("", on)

struct cPlainVirtual_8292D538 // retail 8292D538
{
    virtual ~cPlainVirtual_8292D538() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_8292D538* NewPlainVirtual_8292D538() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_8292D538; }

struct cPlainVirtual_8292FAA0 // retail 8292FAA0
{
    virtual ~cPlainVirtual_8292FAA0() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_8292FAA0* NewPlainVirtual_8292FAA0() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_8292FAA0; }

#pragma optimize("s", on)
struct cPlainVirtual_82957CA0 // retail 82957CA0
{
    virtual ~cPlainVirtual_82957CA0() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_82957CA0* NewPlainVirtual_82957CA0() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_82957CA0; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_8296E238 // retail 8296E238
{
    virtual ~cPlainVirtual_8296E238() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_8296E238* NewPlainVirtual_8296E238() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_8296E238; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_829807D0 // retail 829807D0
{
    virtual ~cPlainVirtual_829807D0() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_829807D0* NewPlainVirtual_829807D0() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_829807D0; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_8298D7F0 // retail 8298D7F0
{
    virtual ~cPlainVirtual_8298D7F0() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_8298D7F0* NewPlainVirtual_8298D7F0() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_8298D7F0; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_829D3070 // retail 829D3070
{
    virtual ~cPlainVirtual_829D3070() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_829D3070* NewPlainVirtual_829D3070() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_829D3070; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_829DD298 // retail 829DD298
{
    virtual ~cPlainVirtual_829DD298() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_829DD298* NewPlainVirtual_829DD298() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_829DD298; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_829DE830 // retail 829DE830
{
    virtual ~cPlainVirtual_829DE830() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_829DE830* NewPlainVirtual_829DE830() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_829DE830; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_829E64B8 // retail 829E64B8
{
    virtual ~cPlainVirtual_829E64B8() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_829E64B8* NewPlainVirtual_829E64B8() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_829E64B8; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_829F9F18 // retail 829F9F18
{
    virtual ~cPlainVirtual_829F9F18() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_829F9F18* NewPlainVirtual_829F9F18() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_829F9F18; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_829FC160 // retail 829FC160
{
    virtual ~cPlainVirtual_829FC160() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_829FC160* NewPlainVirtual_829FC160() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_829FC160; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_82A12120 // retail 82A12120
{
    virtual ~cPlainVirtual_82A12120() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_82A12120* NewPlainVirtual_82A12120() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_82A12120; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_82A1E8D8 // retail 82A1E8D8
{
    virtual ~cPlainVirtual_82A1E8D8() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_82A1E8D8* NewPlainVirtual_82A1E8D8() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_82A1E8D8; }
#pragma optimize("", on)

#pragma optimize("s", on)
struct cPlainVirtual_82A3F0D8 // retail 82A3F0D8
{
    virtual ~cPlainVirtual_82A3F0D8() {}
    static void operator delete(void* p) { sub_82381778(p); }
};
cPlainVirtual_82A3F0D8* NewPlainVirtual_82A3F0D8() { return new((eMemType)0, "cPlainVirtual", 0) cPlainVirtual_82A3F0D8; }
#pragma optimize("", on)
