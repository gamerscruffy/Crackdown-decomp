// z:\rtw\depts\prog\libraries\shared\targeting\cTargeting.cpp (part: the startup message-id registration only so far)
#include "fundamental/Memory.h"

extern void sub_8270FD48(void* pThis, const char* pName, const char* pType); // retail 8270FD48 (registers a named event id)
extern char Vtbl_820CA9B0[];

char g_MsgObjectTargeted[8];     // retail 830CAE68 PROVISIONAL name
char g_MsgObjectTargetLost[8];   // retail 830CAE70 PROVISIONAL name
char g_MsgObjectTargetLocked[8]; // retail 830CAE78 PROVISIONAL name
char g_MsgObjectTargetUnLocked[8]; // retail 830CAE80 PROVISIONAL name
void** g_pTargetedMsgParam;      // retail 82D99134 PROVISIONAL name: 4-byte object, vtable 820CA9B0

// retail 8257F450 PROVISIONAL name (called from core init 82322F28)
void cTargeting_RegisterMessages()
{
    sub_8270FD48(g_MsgObjectTargeted, "iMsgObjectTargeted", "cTargetedMsgParam *");
    sub_8270FD48(g_MsgObjectTargetLost, "iMsgObjectTargetLost", "cTargetedMsgParam *");
    sub_8270FD48(g_MsgObjectTargetLocked, "iMsgObjectTargetLocked", "cTargetedMsgParam *");
    sub_8270FD48(g_MsgObjectTargetUnLocked, "iMsgObjectTargetUnLocked", "cTargetedMsgParam *");
    g_pTargetedMsgParam = (void**)new((eMemType)0, "z:\\rtw\\depts\\prog\\libraries\\shared\\targeting\\cTargeting.cpp", 0x23) char[4];
    if (g_pTargetedMsgParam == 0)
        g_pTargetedMsgParam = 0;
    else
        *g_pTargetedMsgParam = Vtbl_820CA9B0;
}
