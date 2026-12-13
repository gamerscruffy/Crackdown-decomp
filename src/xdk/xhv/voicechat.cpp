// XDK library object xhv.lib:voicechat.obj: not linked, it defines symbols our C++ already defines.
// static VCpSubmitCodecPacket, retail 82A88D08
// static VCpProcessLocal, retail 82A88DA8
// static VCpProcessRemote, retail 82A88F60
#pragma comment(linker, "/INCLUDE:VoiceChatStop") // retail 82A89168
#pragma comment(linker, "/INCLUDE:VoiceChatInitialize") // retail 82A89200
#pragma comment(linker, "/INCLUDE:VoiceChatDestroy") // retail 82A892D0
#pragma comment(linker, "/INCLUDE:VoiceChatGetNotificationData") // retail 82A89368
#pragma comment(linker, "/INCLUDE:VoiceChatSetOutputVoice") // retail 82A89498
#pragma comment(linker, "/INCLUDE:VoiceChatSubmitPackets") // retail 82A895E0
#pragma comment(linker, "/INCLUDE:VoiceChatStart") // retail 82A89680
#pragma comment(linker, "/INCLUDE:VoiceChatCreate") // retail 82A896F0
