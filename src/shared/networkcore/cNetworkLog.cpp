// networkcore\cNetworkLog (part: the logging entry point). Member offsets PROVISIONAL.
#include <stdarg.h>
#include "fundamental/cString.h"
#include "cNetComm.h"

extern void sub_82AB9DE0(void* pDest, const void* pSrc, int nCount); // retail 82AB9DE0

// retail 82468DE8: formats into a stack buffer, copies it into the log's message buffer and marks it pending.
void NetworkCoreLog(cNetworkLog* pLog, const wchar_t* szFormat, ...)
{
    wchar_t buf[0x400];
    va_list ap;
    va_start(ap, szFormat);
    Fun_Runtime::Fun_vsnwprintf(buf, 0x400, szFormat, ap);
    va_end(ap);
    sub_82AB9DE0(pLog, buf, 0xfe);
    *(short*)((char*)pLog + 0x1fc) = 0;
    *((char*)pLog + 0x1fe) = 1;
}
