// XDK library object xhv.lib:micproxy.obj: not linked, it defines symbols our C++ already defines.
#pragma comment(linker, "/INCLUDE:MPpResetPCMBuffer") // retail 82A92618
#pragma comment(linker, "/INCLUDE:MPpVADPass") // retail 82A92808
#pragma comment(linker, "/INCLUDE:MPpSubmitMicPacket") // retail 82A929C8
#pragma comment(linker, "/INCLUDE:MPpSubmitCodecPacket") // retail 82A92A98
#pragma comment(linker, "/INCLUDE:MicProxyUnregister") // retail 82A92B18
#pragma comment(linker, "/INCLUDE:MicProxyProcess") // retail 82A92BD8
#pragma comment(linker, "/INCLUDE:MicProxyDestroy") // retail 82A93118
#pragma comment(linker, "/INCLUDE:MicProxyCreate") // retail 82A932B0
