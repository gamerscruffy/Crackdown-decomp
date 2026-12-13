// XDK library object xhv.lib:engine.obj, linked as shipped (no source): tools/objdiff_map.txt lists the
// functions build.py compares with retail.
#pragma comment(lib, "xhv.lib")
#pragma comment(linker, "/INCLUDE:XHVEngineLock") // retail 82A8BA58
#pragma comment(linker, "/INCLUDE:XHVEngineStartLocalProcessingModes") // retail 82A8BAE0
#pragma comment(linker, "/INCLUDE:XHVEngineStopLocalProcessingModes") // retail 82A8BB50
#pragma comment(linker, "/INCLUDE:XHVEngineUnregisterLocalTalker") // retail 82A8BCA0
#pragma comment(linker, "/INCLUDE:XHVEngineIsHeadsetPresent") // retail 82A8BD28
#pragma comment(linker, "/INCLUDE:XHVEngineGetLocalChatData") // retail 82A8BDB8
#pragma comment(linker, "/INCLUDE:XHVEngineRelease") // retail 82A8C470
#pragma comment(linker, "/INCLUDE:XHVEngineStartRemoteProcessingModes") // retail 82A8C640
#pragma comment(linker, "/INCLUDE:XHVEngineStopRemoteProcessingModes") // retail 82A8C6B0
#pragma comment(linker, "/INCLUDE:XHVEngineUnregisterRemoteTalker") // retail 82A8C828
#pragma comment(linker, "/INCLUDE:XHVEngineIsRemoteTalking") // retail 82A8C948
#pragma comment(linker, "/INCLUDE:XHVEngineSetRemoteTalkerEffectParam") // retail 82A8CA08
#pragma comment(linker, "/INCLUDE:XHVEngineSetPlaybackPriority") // retail 82A8CA90
#pragma comment(linker, "/INCLUDE:XHVEngineSubmitIncomingChatData") // retail 82A8CB00
// static XHVEnginepInitXAudio, retail 82A8B548
// static XHVEnginepMaxPacketsLatestArriving, retail 82A8B800
#pragma comment(linker, "/INCLUDE:XHVEngineRemoveRemoteTalker") // retail 82A8B9B0
#pragma comment(linker, "/INCLUDE:XHVEngineRegisterLocalTalker") // retail 82A8BBE8
// static XHVEnginepCalculateWork, retail 82A8BE90
#pragma comment(linker, "/INCLUDE:XHVEngineSetLocalTalkerOutput") // retail 82A8C1A0
// static XHVEngineDestroy, retail 82A8C300
#pragma comment(linker, "/INCLUDE:XHVEngineDoWork") // retail 82A8C4C8
#pragma comment(linker, "/INCLUDE:XHVEngineRegisterRemoteTalker") // retail 82A8C720
#pragma comment(linker, "/INCLUDE:XHVEngineGetRemoteTalkers") // retail 82A8C888
#pragma comment(linker, "/INCLUDE:XHVWorkerThreadProc") // retail 82A8CB70
#pragma comment(linker, "/INCLUDE:XHVEngineCreate") // retail 82A8CD40
