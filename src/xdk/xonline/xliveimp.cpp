// XDK library object xonline.lib:xliveimp.obj, linked as shipped (no source): tools/objdiff_map.txt lists the
// functions build.py compares with retail.
#pragma comment(lib, "xonline.lib")
#pragma comment(linker, "/INCLUDE:XFriendsCreateEnumerator") // retail 82929850
#pragma comment(linker, "/INCLUDE:XInviteGetAcceptedInfo") // retail 829299B0
#pragma comment(linker, "/INCLUDE:XPresenceCreateEnumerator") // retail 82929DE8
#pragma comment(linker, "/INCLUDE:XPresenceInitialize") // retail 82929F68
#pragma comment(linker, "/INCLUDE:XPresenceSubscribe") // retail 8292A0A0
#pragma comment(linker, "/INCLUDE:XPresenceUnsubscribe") // retail 8292A1E0
#pragma comment(linker, "/INCLUDE:XInviteSend") // retail 82929AE0
#pragma comment(linker, "/INCLUDE:XStorageDownloadToMemory") // retail 8292A320
#pragma comment(linker, "/INCLUDE:XStorageUploadFromMemory") // retail 8292A600
