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

void PushBack1_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)1 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush1_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)1 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack1_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)1 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush1_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)1 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack1_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)1 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush1_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)1 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr1(std::vector<cString, cAllocator<cString, (eMemType)1 > >& v, const cString& x) { v.push_back(x); }
void PushBack3_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)3 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush3_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)3 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack3_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)3 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush3_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)3 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack3_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)3 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush3_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)3 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr3(std::vector<cString, cAllocator<cString, (eMemType)3 > >& v, const cString& x) { v.push_back(x); }
void PushBack5_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)5 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush5_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)5 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack5_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)5 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush5_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)5 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack5_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)5 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush5_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)5 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr5(std::vector<cString, cAllocator<cString, (eMemType)5 > >& v, const cString& x) { v.push_back(x); }
void PushBack17_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)17 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush17_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)17 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack17_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)17 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush17_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)17 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack17_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)17 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush17_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)17 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr17(std::vector<cString, cAllocator<cString, (eMemType)17 > >& v, const cString& x) { v.push_back(x); }
void PushBack19_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)19 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush19_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)19 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack19_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)19 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush19_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)19 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack19_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)19 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush19_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)19 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr19(std::vector<cString, cAllocator<cString, (eMemType)19 > >& v, const cString& x) { v.push_back(x); }
void PushBack34_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)34 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush34_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)34 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack34_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)34 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush34_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)34 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack34_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)34 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush34_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)34 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr34(std::vector<cString, cAllocator<cString, (eMemType)34 > >& v, const cString& x) { v.push_back(x); }
void PushBack35_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)35 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush35_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)35 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack35_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)35 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush35_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)35 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack35_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)35 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush35_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)35 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr35(std::vector<cString, cAllocator<cString, (eMemType)35 > >& v, const cString& x) { v.push_back(x); }
void PushBack38_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)38 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush38_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)38 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack38_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)38 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush38_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)38 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack38_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)38 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush38_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)38 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr38(std::vector<cString, cAllocator<cString, (eMemType)38 > >& v, const cString& x) { v.push_back(x); }
void PushBack42_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)42 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush42_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)42 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack42_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)42 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush42_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)42 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack42_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)42 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush42_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)42 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr42(std::vector<cString, cAllocator<cString, (eMemType)42 > >& v, const cString& x) { v.push_back(x); }
void PushBack44_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)44 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush44_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)44 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack44_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)44 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush44_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)44 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack44_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)44 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush44_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)44 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr44(std::vector<cString, cAllocator<cString, (eMemType)44 > >& v, const cString& x) { v.push_back(x); }
void PushBack51_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)51 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush51_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)51 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack51_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)51 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush51_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)51 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack51_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)51 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush51_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)51 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr51(std::vector<cString, cAllocator<cString, (eMemType)51 > >& v, const cString& x) { v.push_back(x); }
void PushBack52_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)52 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush52_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)52 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack52_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)52 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush52_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)52 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack52_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)52 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush52_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)52 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr52(std::vector<cString, cAllocator<cString, (eMemType)52 > >& v, const cString& x) { v.push_back(x); }
void PushBack57_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)57 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush57_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)57 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack57_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)57 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush57_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)57 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack57_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)57 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush57_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)57 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr57(std::vector<cString, cAllocator<cString, (eMemType)57 > >& v, const cString& x) { v.push_back(x); }
void PushBack59_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)59 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush59_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)59 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack59_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)59 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush59_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)59 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack59_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)59 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush59_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)59 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr59(std::vector<cString, cAllocator<cString, (eMemType)59 > >& v, const cString& x) { v.push_back(x); }
void PushBack64_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)64 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush64_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)64 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack64_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)64 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush64_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)64 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack64_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)64 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush64_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)64 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr64(std::vector<cString, cAllocator<cString, (eMemType)64 > >& v, const cString& x) { v.push_back(x); }
void PushBack69_0(std::vector<sPushed*, cAllocator<sPushed*, (eMemType)69 > >& v, sPushed * const& x) { v.push_back(x); }
void ListPush69_0(std::list<sPushed*, cAllocator<sPushed*, (eMemType)69 > >& v, sPushed * const& x) { v.push_back(x); }
void PushBack69_1(std::vector<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)69 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void ListPush69_1(std::list<sPushedRec<2>, cAllocator<sPushedRec<2>, (eMemType)69 > >& v, sPushedRec<2> const& x) { v.push_back(x); }
void PushBack69_2(std::vector<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)69 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void ListPush69_2(std::list<sPushedRec<4>, cAllocator<sPushedRec<4>, (eMemType)69 > >& v, sPushedRec<4> const& x) { v.push_back(x); }
void PushStr69(std::vector<cString, cAllocator<cString, (eMemType)69 > >& v, const cString& x) { v.push_back(x); }
