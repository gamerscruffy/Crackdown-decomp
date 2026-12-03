// z:\rtw\depts\prog\libraries\shared\live\XL_cLive.h (no header path survives; the .cpp is XL_cLive.cpp)
// Only the Live trace is modelled so far.
#ifndef XL_CLIVE_H
#define XL_CLIVE_H

namespace Live
{

// PROVISIONAL name. The 2007 Release build formats L"Live Log: %s" and spews it under the "Live" category from
// XL_cLive.cpp; in Final the body is empty but, being variadic, it is still called (retail 82299000, a bare blr
// shared with every other empty function).
void Log(const wchar_t* pFormat, ...);

} // namespace Live

#endif
