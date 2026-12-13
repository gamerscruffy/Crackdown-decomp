// XDK library object xhv.lib:ldpda.obj: not linked, it defines symbols our C++ already defines.
// static CalcMaskEnvelope, retail 82A94100
// static CalcRSbyPower, retail 82A942D8
// static SelectPeaks, retail 82A94438
#pragma comment(linker, "/INCLUDE:NellyLDPDA") // retail 82A945E8
#pragma comment(linker, "/INCLUDE:NellyInitLDPDA") // retail 82A94818
