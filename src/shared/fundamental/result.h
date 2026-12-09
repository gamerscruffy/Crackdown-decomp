// z:\rtw\depts\prog\libraries\shared\fundamental\result.h (path from Burn's PDB; contents PROVISIONAL)
// Fun_Runtime::RetVal: the status code returned by Init/Term-style virtuals. Retail returns it through a hidden
// pointer in r3 (so it is not a plain 4-byte struct: it has a user-defined copy constructor), with `this` in r4.
// Success is the global Ret_OK (retail 83072C3C; Burn declares it `static RetVal Ret_OK` per TU).
#ifndef RESULT_H
#define RESULT_H

namespace Fun_Runtime
{

class RetVal
{
public:
    RetVal() : m_nCode(0) {}
    explicit RetVal(int nCode) : m_nCode(nCode) {}
    RetVal(const RetVal& other) : m_nCode(other.m_nCode) {}
    bool IsOK() const { return m_nCode >= 0; } // retail 82399280 tests `>= 0` before continuing

    int m_nCode;
};

extern RetVal Ret_OK; // retail 83072C3C

} // namespace Fun_Runtime

extern Fun_Runtime::RetVal g_RetFailed82C3E5C0; // retail 82C3E5C0 PROVISIONAL name: the failing Init/spawn result

namespace Fun_Runtime
{

} // namespace Fun_Runtime

#endif // RESULT_H
