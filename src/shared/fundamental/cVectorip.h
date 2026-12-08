// z:\rtw\depts\prog\libraries\shared\fundamental\cVectorip.h (file name assumed from the class name)
// Fixed-capacity vector with in-place storage (Burn: Fun_Runtime::cVectorip<T, N>, size 0x50 for
// <void*, 16>). Only what retail's cThread.cpp uses is declared. Layout from retail 82379D78 (the
// function-local static cThreadManager::RetIDList): +0x00 end pointer, +0x10 the 16-byte aligned elements.
// Final has no capacity or range checks.
#ifndef CVECTORIP_H
#define CVECTORIP_H

#include <string.h>
#include <algorithm>
#include <new>

namespace Fun_Runtime
{

template <class T, unsigned int N>
class cVectorip
{
public:
    typedef T* iterator;
    typedef const T* const_iterator;

    cVectorip() : m_pEnd(base()) {}
    // Destroys nothing for pointer elements, but retail still registers it with atexit (82B5B230, a blr).
    ~cVectorip() { destroy(base(), m_pEnd); }

    iterator begin() { return base(); }
    iterator end() { return m_pEnd; }
    const_iterator begin() const { return (const T*)m_Data; }
    const_iterator end() const { return m_pEnd; }
    unsigned int size() const { return (unsigned int)(m_pEnd - (const T*)m_Data); }
    bool empty() const { return size() == 0; }

    void push_back(const T& val)
    {
        new ((void*)m_pEnd) T(val);
        ++m_pEnd;
    }

    // Retail (82379DF0) tests the position against end() first; std::copy on scalars is memmove_s (82AB62C8).
    void erase(iterator it)
    {
        if (it == m_pEnd)
        {
            --m_pEnd;
        }
        else
        {
            m_pEnd = std::copy(it + 1, m_pEnd, it);
        }
    }

    // Range erase: retail (cTeam 8216FA90) inlines clear() as std::copy(last, end, first), a memmove_s of
    // whatever lies past last.
    void erase(iterator first, iterator last) { m_pEnd = std::copy(last, m_pEnd, first); }
    void clear() { erase(begin(), end()); }

private:
    T* base() { return (T*)m_Data; }
    // Inlined into retail ~cVectorip (82375D48); our LTCG keeps it out of line without __forceinline.
    static __forceinline void destroy(T* pFirst, T* pLast)
    {
        while (pFirst != pLast)
            (pFirst++)->~T();
    }

    T* m_pEnd;                                       // +0x00
    __declspec(align(16)) unsigned char m_Data[N * sizeof(T)]; // +0x10
};

} // namespace Fun_Runtime

#endif // CVECTORIP_H
