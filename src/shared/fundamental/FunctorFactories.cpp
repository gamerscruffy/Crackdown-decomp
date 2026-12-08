// Heap-allocated callback objects built by the functor factory templates (PROVISIONAL grouping and names).
// Each factory allocates a 16-byte object (vtable, int, 64-bit payload) from the script pool; the vtables are
// provisional single-slot stand-ins since only their addresses matter here.
#include "Memory.h"
#include "FunctorFactories.h"
using namespace Fun_Runtime;

struct sFunctor_82177E18 { sFunctor_82177E18(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82177E18* MakeFunctor_82177E18(int nTarget, __int64 nPayload) // retail 82177E18
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82177E18(nTarget, nPayload);
}

struct sFunctor_82177E88 { sFunctor_82177E88(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82177E88* MakeFunctor_82177E88(int nTarget, __int64 nPayload) // retail 82177E88
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82177E88(nTarget, nPayload);
}

struct sFunctor_82177EF8 { sFunctor_82177EF8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82177EF8* MakeFunctor_82177EF8(int nTarget, __int64 nPayload) // retail 82177EF8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_82177EF8(nTarget, nPayload);
}

struct sFunctor_82177F68 { sFunctor_82177F68(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82177F68* MakeFunctor_82177F68(int nTarget, __int64 nPayload) // retail 82177F68
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82177F68(nTarget, nPayload);
}

struct sFunctor_82177FD8 { sFunctor_82177FD8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82177FD8* MakeFunctor_82177FD8(int nTarget, __int64 nPayload) // retail 82177FD8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_82177FD8(nTarget, nPayload);
}

struct sFunctor_82178048 { sFunctor_82178048(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178048* MakeFunctor_82178048(int nTarget, __int64 nPayload) // retail 82178048
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x4a) sFunctor_82178048(nTarget, nPayload);
}

struct sFunctor_821780B8 { sFunctor_821780B8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821780B8* MakeFunctor_821780B8(int nTarget, __int64 nPayload) // retail 821780B8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821780B8(nTarget, nPayload);
}

struct sFunctor_82178128 { sFunctor_82178128(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178128* MakeFunctor_82178128(int nTarget, __int64 nPayload) // retail 82178128
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82178128(nTarget, nPayload);
}

struct sFunctor_82178198 { sFunctor_82178198(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178198* MakeFunctor_82178198(int nTarget, __int64 nPayload) // retail 82178198
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_82178198(nTarget, nPayload);
}

struct sFunctor_82178208 { sFunctor_82178208(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178208* MakeFunctor_82178208(int nTarget, __int64 nPayload) // retail 82178208
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_82178208(nTarget, nPayload);
}

struct sFunctor_82178278 { sFunctor_82178278(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178278* MakeFunctor_82178278(int nTarget, __int64 nPayload) // retail 82178278
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82178278(nTarget, nPayload);
}

struct sFunctor_821782E8 { sFunctor_821782E8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821782E8* MakeFunctor_821782E8(int nTarget, __int64 nPayload) // retail 821782E8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x4a) sFunctor_821782E8(nTarget, nPayload);
}

struct sFunctor_82178358 { sFunctor_82178358(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178358* MakeFunctor_82178358(int nTarget, __int64 nPayload) // retail 82178358
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_82178358(nTarget, nPayload);
}

struct sFunctor_821783C8 { sFunctor_821783C8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821783C8* MakeFunctor_821783C8(int nTarget, __int64 nPayload) // retail 821783C8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_821783C8(nTarget, nPayload);
}

struct sFunctor_82178438 { sFunctor_82178438(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178438* MakeFunctor_82178438(int nTarget, __int64 nPayload) // retail 82178438
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x56) sFunctor_82178438(nTarget, nPayload);
}

struct sFunctor_821784A8 { sFunctor_821784A8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821784A8* MakeFunctor_821784A8(int nTarget, __int64 nPayload) // retail 821784A8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821784A8(nTarget, nPayload);
}

struct sFunctor_82178518 { sFunctor_82178518(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178518* MakeFunctor_82178518(int nTarget, __int64 nPayload) // retail 82178518
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x4a) sFunctor_82178518(nTarget, nPayload);
}

struct sFunctor_82178588 { sFunctor_82178588(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178588* MakeFunctor_82178588(int nTarget, __int64 nPayload) // retail 82178588
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_82178588(nTarget, nPayload);
}

struct sFunctor_821785F8 { sFunctor_821785F8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821785F8* MakeFunctor_821785F8(int nTarget, __int64 nPayload) // retail 821785F8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x4a) sFunctor_821785F8(nTarget, nPayload);
}

struct sFunctor_82178668 { sFunctor_82178668(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178668* MakeFunctor_82178668(int nTarget, __int64 nPayload) // retail 82178668
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_82178668(nTarget, nPayload);
}

struct sFunctor_821786D8 { sFunctor_821786D8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821786D8* MakeFunctor_821786D8(int nTarget, __int64 nPayload) // retail 821786D8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821786D8(nTarget, nPayload);
}

struct sFunctor_82178748 { sFunctor_82178748(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178748* MakeFunctor_82178748(int nTarget, __int64 nPayload) // retail 82178748
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_82178748(nTarget, nPayload);
}

struct sFunctor_821787B8 { sFunctor_821787B8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821787B8* MakeFunctor_821787B8(int nTarget, __int64 nPayload) // retail 821787B8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_821787B8(nTarget, nPayload);
}

struct sFunctor_82178828 { sFunctor_82178828(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178828* MakeFunctor_82178828(int nTarget, __int64 nPayload) // retail 82178828
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x4a) sFunctor_82178828(nTarget, nPayload);
}

struct sFunctor_82178898 { sFunctor_82178898(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178898* MakeFunctor_82178898(int nTarget, __int64 nPayload) // retail 82178898
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_82178898(nTarget, nPayload);
}

struct sFunctor_82178908 { sFunctor_82178908(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178908* MakeFunctor_82178908(int nTarget, __int64 nPayload) // retail 82178908
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_82178908(nTarget, nPayload);
}

struct sFunctor_82178978 { sFunctor_82178978(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178978* MakeFunctor_82178978(int nTarget, __int64 nPayload) // retail 82178978
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_82178978(nTarget, nPayload);
}

struct sFunctor_821789E8 { sFunctor_821789E8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821789E8* MakeFunctor_821789E8(int nTarget, __int64 nPayload) // retail 821789E8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821789E8(nTarget, nPayload);
}

struct sFunctor_82178A58 { sFunctor_82178A58(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178A58* MakeFunctor_82178A58(int nTarget, __int64 nPayload) // retail 82178A58
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82178A58(nTarget, nPayload);
}

struct sFunctor_82178AC8 { sFunctor_82178AC8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178AC8* MakeFunctor_82178AC8(int nTarget, __int64 nPayload) // retail 82178AC8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82178AC8(nTarget, nPayload);
}

struct sFunctor_82178B38 { sFunctor_82178B38(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178B38* MakeFunctor_82178B38(int nTarget, __int64 nPayload) // retail 82178B38
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x50) sFunctor_82178B38(nTarget, nPayload);
}

struct sFunctor_82178D20 { sFunctor_82178D20(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178D20* MakeFunctor_82178D20(int nTarget, __int64 nPayload) // retail 82178D20
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82178D20(nTarget, nPayload);
}

struct sFunctor_82178D90 { sFunctor_82178D90(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178D90* MakeFunctor_82178D90(int nTarget, __int64 nPayload) // retail 82178D90
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82178D90(nTarget, nPayload);
}

struct sFunctor_82178E00 { sFunctor_82178E00(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178E00* MakeFunctor_82178E00(int nTarget, __int64 nPayload) // retail 82178E00
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82178E00(nTarget, nPayload);
}

struct sFunctor_82178E70 { sFunctor_82178E70(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178E70* MakeFunctor_82178E70(int nTarget, __int64 nPayload) // retail 82178E70
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82178E70(nTarget, nPayload);
}

struct sFunctor_82178EE0 { sFunctor_82178EE0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178EE0* MakeFunctor_82178EE0(int nTarget, __int64 nPayload) // retail 82178EE0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_82178EE0(nTarget, nPayload);
}

struct sFunctor_82178F50 { sFunctor_82178F50(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178F50* MakeFunctor_82178F50(int nTarget, __int64 nPayload) // retail 82178F50
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_82178F50(nTarget, nPayload);
}

struct sFunctor_82178FC0 { sFunctor_82178FC0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82178FC0* MakeFunctor_82178FC0(int nTarget, __int64 nPayload) // retail 82178FC0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82178FC0(nTarget, nPayload);
}

struct sFunctor_82179030 { sFunctor_82179030(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82179030* MakeFunctor_82179030(int nTarget, __int64 nPayload) // retail 82179030
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82179030(nTarget, nPayload);
}

struct sFunctor_821790A0 { sFunctor_821790A0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821790A0* MakeFunctor_821790A0(int nTarget, __int64 nPayload) // retail 821790A0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821790A0(nTarget, nPayload);
}

struct sFunctor_82179110 { sFunctor_82179110(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82179110* MakeFunctor_82179110(int nTarget, __int64 nPayload) // retail 82179110
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82179110(nTarget, nPayload);
}

struct sFunctor_82179180 { sFunctor_82179180(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82179180* MakeFunctor_82179180(int nTarget, __int64 nPayload) // retail 82179180
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_82179180(nTarget, nPayload);
}

struct sFunctor_821791F0 { sFunctor_821791F0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821791F0* MakeFunctor_821791F0(int nTarget, __int64 nPayload) // retail 821791F0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821791F0(nTarget, nPayload);
}

struct sFunctor_82179260 { sFunctor_82179260(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82179260* MakeFunctor_82179260(int nTarget, __int64 nPayload) // retail 82179260
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82179260(nTarget, nPayload);
}

struct sFunctor_821792D0 { sFunctor_821792D0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821792D0* MakeFunctor_821792D0(int nTarget, __int64 nPayload) // retail 821792D0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_821792D0(nTarget, nPayload);
}

struct sFunctor_82179340 { sFunctor_82179340(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82179340* MakeFunctor_82179340(int nTarget, __int64 nPayload) // retail 82179340
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82179340(nTarget, nPayload);
}

struct sFunctor_821793B0 { sFunctor_821793B0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821793B0* MakeFunctor_821793B0(int nTarget, __int64 nPayload) // retail 821793B0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_821793B0(nTarget, nPayload);
}

struct sFunctor_8217AD98 { sFunctor_8217AD98(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_8217AD98* MakeFunctor_8217AD98(int nTarget, __int64 nPayload) // retail 8217AD98
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_8217AD98(nTarget, nPayload);
}

struct sFunctor_821DDD68 { sFunctor_821DDD68(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821DDD68* MakeFunctor_821DDD68(int nTarget, __int64 nPayload) // retail 821DDD68
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821DDD68(nTarget, nPayload);
}

struct sFunctor_821DDDD8 { sFunctor_821DDDD8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821DDDD8* MakeFunctor_821DDDD8(int nTarget, __int64 nPayload) // retail 821DDDD8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821DDDD8(nTarget, nPayload);
}

struct sFunctor_821DDE48 { sFunctor_821DDE48(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821DDE48* MakeFunctor_821DDE48(int nTarget, __int64 nPayload) // retail 821DDE48
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_821DDE48(nTarget, nPayload);
}

struct sFunctor_821DDEB8 { sFunctor_821DDEB8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821DDEB8* MakeFunctor_821DDEB8(int nTarget, __int64 nPayload) // retail 821DDEB8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_821DDEB8(nTarget, nPayload);
}

struct sFunctor_821F46A8 { sFunctor_821F46A8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821F46A8* MakeFunctor_821F46A8(int nTarget, __int64 nPayload) // retail 821F46A8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_821F46A8(nTarget, nPayload);
}

struct sFunctor_821F4718 { sFunctor_821F4718(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821F4718* MakeFunctor_821F4718(int nTarget, __int64 nPayload) // retail 821F4718
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821F4718(nTarget, nPayload);
}

// Both callers expose "NotifyCustomEvent", so LTCG folds the name into the body (r3 is ignored).
struct sFunctorTargetBase_821FA540 { sFunctorTargetBase_821FA540(int nTarget) : m_nTarget(nTarget) {} virtual void Call() = 0; int m_nTarget; };
struct sFunctor_821FA540 : sFunctorTargetBase_821FA540 { sFunctor_821FA540(int nTarget, __int64 nPayload) : sFunctorTargetBase_821FA540(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); unsigned int m_aPayload[2]; };
sFunctor_821FA540* MakeFunctor_821FA540(int nUnused, __int64 nPayload) // retail 821FA540
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821FA540((int)"NotifyCustomEvent", nPayload);
}

struct sFunctor_821FDF38 { sFunctor_821FDF38(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821FDF38* MakeFunctor_821FDF38(int nTarget, __int64 nPayload) // retail 821FDF38
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_821FDF38(nTarget, nPayload);
}

struct sFunctor_821FDFA8 { sFunctor_821FDFA8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821FDFA8* MakeFunctor_821FDFA8(int nTarget, __int64 nPayload) // retail 821FDFA8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_821FDFA8(nTarget, nPayload);
}

struct sFunctor_821FE018 { sFunctor_821FE018(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821FE018* MakeFunctor_821FE018(int nTarget, __int64 nPayload) // retail 821FE018
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_821FE018(nTarget, nPayload);
}

struct sFunctor_821FE088 { sFunctor_821FE088(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_821FE088* MakeFunctor_821FE088(int nTarget, __int64 nPayload) // retail 821FE088
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_821FE088(nTarget, nPayload);
}

struct sFunctor_82211B00 { sFunctor_82211B00(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82211B00* MakeFunctor_82211B00(int nTarget, __int64 nPayload) // retail 82211B00
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_82211B00(nTarget, nPayload);
}

struct sFunctor_82211B70 { sFunctor_82211B70(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82211B70* MakeFunctor_82211B70(int nTarget, __int64 nPayload) // retail 82211B70
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_82211B70(nTarget, nPayload);
}

struct sFunctor_82211CE8 { sFunctor_82211CE8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82211CE8* MakeFunctor_82211CE8(int nTarget, __int64 nPayload) // retail 82211CE8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_82211CE8(nTarget, nPayload);
}

struct sFunctor_82211D58 { sFunctor_82211D58(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82211D58* MakeFunctor_82211D58(int nTarget, __int64 nPayload) // retail 82211D58
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_82211D58(nTarget, nPayload);
}

struct sFunctor_82211DC8 { sFunctor_82211DC8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82211DC8* MakeFunctor_82211DC8(int nTarget, __int64 nPayload) // retail 82211DC8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_82211DC8(nTarget, nPayload);
}

struct sFunctor_82211ED8 { sFunctor_82211ED8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82211ED8* MakeFunctor_82211ED8(int nTarget, __int64 nPayload) // retail 82211ED8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82211ED8(nTarget, nPayload);
}

struct sFunctor_8224AA78 { sFunctor_8224AA78(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_8224AA78* MakeFunctor_8224AA78(int nTarget, __int64 nPayload) // retail 8224AA78
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_8224AA78(nTarget, nPayload);
}

struct sFunctor_8224AAE8 { sFunctor_8224AAE8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_8224AAE8* MakeFunctor_8224AAE8(int nTarget, __int64 nPayload) // retail 8224AAE8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_8224AAE8(nTarget, nPayload);
}

struct sFunctor_82316CD0 { sFunctor_82316CD0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82316CD0* MakeFunctor_82316CD0(int nTarget, __int64 nPayload) // retail 82316CD0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82316CD0(nTarget, nPayload);
}

struct sFunctor_82316D40 { sFunctor_82316D40(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82316D40* MakeFunctor_82316D40(int nTarget, __int64 nPayload) // retail 82316D40
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_82316D40(nTarget, nPayload);
}

struct sFunctor_82316DB0 { sFunctor_82316DB0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82316DB0* MakeFunctor_82316DB0(int nTarget, __int64 nPayload) // retail 82316DB0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_82316DB0(nTarget, nPayload);
}

struct sFunctor_8236B478 { sFunctor_8236B478(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_8236B478* MakeFunctor_8236B478(int nTarget, __int64 nPayload) // retail 8236B478
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_8236B478(nTarget, nPayload);
}

struct sFunctor_8236B4E8 { sFunctor_8236B4E8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_8236B4E8* MakeFunctor_8236B4E8(int nTarget, __int64 nPayload) // retail 8236B4E8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_8236B4E8(nTarget, nPayload);
}

struct sFunctor_8239CFD8 { sFunctor_8239CFD8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_8239CFD8* MakeFunctor_8239CFD8(int nTarget, __int64 nPayload) // retail 8239CFD8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_8239CFD8(nTarget, nPayload);
}

struct sFunctor_8239D048 { sFunctor_8239D048(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_8239D048* MakeFunctor_8239D048(int nTarget, __int64 nPayload) // retail 8239D048
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_8239D048(nTarget, nPayload);
}

struct sFunctor_8239D0B8 { sFunctor_8239D0B8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_8239D0B8* MakeFunctor_8239D0B8(int nTarget, __int64 nPayload) // retail 8239D0B8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_8239D0B8(nTarget, nPayload);
}

struct sFunctor_823CDA80 { sFunctor_823CDA80(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_823CDA80* MakeFunctor_823CDA80(int nTarget, __int64 nPayload) // retail 823CDA80
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sFunctor_823CDA80(nTarget, nPayload);
}

struct sFunctor_823CDAF0 { sFunctor_823CDAF0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_823CDAF0* MakeFunctor_823CDAF0(int nTarget, __int64 nPayload) // retail 823CDAF0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_823CDAF0(nTarget, nPayload);
}

struct sFunctor_823CDB60 { sFunctor_823CDB60(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_823CDB60* MakeFunctor_823CDB60(int nTarget, __int64 nPayload) // retail 823CDB60
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_823CDB60(nTarget, nPayload);
}

struct sFunctor_823CDBD0 { sFunctor_823CDBD0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_823CDBD0* MakeFunctor_823CDBD0(int nTarget, __int64 nPayload) // retail 823CDBD0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_823CDBD0(nTarget, nPayload);
}

struct sFunctor_823CDC40 { sFunctor_823CDC40(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_823CDC40* MakeFunctor_823CDC40(int nTarget, __int64 nPayload) // retail 823CDC40
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_823CDC40(nTarget, nPayload);
}

struct sFunctor_823CDCB0 { sFunctor_823CDCB0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_823CDCB0* MakeFunctor_823CDCB0(int nTarget, __int64 nPayload) // retail 823CDCB0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_823CDCB0(nTarget, nPayload);
}

struct sFunctor_823CDD20 { sFunctor_823CDD20(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_823CDD20* MakeFunctor_823CDD20(int nTarget, __int64 nPayload) // retail 823CDD20
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_823CDD20(nTarget, nPayload);
}

struct sFunctor_823CDD90 { sFunctor_823CDD90(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_823CDD90* MakeFunctor_823CDD90(int nTarget, __int64 nPayload) // retail 823CDD90
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_823CDD90(nTarget, nPayload);
}

struct sFunctor_823CDE00 { sFunctor_823CDE00(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_823CDE00* MakeFunctor_823CDE00(int nTarget, __int64 nPayload) // retail 823CDE00
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x44) sFunctor_823CDE00(nTarget, nPayload);
}

struct sFunctor_823CDE70 { sFunctor_823CDE70(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_823CDE70* MakeFunctor_823CDE70(int nTarget, __int64 nPayload) // retail 823CDE70
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x50) sFunctor_823CDE70(nTarget, nPayload);
}

struct sFunctor_824F1230 { sFunctor_824F1230(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_824F1230* MakeFunctor_824F1230(int nTarget, __int64 nPayload) // retail 824F1230
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x88) sFunctor_824F1230(nTarget, nPayload);
}

struct sFunctor_82567DA0 { sFunctor_82567DA0(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_82567DA0* MakeFunctor_82567DA0(int nTarget, __int64 nPayload) // retail 82567DA0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_82567DA0(nTarget, nPayload);
}

struct sFunctor_826A5348 { sFunctor_826A5348(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_826A5348* MakeFunctor_826A5348(int nTarget, __int64 nPayload) // retail 826A5348
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sFunctor_826A5348(nTarget, nPayload);
}

struct sFunctor_826A53B8 { sFunctor_826A53B8(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_826A53B8* MakeFunctor_826A53B8(int nTarget, __int64 nPayload) // retail 826A53B8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3e) sFunctor_826A53B8(nTarget, nPayload);
}

struct sFunctor_826A5428 { sFunctor_826A5428(int nTarget, __int64 nPayload) : m_nTarget(nTarget) { *(__int64*)m_aPayload = nPayload; } virtual void Call(); int m_nTarget; unsigned int m_aPayload[2]; };
sFunctor_826A5428* MakeFunctor_826A5428(int nTarget, __int64 nPayload) // retail 826A5428
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x50) sFunctor_826A5428(nTarget, nPayload);
}

struct sFunctor3_82177C78 { sFunctor3_82177C78(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_82177C78* MakeFunctor_82177C78(int nSelf, int nA, int nB) // retail 82177C78
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xae) sFunctor3_82177C78(nSelf, nA, nB);
}

struct sFunctor3_82177CE0 { sFunctor3_82177CE0(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_82177CE0* MakeFunctor_82177CE0(int nSelf, int nA, int nB) // retail 82177CE0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xae) sFunctor3_82177CE0(nSelf, nA, nB);
}

struct sFunctor3_82177D48 { sFunctor3_82177D48(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_82177D48* MakeFunctor_82177D48(int nSelf, int nA, int nB) // retail 82177D48
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xa2) sFunctor3_82177D48(nSelf, nA, nB);
}

struct sFunctor3_82177DB0 { sFunctor3_82177DB0(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_82177DB0* MakeFunctor_82177DB0(int nSelf, int nA, int nB) // retail 82177DB0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xa8) sFunctor3_82177DB0(nSelf, nA, nB);
}

struct sFunctor3_82179420 { sFunctor3_82179420(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_82179420* MakeFunctor_82179420(int nSelf, int nA, int nB) // retail 82179420
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xa2) sFunctor3_82179420(nSelf, nA, nB);
}

struct sFunctor3_82179488 { sFunctor3_82179488(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_82179488* MakeFunctor_82179488(int nSelf, int nA, int nB) // retail 82179488
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xa8) sFunctor3_82179488(nSelf, nA, nB);
}

struct sFunctor3_821794F0 { sFunctor3_821794F0(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_821794F0* MakeFunctor_821794F0(int nSelf, int nA, int nB) // retail 821794F0
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xa8) sFunctor3_821794F0(nSelf, nA, nB);
}

struct sFunctor3_8217AC30 { sFunctor3_8217AC30(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_8217AC30* MakeFunctor_8217AC30(int nSelf, int nA, int nB) // retail 8217AC30
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xdb) sFunctor3_8217AC30(nSelf, nA, nB);
}

struct sFunctor3_821DDC98 { sFunctor3_821DDC98(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_821DDC98* MakeFunctor_821DDC98(int nSelf, int nA, int nB) // retail 821DDC98
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xa8) sFunctor3_821DDC98(nSelf, nA, nB);
}

struct sFunctor3_821DDD00 { sFunctor3_821DDD00(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_821DDD00* MakeFunctor_821DDD00(int nSelf, int nA, int nB) // retail 821DDD00
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xa8) sFunctor3_821DDD00(nSelf, nA, nB);
}

struct sFunctor3_821FA470 { sFunctor3_821FA470(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_821FA470* MakeFunctor_821FA470(int nSelf, int nA, int nB) // retail 821FA470
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xae) sFunctor3_821FA470(nSelf, nA, nB);
}

struct sFunctor3_821FA4D8 { sFunctor3_821FA4D8(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_821FA4D8* MakeFunctor_821FA4D8(int nSelf, int nA, int nB) // retail 821FA4D8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xae) sFunctor3_821FA4D8(nSelf, nA, nB);
}

struct sFunctor3_82405B20 { sFunctor3_82405B20(int nSelf, int nA, int nB) : m_nA(nA), m_nSelf(nSelf), m_nB(nB) {} virtual void Call(); int m_nA; int m_nSelf; int m_nB; };
sFunctor3_82405B20* MakeFunctor_82405B20(int nSelf, int nA, int nB) // retail 82405B20
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xae) sFunctor3_82405B20(nSelf, nA, nB);
}

// The named functors' base holds the first field: retail stores it (base ctor) before the rest and the vtable.
struct sFunctorNamedBase { sFunctorNamedBase(int nA, int nSelf) : m_nA(nA), m_nSelf(nSelf) {} virtual void Call() = 0; int m_nA; int m_nSelf; };

struct sFunctorNamed_82178BA8 : sFunctorNamedBase { sFunctorNamed_82178BA8(int nSelf, int nA, int nB) : sFunctorNamedBase(nA, nSelf), m_nB(nB) {} virtual void Call(); int m_nB; };
sFunctorNamed_82178BA8* MakeFunctor_82178BA8(int nUnused, int nA, int nB) // retail 82178BA8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xdb) sFunctorNamed_82178BA8((int)"cInfo", nA, nB);
}

struct sFunctorNamed_82178C28 : sFunctorNamedBase { sFunctorNamed_82178C28(int nSelf, int nA, int nB) : sFunctorNamedBase(nA, nSelf), m_nB(nB) {} virtual void Call(); int m_nB; };
sFunctorNamed_82178C28* MakeFunctor_82178C28(int nUnused, int nA, int nB) // retail 82178C28
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xdb) sFunctorNamed_82178C28((int)"cInfo", nA, nB);
}

struct sFunctorNamed_8217AC98 : sFunctorNamedBase { sFunctorNamed_8217AC98(int nSelf, int nA, int nB) : sFunctorNamedBase(nA, nSelf), m_nB(nB) {} virtual void Call(); int m_nB; };
sFunctorNamed_8217AC98* MakeFunctor_8217AC98(int nUnused, int nA, int nB) // retail 8217AC98
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xdb) sFunctorNamed_8217AC98((int)"AILib", nA, nB);
}

struct sFunctorNamed_8217AD18 : sFunctorNamedBase { sFunctorNamed_8217AD18(int nSelf, int nA, int nB) : sFunctorNamedBase(nA, nSelf), m_nB(nB) {} virtual void Call(); int m_nB; };
sFunctorNamed_8217AD18* MakeFunctor_8217AD18(int nUnused, int nA, int nB) // retail 8217AD18
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xd4) sFunctorNamed_8217AD18((int)"AILib", nA, nB);
}

struct sFunctorNamed_821E85C8 : sFunctorNamedBase { sFunctorNamed_821E85C8(int nSelf, int nA, int nB) : sFunctorNamedBase(nA, nSelf), m_nB(nB) {} virtual void Call(); int m_nB; };
sFunctorNamed_821E85C8* MakeFunctor_821E85C8(int nUnused, int nA, int nB) // retail 821E85C8
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0xdb) sFunctorNamed_821E85C8((int)"cAIEventSubscription", nA, nB);
}
