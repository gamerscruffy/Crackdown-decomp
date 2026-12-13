// XDK library object xonline.lib:endian.obj: not linked, it defines symbols our C++ already defines.
#pragma comment(linker, "/INCLUDE:?GetDataAndAdvance@CBaseEndianBuffer@@IAAJPAXPAKH@Z") // retail 8292CD60
#pragma comment(linker, "/INCLUDE:?WriteBytes@CBaseEndianBuffer@@QAAJPAEK@Z") // retail 8292CE40
#pragma comment(linker, "/INCLUDE:?GetByte@CBaseEndianBuffer@@QAAJPAE@Z") // retail 8292D0A0
#pragma comment(linker, "/INCLUDE:?GetWord@CBaseEndianBuffer@@QAAJPAG@Z") // retail 8292D0F8
#pragma comment(linker, "/INCLUDE:?GetData@CBaseEndianBuffer@@QAAJPAEPAK@Z") // retail 8292D128
