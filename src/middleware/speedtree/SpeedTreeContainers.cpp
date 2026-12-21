// std::vector instantiations of the SpeedTree middleware. Its allocator goes straight to FunMalloc (memory type
// 0x3E) with __FILE__/__LINE__ of an inline in fundamental/Memory.h. The element types are not known: each
// stands in for a type of that size and alignment.
#include <vector>
#include "fundamental/Memory.h"

#define ST_MEMORY_H "z:\\rtw\\depts\\prog\\libraries\\shared\\fundamental\\Memory.h"

// PROVISIONAL name (allocator of the SpeedTree containers)
template <class T>
class st_allocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef st_allocator<U> other; };

    st_allocator() {}
    template <class U> st_allocator(const st_allocator<U>&) {}

    pointer address(reference r) const { return &r; }
    const_pointer address(const_reference r) const { return &r; }
    pointer allocate(size_type n)
    {
        return (pointer)Fun_Runtime::FunMalloc(n * sizeof(T), __alignof(T), (eMemType)0x3E, false,
                                               Fun_Runtime::eMemCtorType_None, ST_MEMORY_H, 0x1C6);
    }
    pointer allocate(size_type n, const void*) { return allocate(n); }
    void deallocate(pointer p, size_type)
    {
        Fun_Runtime::FunFree(p, Fun_Runtime::eMemCtorType_None, ST_MEMORY_H, 0x24B);
    }
    void construct(pointer p, const T& v) { new ((void*)p) T(v); }
    void destroy(pointer p) { p->~T(); }
    size_type max_size() const { size_type n = (size_type)(-1) / sizeof(T); return 0 < n ? n : 1; }
};
template <class T, class U> bool operator==(const st_allocator<T>&, const st_allocator<U>&) { return true; }
template <class T, class U> bool operator!=(const st_allocator<T>&, const st_allocator<U>&) { return false; }

// PROVISIONAL element stand-ins.
template <int N> struct sStElement { unsigned int m_Data[N]; };
struct __declspec(align(16)) sStElementA64 { float m_Data[16]; };
template <> struct __declspec(align(16)) sStElement<48> { unsigned int m_Data[48]; };
typedef std::vector<float, st_allocator<float> > StFloats;
struct sStElementV48
{
    unsigned int m_Head;
    StFloats m_Values;
    unsigned int m_Tail[7];
};
typedef std::vector<sStElementV48, st_allocator<sStElementV48> > StElementsV48;

template class std::vector<unsigned char, st_allocator<unsigned char> >;
template class std::vector<sStElement<1>, st_allocator<sStElement<1> > >;
template class std::vector<sStElement<3>, st_allocator<sStElement<3> > >;
template class std::vector<unsigned short, st_allocator<unsigned short> >;
template class std::vector<float, st_allocator<float> >;
template class std::vector<sStElement<2>, st_allocator<sStElement<2> > >;
template class std::vector<sStElement<4>, st_allocator<sStElement<4> > >;
template class std::vector<sStElement<6>, st_allocator<sStElement<6> > >;
template class std::vector<sStElement<7>, st_allocator<sStElement<7> > >;
template class std::vector<sStElement<12>, st_allocator<sStElement<12> > >;
template class std::vector<sStElementA64, st_allocator<sStElementA64> >;
template class std::vector<sStElement<29>, st_allocator<sStElement<29> > >;
template class std::vector<sStElement<48>, st_allocator<sStElement<48> > >;
template class std::vector<StFloats, st_allocator<StFloats> >;
template class std::vector<sStElementV48, st_allocator<sStElementV48> >;
template class std::vector<StElementsV48, st_allocator<StElementsV48> >;
template class std::vector<sStElement<5>, st_allocator<sStElement<5> > >;
template class std::vector<sStElement<8>, st_allocator<sStElement<8> > >;
template class std::vector<sStElement<9>, st_allocator<sStElement<9> > >;
template class std::vector<sStElement<10>, st_allocator<sStElement<10> > >;
template class std::vector<sStElement<11>, st_allocator<sStElement<11> > >;
template class std::vector<sStElement<13>, st_allocator<sStElement<13> > >;
template class std::vector<sStElement<14>, st_allocator<sStElement<14> > >;
template class std::vector<sStElement<15>, st_allocator<sStElement<15> > >;
template class std::vector<sStElement<16>, st_allocator<sStElement<16> > >;
template class std::vector<sStElement<18>, st_allocator<sStElement<18> > >;
template class std::vector<sStElement<19>, st_allocator<sStElement<19> > >;
template class std::vector<sStElement<20>, st_allocator<sStElement<20> > >;
template class std::vector<sStElement<21>, st_allocator<sStElement<21> > >;
template class std::vector<sStElement<22>, st_allocator<sStElement<22> > >;
template class std::vector<sStElement<23>, st_allocator<sStElement<23> > >;
template class std::vector<sStElement<24>, st_allocator<sStElement<24> > >;
template class std::vector<sStElement<26>, st_allocator<sStElement<26> > >;
template class std::vector<sStElement<32>, st_allocator<sStElement<32> > >;
template class std::vector<sStElement<33>, st_allocator<sStElement<33> > >;
template class std::vector<sStElement<37>, st_allocator<sStElement<37> > >;
