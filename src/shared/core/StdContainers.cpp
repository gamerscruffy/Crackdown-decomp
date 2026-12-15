#include <fstream>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <locale>
template class std::basic_filebuf<wchar_t, std::char_traits<wchar_t> >;
template class std::numpunct<char>;
template class std::numpunct<wchar_t>;
template class std::num_get<char>;
template class std::num_get<wchar_t>;
template class std::num_put<char>;
template class std::num_put<wchar_t>;
template class std::vector<int>;
template class std::vector<float>;
template class std::vector<unsigned int>;
template class std::vector<unsigned char>;
template class std::vector<unsigned short>;
template class std::vector<void *>;
template class std::vector<__int64>;
template class std::list<int>;
template class std::list<float>;
template class std::list<unsigned int>;
template class std::list<unsigned char>;
template class std::list<unsigned short>;
template class std::list<void *>;
template class std::list<__int64>;
template class std::deque<int>;
template class std::deque<float>;
template class std::deque<unsigned int>;
template class std::deque<unsigned char>;
template class std::deque<unsigned short>;
template class std::deque<void *>;
template class std::deque<__int64>;
template class std::set<int>;
template class std::map<int, int>;
template class std::set<unsigned int>;
template class std::map<unsigned int, int>;
template class std::set<unsigned __int64>;
template class std::map<unsigned __int64, int>;
