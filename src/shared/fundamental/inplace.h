// Placement new without the null check: a throw()-less operator new is not tested by the compiler, which gives
// the unchecked member construction retail's constructors show (needed while their classes are unmodelled).
#ifndef INPLACE_H
#define INPLACE_H

#include <stddef.h>

enum eInPlace { kInPlace };
inline void* operator new(size_t, void* p, eInPlace) { return p; }
inline void operator delete(void*, void*, eInPlace) {}

#endif // INPLACE_H
