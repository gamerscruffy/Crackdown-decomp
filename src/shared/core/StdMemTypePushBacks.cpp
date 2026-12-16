// push_back-only container uses for the cAllocator memory types retail uses. Kept apart from the explicit
// instantiations: with only push_back calling it, /LTCG folds _Insert_n's count to 1, as in retail.
#include <vector>
#include <list>
#include "fundamental/Memory.h"
#include "fundamental/cString.h"

using namespace Fun_Runtime;

// PROVISIONAL element stand-ins.
struct sPushed;
template <int N> struct sPushedRec { unsigned int m_Data[N]; };

void PushBack0_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)0 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush0_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)0 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack0_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)0 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush0_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)0 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack0_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)0 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush0_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)0 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack0_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)0 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush0_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)0 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack0_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)0 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush0_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)0 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr0(std::vector<cString, cAllocator<cString, (eMemType)0 > >& v, const cString& x) { v.push_back(x); }
void PushBack1_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)1 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush1_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)1 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack1_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)1 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush1_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)1 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack1_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)1 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush1_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)1 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack1_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)1 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush1_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)1 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack1_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)1 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush1_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)1 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr1(std::vector<cString, cAllocator<cString, (eMemType)1 > >& v, const cString& x) { v.push_back(x); }
void PushBack3_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)3 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush3_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)3 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack3_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)3 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush3_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)3 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack3_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)3 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush3_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)3 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack3_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)3 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush3_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)3 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack3_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)3 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush3_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)3 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr3(std::vector<cString, cAllocator<cString, (eMemType)3 > >& v, const cString& x) { v.push_back(x); }
void PushBack5_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)5 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush5_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)5 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack5_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)5 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush5_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)5 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack5_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)5 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush5_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)5 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack5_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)5 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush5_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)5 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack5_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)5 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush5_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)5 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr5(std::vector<cString, cAllocator<cString, (eMemType)5 > >& v, const cString& x) { v.push_back(x); }
void PushBack17_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)17 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush17_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)17 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack17_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)17 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush17_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)17 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack17_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)17 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush17_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)17 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack17_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)17 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush17_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)17 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack17_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)17 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush17_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)17 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr17(std::vector<cString, cAllocator<cString, (eMemType)17 > >& v, const cString& x) { v.push_back(x); }
void PushBack19_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)19 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush19_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)19 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack19_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)19 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush19_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)19 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack19_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)19 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush19_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)19 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack19_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)19 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush19_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)19 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack19_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)19 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush19_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)19 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr19(std::vector<cString, cAllocator<cString, (eMemType)19 > >& v, const cString& x) { v.push_back(x); }
void PushBack34_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)34 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush34_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)34 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack34_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)34 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush34_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)34 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack34_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)34 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush34_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)34 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack34_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)34 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush34_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)34 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack34_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)34 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush34_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)34 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr34(std::vector<cString, cAllocator<cString, (eMemType)34 > >& v, const cString& x) { v.push_back(x); }
void PushBack35_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)35 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush35_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)35 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack35_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)35 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush35_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)35 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack35_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)35 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush35_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)35 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack35_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)35 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush35_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)35 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack35_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)35 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush35_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)35 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr35(std::vector<cString, cAllocator<cString, (eMemType)35 > >& v, const cString& x) { v.push_back(x); }
void PushBack38_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)38 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush38_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)38 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack38_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)38 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush38_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)38 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack38_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)38 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush38_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)38 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack38_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)38 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush38_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)38 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack38_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)38 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush38_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)38 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr38(std::vector<cString, cAllocator<cString, (eMemType)38 > >& v, const cString& x) { v.push_back(x); }
void PushBack42_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)42 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush42_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)42 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack42_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)42 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush42_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)42 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack42_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)42 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush42_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)42 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack42_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)42 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush42_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)42 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack42_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)42 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush42_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)42 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr42(std::vector<cString, cAllocator<cString, (eMemType)42 > >& v, const cString& x) { v.push_back(x); }
void PushBack44_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)44 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush44_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)44 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack44_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)44 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush44_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)44 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack44_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)44 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush44_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)44 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack44_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)44 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush44_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)44 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack44_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)44 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush44_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)44 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr44(std::vector<cString, cAllocator<cString, (eMemType)44 > >& v, const cString& x) { v.push_back(x); }
void PushBack51_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)51 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush51_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)51 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack51_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)51 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush51_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)51 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack51_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)51 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush51_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)51 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack51_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)51 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush51_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)51 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack51_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)51 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush51_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)51 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr51(std::vector<cString, cAllocator<cString, (eMemType)51 > >& v, const cString& x) { v.push_back(x); }
void PushBack52_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)52 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush52_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)52 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack52_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)52 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush52_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)52 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack52_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)52 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush52_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)52 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack52_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)52 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush52_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)52 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack52_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)52 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush52_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)52 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr52(std::vector<cString, cAllocator<cString, (eMemType)52 > >& v, const cString& x) { v.push_back(x); }
void PushBack57_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)57 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush57_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)57 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack57_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)57 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush57_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)57 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack57_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)57 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush57_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)57 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack57_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)57 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush57_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)57 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack57_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)57 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush57_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)57 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr57(std::vector<cString, cAllocator<cString, (eMemType)57 > >& v, const cString& x) { v.push_back(x); }
void PushBack59_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)59 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush59_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)59 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack59_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)59 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush59_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)59 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack59_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)59 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush59_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)59 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack59_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)59 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush59_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)59 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack59_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)59 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush59_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)59 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr59(std::vector<cString, cAllocator<cString, (eMemType)59 > >& v, const cString& x) { v.push_back(x); }
void PushBack64_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)64 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush64_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)64 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack64_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)64 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush64_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)64 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack64_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)64 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush64_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)64 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack64_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)64 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush64_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)64 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack64_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)64 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush64_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)64 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr64(std::vector<cString, cAllocator<cString, (eMemType)64 > >& v, const cString& x) { v.push_back(x); }
void PushBack69_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)69 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush69_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)69 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack69_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)69 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush69_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)69 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack69_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)69 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush69_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)69 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushBack69_3(std::vector<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)69 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void ListPush69_3(std::list<sPushedRec<3>, cAllocator<sPushedRec<3>, (eMemType)69 > >& v, sPushedRec<3> const& x) { v.push_back(x); }
void PushBack69_4(std::vector<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)69 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void ListPush69_4(std::list<sPushedRec<6>, cAllocator<sPushedRec<6>, (eMemType)69 > >& v, sPushedRec<6> const& x) { v.push_back(x); }
void PushStr69(std::vector<cString, cAllocator<cString, (eMemType)69 > >& v, const cString& x) { v.push_back(x); }
#include <map>
#include <set>
#include <string>
#include "fundamental/cThread.h"
void MapUse0(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)0 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP0_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)0 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP0_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)0 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP0_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)0 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse0(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)0 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse0(std::list<cString, cAllocator<cString, (eMemType)0 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse0(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)0 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)0 > >& x) { v.push_back(x); }
void MapUse1(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)1 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP1_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)1 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP1_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)1 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP1_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)1 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse1(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)1 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse1(std::list<cString, cAllocator<cString, (eMemType)1 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse1(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)1 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)1 > >& x) { v.push_back(x); }
void MapUse3(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)3 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP3_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)3 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP3_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)3 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP3_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)3 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse3(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)3 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse3(std::list<cString, cAllocator<cString, (eMemType)3 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse3(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)3 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)3 > >& x) { v.push_back(x); }
void MapUse5(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)5 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP5_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)5 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP5_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)5 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP5_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)5 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse5(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)5 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse5(std::list<cString, cAllocator<cString, (eMemType)5 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse5(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)5 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)5 > >& x) { v.push_back(x); }
void MapUse17(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)17 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP17_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)17 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP17_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)17 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP17_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)17 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse17(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)17 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse17(std::list<cString, cAllocator<cString, (eMemType)17 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse17(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)17 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)17 > >& x) { v.push_back(x); }
void MapUse19(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)19 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP19_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)19 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP19_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)19 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP19_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)19 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse19(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)19 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse19(std::list<cString, cAllocator<cString, (eMemType)19 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse19(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)19 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)19 > >& x) { v.push_back(x); }
void MapUse34(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)34 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP34_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)34 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP34_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)34 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP34_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)34 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse34(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)34 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse34(std::list<cString, cAllocator<cString, (eMemType)34 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse34(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)34 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)34 > >& x) { v.push_back(x); }
void MapUse35(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)35 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP35_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)35 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP35_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)35 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP35_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)35 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse35(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)35 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse35(std::list<cString, cAllocator<cString, (eMemType)35 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse35(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)35 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)35 > >& x) { v.push_back(x); }
void MapUse38(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)38 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP38_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)38 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP38_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)38 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP38_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)38 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse38(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)38 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse38(std::list<cString, cAllocator<cString, (eMemType)38 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse38(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)38 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)38 > >& x) { v.push_back(x); }
void MapUse42(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)42 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP42_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)42 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP42_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)42 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP42_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)42 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse42(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)42 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse42(std::list<cString, cAllocator<cString, (eMemType)42 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse42(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)42 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)42 > >& x) { v.push_back(x); }
void MapUse44(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)44 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP44_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)44 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP44_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)44 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP44_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)44 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse44(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)44 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse44(std::list<cString, cAllocator<cString, (eMemType)44 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse44(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)44 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)44 > >& x) { v.push_back(x); }
void MapUse51(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)51 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP51_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)51 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP51_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)51 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP51_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)51 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse51(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)51 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse51(std::list<cString, cAllocator<cString, (eMemType)51 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse51(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)51 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)51 > >& x) { v.push_back(x); }
void MapUse52(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)52 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP52_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)52 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP52_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)52 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP52_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)52 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse52(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)52 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse52(std::list<cString, cAllocator<cString, (eMemType)52 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse52(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)52 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)52 > >& x) { v.push_back(x); }
void MapUse57(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)57 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP57_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)57 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP57_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)57 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP57_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)57 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse57(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)57 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse57(std::list<cString, cAllocator<cString, (eMemType)57 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse57(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)57 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)57 > >& x) { v.push_back(x); }
void MapUse59(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)59 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP59_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)59 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP59_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)59 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP59_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)59 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse59(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)59 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse59(std::list<cString, cAllocator<cString, (eMemType)59 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse59(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)59 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)59 > >& x) { v.push_back(x); }
void MapUse64(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)64 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP64_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)64 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP64_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)64 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP64_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)64 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse64(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)64 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse64(std::list<cString, cAllocator<cString, (eMemType)64 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse64(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)64 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)64 > >& x) { v.push_back(x); }
void MapUse69(std::map<unsigned int, unsigned int, std::less<unsigned int>, cAllocator<std::pair<const unsigned int, unsigned int>, (eMemType)69 > >& v, unsigned int k) { v[k] = k; v.erase(k); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP69_0(std::map<const wchar_t*, void*, Fun_Runtime::cwstrless, cAllocator<std::pair<wchar_t const* const, void*>, (eMemType)69 > >& v, const wchar_t* k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP69_1(std::map<unsigned int, void*, std::less<unsigned int>, cAllocator<std::pair<unsigned int const, void*>, (eMemType)69 > >& v, unsigned int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void MapP69_2(std::map<int, void*, std::less<int>, cAllocator<std::pair<int const, void*>, (eMemType)69 > >& v, int k, void* p) { v[k] = p; v.erase(k); v.insert(std::make_pair(k, p)); v.erase(v.begin(), v.end()); v.find(k)->second = v.lower_bound(k)->second; }
void SetUse69(std::set<unsigned int, std::less<unsigned int>, cAllocator<unsigned int, (eMemType)69 > >& v, unsigned int k) { v.insert(k); v.erase(k); v.erase(v.begin(), v.end()); v.insert(v.begin(), k); }
void StrListUse69(std::list<cString, cAllocator<cString, (eMemType)69 > >& v, const cString& x) { v.push_back(x); v.push_front(x); v.erase(v.begin()); v.clear(); }
void WStrUse69(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)69 > > >& v, const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, (eMemType)69 > >& x) { v.push_back(x); }
