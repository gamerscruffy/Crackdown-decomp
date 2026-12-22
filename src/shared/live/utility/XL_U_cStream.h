// z:\rtw\depts\prog\libraries\shared\live\Utility/XL_U_cStream.h
#ifndef XL_U_CSTREAM_H
#define XL_U_CSTREAM_H

extern int sub_829295F8(int nSocket); // closesocket

namespace Live
{

// PROVISIONAL name: reference count base (vtable 820E5958)
class cStreamRefCounted
{
public:
    cStreamRefCounted() : m_nRefCount(0) {}
    virtual ~cStreamRefCounted() {}
    int m_nRefCount; // +0x04
};

// PROVISIONAL name and layout: a listening socket (vtable 820ACA14) that hands out connection objects.
class cStreamListener : public cStreamRefCounted
{
public:
    cStreamListener() {}
    virtual ~cStreamListener() { sub_829295F8(m_nSocket); } // retail 8243B7E8 (deleting)

    void Listen(int nPort); // retail 8243B868
    void* Accept();         // retail 8243B900

    int m_nSocket; // +0x08
};

} // namespace Live

#endif
