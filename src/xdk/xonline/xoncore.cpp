// XDK library object xonline.lib:xoncore.obj, linked as shipped (no source): tools/objdiff_map.txt lists the
// functions build.py compares with retail.
#pragma comment(lib, "xonline.lib")
#pragma comment(linker, "/INCLUDE:XOnlineGetNatType") // retail 8292B460
#pragma comment(linker, "/INCLUDE:XOnlineStartup") // retail 8292B400
#pragma comment(linker, "/INCLUDE:?XLookupSchemaIndexFromOrdinal@@YAJKPAK@Z") // retail 8292B520
#pragma comment(linker, "/INCLUDE:?XOnlinepGetContextSize@@YAJKKKKPAK00@Z") // retail 8292B5A8
#pragma comment(linker, "/INCLUDE:?XOnlineSetupUserBuffer@@YAJKKKKPAEK0KPAU_XOVERLAPPED@@PAPAEPAKKPAPAVCXLiveAsyncTask@@@Z") // retail 8292B648
#pragma comment(linker, "/INCLUDE:?XOnlineMarshalArguments@@YAJPAEKKKKPAVCArgumentList@@0PAK@Z") // retail 8292B730
