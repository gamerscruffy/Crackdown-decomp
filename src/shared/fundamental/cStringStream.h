// Fixed-size output string streams. Names and layouts are Burn's (Fun_Runtime::fixedsizestring_buf<T>,
// 0x44, and basic_cStringStream1024<T>, 0x890 for wchar_t; typedef cWStringStream1024). The header name is
// provisional: no source path for it survives.
//
// basic_cStringStream1024<wchar_t> (retail ctor 8231BD38, dtor 8231BE00):
//   +0x000 basic_ostream (vbtable 8208E034/8208E038), +0x004 m_Buf, +0x048 m_Buffer[1024],
//   +0x848 virtual base basic_ios (ios_base vtable 8207CC9C).
// m_Buf's vtable is 8208E058 (overflow/underflow are among its slots; not decompiled yet).
// The STL inserters it uses are retail 8231C1A8 (basic_string), 8231C480 (const wchar_t*), 8231C6D0
// (wchar_t), 82382F80 (int), and 82AB5250 builds std::setw's manipulator (width setter 82581F20).
#ifndef CSTRINGSTREAM_H
#define CSTRINGSTREAM_H

#include <ostream>
#include <string.h>

namespace Fun_Runtime
{

template <class T>
class fixedsizestring_buf : public std::basic_streambuf<T, std::char_traits<T> >
{
public:
    typedef typename std::char_traits<T>::int_type int_type;

    fixedsizestring_buf() : m_pBuffer(0), m_nBufferSize(0) {}
    virtual ~fixedsizestring_buf() {}

    // Inlined into the stream constructor.
    void Init(T* pBuffer, unsigned int nBufferSize)
    {
        m_pBuffer = pBuffer;
        m_nBufferSize = nBufferSize;
        Reset();
    }

    // The last element is kept back so the text always stays zero-terminated.
    void Reset()
    {
        this->setp(m_pBuffer, m_pBuffer + m_nBufferSize - 1);
        memset(m_pBuffer, 0, m_nBufferSize * sizeof(T)); // retail 82ABDE40
    }

    const T* RetString() const { return m_pBuffer; }

protected:
    virtual int_type overflow(int_type c);       // not decompiled yet (vtable 8208E058)
    virtual int_type underflow();                // not decompiled yet (vtable 8208E058)

    T* m_pBuffer;                                // +0x3c
    unsigned int m_nBufferSize;                  // +0x40
};

template <class T>
class basic_cStringStream1024 : public std::basic_ostream<T, std::char_traits<T> >
{
public:
    basic_cStringStream1024() : std::basic_ostream<T, std::char_traits<T> >(&m_Buf)
    {
        m_Buf.Init(m_Buffer, 1024);
    }
    __declspec(noinline) virtual ~basic_cStringStream1024() {} // pinned; retail 8231BE00 (out of line)

    const T* RetString() const { return m_Buf.RetString(); }
    void Reset() { m_Buf.Reset(); }

private:
    fixedsizestring_buf<T> m_Buf;                // +0x04
    T m_Buffer[1024];                            // +0x48
};

typedef basic_cStringStream1024<wchar_t> cWStringStream1024;

} // namespace Fun_Runtime

#endif // CSTRINGSTREAM_H
