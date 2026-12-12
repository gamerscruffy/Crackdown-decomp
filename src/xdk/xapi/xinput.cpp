// XDK static library code. The XDK supplied with the project has no Xbox headers. PROVISIONAL parameter names.
typedef unsigned long DWORD;
typedef long NTSTATUS;
typedef void* HANDLE;

extern "C"
{
DWORD XamInputGetKeystrokeEx(DWORD* pdwUserIndex, DWORD dwFlags, void* pKeystroke); // retail 82B67094 (xam import)
}

// retail 827437C0
extern "C" DWORD XInputGetKeystroke(DWORD dwUserIndex, DWORD dwFlags, void* pKeystroke)
{
    if (dwUserIndex == 0xFF)
    {
        dwUserIndex = 0;
        dwFlags |= 0x40000000;
    }
    return XamInputGetKeystrokeEx(&dwUserIndex, dwFlags, pKeystroke);
}
