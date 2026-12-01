// z:\rtw\depts\prog\libraries\shared\fundamental\dlmalloc.h
// Provisional header: Burn's PDB names only dlmalloc.cpp, so the original may have declared these
// in Memory.cpp instead. Doug Lea's malloc 2.8.x, built with USE_DL_PREFIX; the functions have C
// linkage (Burn's PDB has plain "dlmalloc", no C++ decoration), as malloc.c's own __cplusplus block gives.
#pragma once

#include <stddef.h>

extern "C" {

void* dlmalloc(size_t bytes); // retail 8237F440
void dlfree(void* mem);       // retail 8237F740
int dlmalloc_trim(size_t pad); // stock malloc.c; not in retail (unreferenced)

}
