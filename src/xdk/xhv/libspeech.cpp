// XDK library object xhv.lib:libspeech.obj: not linked, it defines symbols our C++ already defines.
#pragma comment(linker, "/INCLUDE:NellyDurbin") // retail 82A95BF0
// static NellySeevocPeaksFast, retail 82A95D30
#pragma comment(linker, "/INCLUDE:NellySeevocFlattop") // retail 82A95EC0
#pragma comment(linker, "/INCLUDE:NellySTFTpeaks") // retail 82A96150
#pragma comment(linker, "/INCLUDE:NellySquareLawPeaks") // retail 82A962D8
