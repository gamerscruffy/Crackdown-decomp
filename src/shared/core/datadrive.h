// Header-static drive root (name and header made up: no PDB or CD2 evidence). Retail: one 60-byte dynamic
// initialiser per including TU (e.g. 82AF87B0) builds a cString from "D:\\" (82065E8C) through
// cString(const char*) 8213C638 and registers its destructor with atexit. 98 copies in retail.
#ifndef CORE_DATADRIVE_H
#define CORE_DATADRIVE_H

#include "fundamental/cString.h"

static Fun_Runtime::cString sDATA_DRIVE("D:\\");

#endif // CORE_DATADRIVE_H
