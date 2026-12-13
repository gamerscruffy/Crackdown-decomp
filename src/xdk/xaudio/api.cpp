// XDK library object xaudio.lib:api.obj, linked as shipped (no source): tools/objdiff_map.txt lists the
// functions build.py compares with retail.
#pragma comment(lib, "xaudio.lib")
#pragma comment(linker, "/INCLUDE:XAudioVoice_AddRef") // retail 82A49648
#pragma comment(linker, "/INCLUDE:XAudioVoice_Release") // retail 82A496B0
#pragma comment(linker, "/INCLUDE:XAudioVoice_SetEffectState") // retail 82A49718
#pragma comment(linker, "/INCLUDE:XAudioVoice_GetEffectParam") // retail 82A49778
#pragma comment(linker, "/INCLUDE:XAudioVoice_SetEffectParam") // retail 82A497E8
#pragma comment(linker, "/INCLUDE:XAudioVoice_SetVoiceOutput") // retail 82A49858
#pragma comment(linker, "/INCLUDE:XAudioVoice_SetVoiceOutputVolume") // retail 82A498B0
#pragma comment(linker, "/INCLUDE:XAudioVoice_GetVoiceState") // retail 82A49908
#pragma comment(linker, "/INCLUDE:XAudioSourceVoice_SubmitPacket") // retail 82A49960
#pragma comment(linker, "/INCLUDE:XAudioSourceVoice_SubmitSourceBuffer") // retail 82A49A18
#pragma comment(linker, "/INCLUDE:XAudioSourceVoice_Stop") // retail 82A49AC0
#pragma comment(linker, "/INCLUDE:XAudioSourceVoice_SetPacketPosition") // retail 82A49BD8
#pragma comment(linker, "/INCLUDE:XAudioSourceVoice_SetPacketLoopCount") // retail 82A49C30
#pragma comment(linker, "/INCLUDE:XAudioSourceVoice_SetVolume") // retail 82A49C88
#pragma comment(linker, "/INCLUDE:XAudioSourceVoice_SetPitch") // retail 82A49D00
#pragma comment(linker, "/INCLUDE:XAudioSourceVoice_SetFrequencyScale") // retail 82A49D78
#pragma comment(linker, "/INCLUDE:XAudioSubmixVoice_SetVoiceFormat") // retail 82A49DF0
#pragma comment(linker, "/INCLUDE:XAudioShutDown") // retail 82A49F28
#pragma comment(linker, "/INCLUDE:XAudioGetMasteringVoice") // retail 82A49FA8
#pragma comment(linker, "/INCLUDE:XAudioCreateSourceVoice") // retail 82A4A030
#pragma comment(linker, "/INCLUDE:XAudioCreateSubmixVoice") // retail 82A4A090
#pragma comment(linker, "/INCLUDE:XAudioSourceVoice_GetPacketPosition") // retail 82A49B80
#pragma comment(linker, "/INCLUDE:XAudioInitializeEx") // retail 82A49E50
