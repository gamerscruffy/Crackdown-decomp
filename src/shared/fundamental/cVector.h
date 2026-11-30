// z:\rtw\depts\prog\libraries\shared\fundamental\cVector.h (path from the 2006/2007 Release builds)
// std::vector with a growth policy (Burn: Fun_Runtime::cVector<T, A> : std::vector<T, A>, 0x10 bytes).
// Only push_back is defined so far.
#ifndef CVECTOR_H
#define CVECTOR_H

#include <vector>

namespace Fun_Runtime
{

template <class T, class A>
class cVector : public std::vector<T, A>
{
public:
    typedef std::vector<T, A> MyBase;
    typedef typename MyBase::size_type size_type;

    cVector() {}

    // retail 825F52B8 for 4-byte elements (one body shared by 234 callers). When full, reserves
    // (capacity + 1) * 1.5 + 0.6 (float maths, truncated) first (reserve: 8239D8F8), then std push_back
    // (_Insert_n: 8239C570).
    void push_back(const T& val)
    {
        if (MyBase::size() == MyBase::capacity())
        {
            MyBase::reserve((size_type)(((float)MyBase::capacity() + 1.0f) * 1.5f + 0.6f));
        }
        MyBase::push_back(val);
    }
};

} // namespace Fun_Runtime

#endif // CVECTOR_H
