// z:\rtw\depts\prog\libraries\shared\vfx\cLightData.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cLightData.h"

// retail 82B40530: static initialiser registering the class with the RWS class factory (object 83194EA5).
RWS_REGISTERCLASS(cLightData, 0x140);

// retail 82B40580: static initialiser registering the class with the RWS class factory (object 83194EA6).
RWS_REGISTERCLASS(cBillboardLightData, 0x6C);

// retail 82B405D0: static initialiser registering the class with the RWS class factory (object 83194EA7).
RWS_REGISTERCLASS(cAfterLightData, 0x110);
