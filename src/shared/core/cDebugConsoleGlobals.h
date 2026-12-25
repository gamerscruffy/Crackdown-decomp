// Provisional globals shared by the debug console command files (owners not modelled yet).
#ifndef CDEBUGCONSOLEGLOBALS_H
#define CDEBUGCONSOLEGLOBALS_H

extern void* g_pCaptureObject;          // retail 82DE26F0 (defined in cDebugConsoleCommands5.cpp): cScreenCapture instance
extern bool g_bCapForceFx;              // retail 82BA8ECA (defined in cDebugConsoleCommands8.cpp)
extern void* g_apLightShaderObjects[8]; // retail 82DE40E4 (defined in cDebugConsoleCommands8.cpp)
extern float g_f82BAA498;               // retail 82BAA498: display aspect ratio (also used by cCameraManager.cpp)

#endif
