// z:\rtw\depts\prog\libraries\shared\live\utility\XL_U_cPtr.h (with XL_U_cPtr.cpp in the 2006/2007 Release builds)
// Reference-counting pointer of the Live library. Only the pointee base is modelled so far.
#ifndef XL_U_CPTR_H
#define XL_U_CPTR_H

namespace Live
{

// PROVISIONAL name: base of everything a Live cPtr points at (vtable, then the reference count). Live classes
// inherit it virtually (cFriend: vbase at +0xCC). Its destructor's vtable folds into the generic one (820E5958).
class cPtrTarget
{
public:
    cPtrTarget() : m_nRefCount(0) {}
    virtual ~cPtrTarget() {}

    unsigned int m_nRefCount; // +0x04 PROVISIONAL name
};

} // namespace Live

#endif
