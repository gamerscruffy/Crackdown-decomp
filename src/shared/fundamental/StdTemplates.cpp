// Explicit instantiations of the CRT string and stream templates that retail also instantiates. LTCG emits every member,
// which tools/objdiff_map.txt pairs with its byte- and callee-identical retail copy.
#include "cString.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <locale>

template class std::basic_filebuf<char, std::char_traits<char> >;
template class std::basic_ifstream<char, std::char_traits<char> >;
template class std::basic_ofstream<char, std::char_traits<char> >;
template class std::basic_streambuf<char, std::char_traits<char> >;
template class std::basic_istream<char, std::char_traits<char> >;
template class std::basic_ostream<char, std::char_traits<char> >;
template class std::basic_istringstream<char>;
template class std::basic_ostringstream<char>;
template class std::basic_stringbuf<char>;
template class std::basic_stringbuf<wchar_t>;
template class std::basic_istringstream<wchar_t>;
template class std::basic_ostringstream<wchar_t>;
template class std::basic_filebuf<wchar_t, std::char_traits<wchar_t> >;
template class std::num_get<char>;
template class std::num_put<char>;
template class std::basic_string<char, std::char_traits<char>, std::allocator<char> >;
