// XDK library object xhv.lib:jitter.obj: not linked, it defines symbols our C++ already defines.
#pragma comment(linker, "/INCLUDE:JBpGetCurrentTime") // retail 82A8D318
#pragma comment(linker, "/INCLUDE:JBpIsHWMReached") // retail 82A8D370
#pragma comment(linker, "/INCLUDE:JBpRecomputeParameters") // retail 82A8D6A8
#pragma comment(linker, "/INCLUDE:JBpSubmitCodecPacket") // retail 82A8D8E0
#pragma comment(linker, "/INCLUDE:JitterBufDestroy") // retail 82A8D978
#pragma comment(linker, "/INCLUDE:JitterBufProcess") // retail 82A8D9F0
#pragma comment(linker, "/INCLUDE:JitterBufSubmitPacket") // retail 82A8DC68
#pragma comment(linker, "/INCLUDE:JitterBufCreate") // retail 82A8DEF0
