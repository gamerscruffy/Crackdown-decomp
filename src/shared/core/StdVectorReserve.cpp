// std::vector<T, cAllocator<T, type>>::reserve instantiations, one per retail copy.
// Element types are unknown: each stands in for a type of that size (PROVISIONAL).
#include <vector>
#include <map>
#include <list>
#include "fundamental/Memory.h"

using namespace Fun_Runtime;

template <int N> struct sResvA { unsigned int m_Data[N]; };
template <int N> struct sResvB { unsigned int m_Data[N]; };
template <int N> struct sResvC { unsigned int m_Data[N]; };
template <int N> struct sResvD { unsigned int m_Data[N]; };

template void std::vector<sResvA<2>, cAllocator<sResvA<2> , (eMemType)38 > >::reserve(size_type); // retail 82175598
template void std::vector<sResvA<64>, cAllocator<sResvA<64> , (eMemType)69 > >::reserve(size_type); // retail 821759B0
template void std::vector<void*, cAllocator<void*, (eMemType)38 > >::reserve(size_type); // retail 821D4520
template void std::vector<sResvA<4>, cAllocator<sResvA<4> , (eMemType)42 > >::reserve(size_type); // retail 821D4D70
template void std::vector<sResvA<103>, cAllocator<sResvA<103> , (eMemType)38 > >::reserve(size_type); // retail 821F3CA8
template void std::vector<float, cAllocator<float, (eMemType)38 > >::reserve(size_type); // retail 821F9CA8
template void std::vector<int, cAllocator<int, (eMemType)38 > >::reserve(size_type); // retail 8220F5C0
template void std::vector<void*, cAllocator<void*, (eMemType)3 > >::reserve(size_type); // retail 82370968
template void std::vector<void*, cAllocator<void*, (eMemType)3 > >::_Insert_n(iterator, size_type, const value_type&); // retail 82371180
template void std::vector<void*, cAllocator<void*, (eMemType)19 > >::reserve(size_type); // retail 8239C450
template void std::vector<float, cAllocator<float, (eMemType)3 > >::reserve(size_type); // retail 8239D8F8
template void std::vector<void*, cAllocator<void*, (eMemType)51 > >::reserve(size_type); // retail 82402258
template void std::vector<sResvA<2>, cAllocator<sResvA<2> , (eMemType)64 > >::reserve(size_type); // retail 82446BF0
template void std::vector<void*, cAllocator<void*, (eMemType)64 > >::reserve(size_type); // retail 8244C1F8
template void std::vector<sResvA<4>, cAllocator<sResvA<4> , (eMemType)64 > >::reserve(size_type); // retail 8244F6A0
template void std::vector<void*, cAllocator<void*, (eMemType)5 > >::reserve(size_type); // retail 824F0D78
template void std::vector<sResvA<2>, cAllocator<sResvA<2> , (eMemType)69 > >::reserve(size_type); // retail 8250DAF0
template void std::vector<void*, cAllocator<void*, (eMemType)57 > >::reserve(size_type); // retail 8253F960
template void std::vector<void*, cAllocator<void*, (eMemType)35 > >::reserve(size_type); // retail 82552C98
template void std::vector<int, cAllocator<int, (eMemType)3 > >::reserve(size_type); // retail 82580890
template void std::vector<void*, cAllocator<void*, (eMemType)34 > >::reserve(size_type); // retail 8258EA60
template void std::vector<unsigned short, cAllocator<unsigned short, (eMemType)34 > >::reserve(size_type); // retail 8258EC90
template void std::vector<float, cAllocator<float, (eMemType)34 > >::reserve(size_type); // retail 8258EDB0
template void std::vector<sResvA<4>, cAllocator<sResvA<4> , (eMemType)1 > >::reserve(size_type); // retail 825F9E00
template void std::vector<sResvA<2>, cAllocator<sResvA<2> , (eMemType)52 > >::reserve(size_type); // retail 8267D770
template void std::vector<sResvA<4>, cAllocator<sResvA<4> , (eMemType)52 > >::reserve(size_type); // retail 8267E610
template void std::vector<sResvC<2>, cAllocator<sResvC<2> , (eMemType)52 > >::reserve(size_type); // retail 826825B0
template void std::vector<void*, cAllocator<void*, (eMemType)52 > >::reserve(size_type); // retail 82694F98
template void std::vector<sResvA<256>, cAllocator<sResvA<256> , (eMemType)35 > >::reserve(size_type); // retail 826A9110

// std::map head-node setup (_Tree::_Init), one per retail copy.
#define TREE_INIT(N, T)                                                                                                   \
    template void std::_Tree<std::_Tmap_traits<unsigned int, sResvA<N>, std::less<unsigned int>,                           \
        cAllocator<std::pair<const unsigned int, sResvA<N> >, (eMemType)T>, false> >::_Init();
TREE_INIT(2, 0x31)  // retail 82248A90
TREE_INIT(3, 0x31)  // retail 82248C68
TREE_INIT(20, 0x3b) // retail 82281E88
TREE_INIT(7, 0x23)  // retail 82415B90

// std::list node insertion (_Insert), one per retail copy.
template <int N> struct sResvE { unsigned int m_Data[N]; };
template <int N> struct sResvF { unsigned int m_Data[N]; };
template <int N> struct sResvG { unsigned int m_Data[N]; };
template <int N> struct sResvH { unsigned int m_Data[N]; };
template void std::list<sResvA<1>, cAllocator<sResvA<1>, (eMemType)38> >::_Insert(iterator, const sResvA<1>&); // retail 821D41D0
template void std::list<sResvB<1>, cAllocator<sResvB<1>, (eMemType)38> >::_Insert(iterator, const sResvB<1>&); // retail 821D4760
template void std::list<sResvA<1>, cAllocator<sResvA<1>, (eMemType)1> >::_Insert(iterator, const sResvA<1>&); // retail 821D6A38
template void std::list<sResvC<1>, cAllocator<sResvC<1>, (eMemType)38> >::_Insert(iterator, const sResvC<1>&); // retail 821F9BC8
template void std::list<sResvD<1>, cAllocator<sResvD<1>, (eMemType)38> >::_Insert(iterator, const sResvD<1>&); // retail 821F9DC8
template void std::list<sResvE<1>, cAllocator<sResvE<1>, (eMemType)38> >::_Insert(iterator, const sResvE<1>&); // retail 821F9EA8
template void std::list<sResvC<4>, cAllocator<sResvC<4>, (eMemType)38> >::_Insert(iterator, const sResvC<4>&); // retail 8220F6E0
template void std::list<sResvA<1>, cAllocator<sResvA<1>, (eMemType)18> >::_Insert(iterator, const sResvA<1>&); // retail 823760F8
template void std::list<sResvA<1>, cAllocator<sResvA<1>, (eMemType)51> >::_Insert(iterator, const sResvA<1>&); // retail 82402180
template void std::list<sResvA<1>, cAllocator<sResvA<1>, (eMemType)64> >::_Insert(iterator, const sResvA<1>&); // retail 8244C120
template void std::list<sResvA<2>, cAllocator<sResvA<2>, (eMemType)35> >::_Insert(iterator, const sResvA<2>&); // retail 8253F3D0
template void std::list<sResvA<2>, cAllocator<sResvA<2>, (eMemType)57> >::_Insert(iterator, const sResvA<2>&); // retail 8253F880
template void std::list<sResvA<1>, cAllocator<sResvA<1>, (eMemType)55> >::_Insert(iterator, const sResvA<1>&); // retail 82563908
template void std::list<sResvA<2>, cAllocator<sResvA<2>, (eMemType)34> >::_Insert(iterator, const sResvA<2>&); // retail 8258E4D0
template void std::list<sResvA<1>, cAllocator<sResvA<1>, (eMemType)34> >::_Insert(iterator, const sResvA<1>&); // retail 8258E5B0
template void std::list<sResvA<1>, cAllocator<sResvA<1>, (eMemType)52> >::_Insert(iterator, const sResvA<1>&); // retail 82682EF0
template void std::list<sResvA<1>, cAllocator<sResvA<1>, (eMemType)35> >::_Insert(iterator, const sResvA<1>&); // retail 8270FAD0
