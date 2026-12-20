// Massive ad client SDK (third-party); PROVISIONAL raw model of the HTTP sub-object constructed by 82AA3538 (embedded in CNetworkManager at +0x60).
extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);
extern void* (*g_pfnRequestAlloc)(int); // retail 82BA37F4
extern const char Glob_82061C44[]; // "ALLOCATION Failed, could not allocate HTTP buffer."
extern void sub_82AA3FD8(void* pThis);
extern const char Glob_82061C78[]; // "Can not set null request"

// retail 82AA41F8 - PROVISIONAL name: allocate the HTTP buffer (+0x20 data, +0x24 cursor, +0x28 used, +0x2C capacity)
long long AI_CHttpClient_AllocBuffer_82AA41F8(char* pThis, int nSize)
{
    char* pBuf = (char*)g_pfnRequestAlloc(nSize);
    *(char**)(pThis + 0x20) = pBuf;
    *(char**)(pThis + 0x24) = pBuf;
    if (pBuf == 0)
    {
        *(int*)(pThis + 0x28) = 0;
        *(int*)(pThis + 0x2C) = 0;
        sub_8294EF18(1, *(int*)(pThis + 0x18), Glob_82061C44);
        return -99;
    }
    *(int*)(pThis + 0x2C) = nSize;
    *(int*)(pThis + 0x28) = 0;
    return 0;
}

// retail 82AA42E0 - PROVISIONAL name: set the current request (allocating the HTTP buffer if needed)
long long AI_CHttpClient_SetRequest_82AA42E0(char* pThis, int pRequest)
{
    if (pRequest == 0)
    {
        *(int*)(pThis + 4) = 0;
        sub_8294EF18(1, *(int*)(pThis + 0x18), Glob_82061C78);
        return -900;
    }
    if (pRequest != *(int*)(pThis + 4))
    {
        if (*(int*)(pThis + 0x20) == 0 || *(int*)(pThis + 0x2C) == 0)
        {
            AI_CHttpClient_AllocBuffer_82AA41F8(pThis, 0x400);
        }
        *(int*)(pThis + 4) = pRequest;
        sub_82AA3FD8(pThis);
    }
    return 0;
}

#include <string.h>
extern void (*g_pfnRequestFree)(void*); // retail 82BA37F0
extern const char Glob_82061C94[]; // "ALLOCATION Failed, could not reallocate HTTP buffer."

// retail 82AA4380 - PROVISIONAL name: grow the HTTP buffer to nSize, keeping the used bytes
long long AI_CHttpClient_ReallocBuffer_82AA4380(char* pThis, int nSize)
{
    if (*(int*)(pThis + 0x20) == 0 || *(int*)(pThis + 0x2C) == 0)
    {
        return AI_CHttpClient_AllocBuffer_82AA41F8(pThis, nSize);
    }
    char* pNew = (char*)g_pfnRequestAlloc(nSize);
    if (pNew == 0)
    {
        sub_8294EF18(1, *(int*)(pThis + 0x18), Glob_82061C94);
        return -99;
    }
    memcpy(pNew, *(void**)(pThis + 0x20), *(int*)(pThis + 0x28));
    g_pfnRequestFree(*(void**)(pThis + 0x20));
    *(char**)(pThis + 0x20) = pNew;
    *(int*)(pThis + 0x2C) = nSize;
    *(char**)(pThis + 0x24) = pNew + *(int*)(pThis + 0x28);
    return 0;
}

#include <stdio.h>
extern const char Glob_82013614[]; // "\r\n"
extern const char Glob_82061ACC[]; // "Can't parse headers if they haven't been fully captured"
extern const char Glob_82061BD0[]; // "Can not read response header"
extern const char Glob_82061BB8[]; // "%*s %d %256[ a-zA-Z0-9]"
extern const char Glob_82061BAC[]; // "HTTP %d %s"
extern const char Glob_82061B94[]; // "Response is chunked."
extern const char Glob_82061B78[]; // "Transfer-Encoding: chunked"
extern const char Glob_82061B70[]; // "%*s %d"
extern const char Glob_82061B60[]; // "Content-Length:"
extern const char Glob_82061B50[]; // "HTTP HEADER %s"
extern const char Glob_82061B38[]; // "Client Error HTTP %d %s"
extern const char Glob_82061B20[]; // "Server Error HTTP %d %s"
extern const char Glob_82061B04[]; // "Unknown HTTP Status %d %s"

// retail 82AA3D70 - PROVISIONAL name: parse the captured response headers (+0x20 data); +8 = error flag, +0x34 = chunked, +0x40 = content length
long long AI_CHttpClient_ParseHeaders_82AA3D70(char* pThis)
{
    if (*(int*)(pThis + 0x30) == 0 || *(int*)(pThis + 0x20) == 0)
    {
        sub_8294EF18(1, *(int*)(pThis + 0x18), Glob_82061ACC);
        return 0;
    }
    char* pLine = strtok(*(char**)(pThis + 0x20), Glob_82013614);
    if (pLine == 0)
    {
        sub_8294EF18(2, *(int*)(pThis + 0x18), Glob_82061BD0);
        return 0;
    }
    int nStatus = 0;
    char szText[0x100];
    szText[0] = 0;
    memset(szText + 1, 0, 0xFF);
    sscanf(pLine, Glob_82061BB8, &nStatus, szText);
    if (nStatus == 200)
    {
        sub_8294EF18(5, *(int*)(pThis + 0x18), Glob_82061BAC, nStatus, szText);
        *(int*)(pThis + 8) = 1;
        pLine = strtok(0, Glob_82013614);
        while (pLine != 0)
        {
            sub_8294EF18(5, *(int*)(pThis + 0x18), Glob_82061B50, pLine);
            if (strstr(pLine, Glob_82061B60) != 0)
                sscanf(pLine, Glob_82061B70, pThis + 0x40);
            if (strstr(pLine, Glob_82061B78) != 0)
            {
                sub_8294EF18(4, *(int*)(pThis + 0x18), Glob_82061B94);
                *(int*)(pThis + 0x34) = 1;
            }
            pLine = strtok(0, Glob_82013614);
        }
        return 1;
    }
    if (nStatus >= 400 && nStatus < 500)
    {
        sub_8294EF18(2, *(int*)(pThis + 0x18), Glob_82061B38, nStatus, szText);
        *(int*)(pThis + 8) = 1;
        // ORIGINAL BUG: the remaining header lines are passed as the log format string
        while ((pLine = strtok(0, Glob_82013614)) != 0)
            sub_8294EF18(2, *(int*)(pThis + 0x18), pLine);
    }
    else if (nStatus >= 500 && nStatus < 600)
    {
        sub_8294EF18(2, *(int*)(pThis + 0x18), Glob_82061B20, nStatus, szText);
        *(int*)(pThis + 8) = 1;
        // ORIGINAL BUG: the remaining header lines are passed as the log format string
        while ((pLine = strtok(0, Glob_82013614)) != 0)
            sub_8294EF18(2, *(int*)(pThis + 0x18), pLine);
    }
    else
    {
        sub_8294EF18(5, *(int*)(pThis + 0x18), Glob_82061B04, nStatus, szText);
        *(int*)(pThis + 8) = 1;
    }
    return 0;
}

extern int sub_82A9BE60(void* pRequest, const void* pData, int nLength); // CRequest::Append
extern void sub_82A9C670(void* pRequest);                               // CRequest::Complete

// retail 82AA4190 - PROVISIONAL name: append received body data to the request; completes it once the content length (+0x40) is reached
bool AI_CHttpClient_AppendBody_82AA4190(char* pThis, const void* pData, int nLength)
{
    sub_82A9BE60(*(void**)(pThis + 4), pData, nLength);
    bool bDone = *(int*)(*(char**)(pThis + 4) + 0x24) == *(int*)(pThis + 0x40);
    if (bDone)
    {
        sub_82A9C670(*(void**)(pThis + 4));
        sub_82AA3FD8(pThis);
        *(int*)(pThis + 4) = 0;
    }
    return bDone;
}

int AI_CHttpClient_ProcessHeaderData_82AA4438(char* pThis, const void* pData, int nLength);
int AI_CHttpClient_ProcessChunkedData_82AA4040(char* pThis, const char* pData, int nLength);
extern void sub_82A9C218(void* pRequest, int nCode);                   // CRequest::Notify

// retail 82AA45E0 - PROVISIONAL name: process received HTTP body data (or end of stream when pData/nLength is 0)
int AI_CHttpClient_ProcessResponse_82AA45E0(char* pThis, const void* pData, int nLength)
{
    char* pRequest = *(char**)(pThis + 4);
    const char* pMsg;
    if (pRequest == 0)
    {
        pMsg = "Can not process response for null request object.";
    }
    else
    {
        if (*(int*)(pRequest + 0x18) == 0x300)
        {
            if (nLength == 0 || pData == 0)
            {
                *(int*)(pThis + 8) = 1;
                if (*(int*)(pRequest + 0x24) == *(int*)(pThis + 0x40))
                {
                    sub_82A9C670(pRequest);
                }
                else
                {
                    sub_8294EF18(1, *(int*)(pThis + 0x18), "Expected Content Length(%d) does not match Actual Content Length(%d)", *(int*)(pThis + 0x40), *(int*)(pRequest + 0x24));
                    sub_82A9C218(*(void**)(pThis + 4), 6);
                }
                sub_82AA3FD8(pThis);
                *(int*)(pThis + 4) = 0;
                return 1;
            }
            if (*(int*)(pThis + 0x30) == 0)
                return AI_CHttpClient_ProcessHeaderData_82AA4438(pThis, pData, nLength);
            if (*(int*)(pThis + 0x34) == 0)
                return AI_CHttpClient_AppendBody_82AA4190(pThis, pData, nLength);
            return AI_CHttpClient_ProcessChunkedData_82AA4040(pThis, (const char*)pData, nLength);
        }
        pMsg = "Trying to process response, but request is not in the proper state.";
    }
    sub_8294EF18(1, *(int*)(pThis + 0x18), pMsg);
    sub_82AA3FD8(pThis);
    return 1;
}

// retail 82AA4438 - PROVISIONAL name: accumulate response bytes until the CRLFCRLF header terminator, then parse the headers and hand the rest to the body handler
int AI_CHttpClient_ProcessHeaderData_82AA4438(char* pThis, const void* pData, int nLength)
{
    int nResult = 0;
    if (pData == 0 || nLength < 0 ||
        (*(int*)(pThis + 0x2C) < *(int*)(pThis + 0x28) + nLength &&
         AI_CHttpClient_ReallocBuffer_82AA4380(pThis, *(int*)(pThis + 0x28) + nLength) != 0) ||
        *(int*)(pThis + 0x24) == 0)
    {
        return 1;
    }
    memcpy(*(void**)(pThis + 0x24), pData, nLength);
    int nTotal = *(int*)(pThis + 0x28) + nLength;
    int nState = 0;
    int nIndex = 0;
    *(int*)(pThis + 0x24) = *(int*)(pThis + 0x24) + nLength;
    *(int*)(pThis + 0x28) = nTotal;
    if (nTotal > 0)
    {
        do
        {
            char c = *(char*)(*(int*)(pThis + 0x20) + nIndex);
            if (nState == 0)
            {
                nState = (c == '\r') ? 1 : 0;
            }
            else if (nState == 1)
            {
                nState = (c == '\n') ? 2 : 0;
            }
            else if (nState == 2)
            {
                nState = (c == '\r') ? 3 : 0;
            }
            else if (nState == 3 && c == '\n')
            {
                nIndex++;
                *(int*)(pThis + 0x28) = nIndex;
                *(int*)(pThis + 0x30) = 1;
                if (nIndex > 0)
                    *(char*)(*(int*)(pThis + 0x20) + nIndex - 1) = 0;
                if (AI_CHttpClient_ParseHeaders_82AA3D70(pThis) == 0)
                {
                    sub_82A9C218(*(void**)(pThis + 4), 6);
                    sub_82AA3FD8(pThis);
                    *(int*)(pThis + 4) = 0;
                    return 1;
                }
                if (*(int*)(pThis + 0x34) == 0)
                    nResult = AI_CHttpClient_AppendBody_82AA4190(pThis, (const char*)*(int*)(pThis + 0x20) + nIndex, nTotal - nIndex);
                else
                    nResult = AI_CHttpClient_ProcessChunkedData_82AA4040(pThis, (const char*)*(int*)(pThis + 0x20) + nIndex, nTotal - nIndex);
                break;
            }
            else
            {
                nState = 0;
            }
            nIndex++;
        } while (nIndex < *(int*)(pThis + 0x28));
    }
    return nResult;
}

// retail 82AA4040 - PROVISIONAL name: decode a chunked-transfer body (chunk size +0x38, bytes received in chunk +0x3C, total +0x40)
int AI_CHttpClient_ProcessChunkedData_82AA4040(char* pThis, const char* pData, int nLength)
{
    int nPos = 0;
    if (nLength > 0)
    {
        unsigned* pChunk = (unsigned*)(pThis + 0x38);
        do
        {
            unsigned nChunk = *pChunk;
            if (nChunk == 0 || *(unsigned*)(pThis + 0x3C) == nChunk)
            {
                if (sscanf(pData + nPos, "%x\r\n", pChunk) == -1)
                {
                    sub_8294EF18(1, *(int*)(pThis + 0x18), "Could not get chunk length.");
                    break;
                }
                char c = pData[nPos];
                while (c != '\n' && nPos < nLength)
                {
                    nPos++;
                    c = pData[nPos];
                }
                nPos++;
                if (nLength < nPos)
                {
                    sub_8294EF18(1, *(int*)(pThis + 0x18), "Buffer overrun while processing chunked data");
                    break;
                }
                *(unsigned*)(pThis + 0x3C) = 0;
                *(unsigned*)(pThis + 0x40) = *pChunk + *(unsigned*)(pThis + 0x40);
                if (*pChunk == 0)
                {
                    sub_82A9C670(*(void**)(pThis + 4));
                    sub_82AA3FD8(pThis);
                    *(int*)(pThis + 4) = 0;
                    return 1;
                }
            }
            else
            {
                int nTake = (int)(nChunk - *(unsigned*)(pThis + 0x3C));
                if (nLength - nPos < nTake)
                    nTake = nLength - nPos;
                sub_82A9BE60(*(void**)(pThis + 4), pData + nPos, nTake);
                nPos += nTake;
                *(unsigned*)(pThis + 0x3C) = *(unsigned*)(pThis + 0x3C) + nTake;
                if (*(unsigned*)(pThis + 0x3C) == *pChunk)
                {
                    nPos += 2;
                    if (nLength < nPos)
                    {
                        sub_8294EF18(1, *(int*)(pThis + 0x18), "Buffer overrun while processing chunked data");
                        break;
                    }
                }
            }
        } while (nPos < nLength);
    }
    return 0;
}
