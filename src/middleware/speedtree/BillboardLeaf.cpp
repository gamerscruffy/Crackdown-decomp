// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Source\BillboardLeaf.cpp (raw-offset pass; file tail of the path is a guess)
#include "fundamental/Memory.h"

extern void sub_82727290(void* pThis);              // retail 82727290 (base constructor)
extern void sub_827272C8(void* pThis, void* pOther); // retail 827272C8 (base assignment)
extern char Vtbl_820022CC[];                         // retail 820022CC
extern const float Glob_82000A94;                    // retail 82000A94

// retail 827401D0 (PROVISIONAL name)
void* BillboardLeaf_Construct_827401D0(char* pThis)
{
    sub_82727290(pThis);
    *(char**)pThis = Vtbl_820022CC;
    float f = Glob_82000A94;
    pThis[0x20] = 0;
    *(float*)(pThis + 0x38) = f;
    *(float*)(pThis + 0x34) = f;
    *(float*)(pThis + 0x30) = f;
    pThis[0x40] = 0;
    *(float*)(pThis + 0x44) = f;
    *(int*)(pThis + 0x48) = 0;
    return pThis;
}

// retail 82740238 (PROVISIONAL name): copy-assigns from pOther
void* BillboardLeaf_Assign_82740238(char* pThis, char* pOther)
{
    if (pOther != pThis)
    {
        sub_827272C8(pThis, pOther);
        pThis[0x20] = pOther[0x20];
        *(long long*)(pThis + 0x30) = *(long long*)(pOther + 0x30);
        *(long long*)(pThis + 0x38) = *(long long*)(pOther + 0x38);
        pThis[0x40] = pOther[0x40];
        *(float*)(pThis + 0x44) = *(float*)(pOther + 0x44);
        *(int*)(pThis + 0x48) = *(int*)(pOther + 0x48);
    }
    return pThis;
}

// retail 827402B8: PROVISIONAL name; allocate (0x50 bytes), construct and initialise a billboard leaf from pArg
void* BillboardLeaf_Create_827402B8(void* pArg)
{
    void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\BillboardLeaf.cpp", 0x70) char[0x50];
    void* pObj = 0;
    if (pMem != 0)
        pObj = BillboardLeaf_Construct_827401D0((char*)pMem);
    BillboardLeaf_Assign_82740238((char*)pObj, (char*)pArg);
    return pObj;
}

extern int sub_82726F90(void* pStream);                       // retail 82726F90 (reads the next token id)
extern void sub_82726FC8(void* pStream);                      // retail 82726FC8
extern void* sub_82727008(void* pOut, void* pStream);         // retail 82727008 (reads 16 bytes, returns pointer to them)
extern void sub_82726F50(void* pStream);                      // retail 82726F50 (skips the current token's payload)
extern void* sub_8213B778(void* pOutString, const char* pSrc); // retail 8213B778 (std::string ctor, 0x1C bytes)
extern void* sub_827228B8(void* pOutException, void* pString, int nFlag); // retail 827228B8 (exception ctor)
extern void sub_82ABF3B8(void* pObject, void* pThrowInfo);   // retail 82ABF3B8 (_CxxThrowException)
extern char ThrowInfo_820EECF4[];                             // retail 820EECF4
extern const float Glob_82000A98;                             // retail 82000A98 (1/255)

// retail 82740378: PROVISIONAL name; allocate (0x50 bytes) and construct a billboard leaf, then fill it from the token stream
// (stream: +0 = read position, +8 = data buffer) until the 0x1B5D terminator.
void* BillboardLeaf_ReadFromStream_82740378(int* pStream)
{
    void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\BillboardLeaf.cpp", 0xCC) char[0x50];
    char* pLeaf = 0;
    if (pMem != 0)
        pLeaf = (char*)BillboardLeaf_Construct_827401D0((char*)pMem);
    char strTmp[0x1C];
    char excTmp[0x10];
    char vecA[0x10];
    char vecB[0x10];
    int tok = sub_82726F90(pStream);
    do
    {
        switch (tok)
        {
        case 0x1B5E:
            sub_82726FC8(pStream);
            break;
        case 0x1B5F:
        {
            int pos = *pStream;
            *pStream = pos + 1;
            pLeaf[0x20] = *(char*)(pStream[2] + pos);
            break;
        }
        case 0x1B60:
            *pStream = *pStream + 1;
            break;
        case 0x1B62:
        {
            long long* p = (long long*)sub_82727008(vecB, pStream);
            *(long long*)(pLeaf + 0x30) = p[0];
            *(long long*)(pLeaf + 0x38) = p[1];
            break;
        }
        case 0x1B63:
        {
            int pos = *pStream;
            *pStream = pos + 1;
            pLeaf[0x40] = *(char*)(pStream[2] + pos);
            break;
        }
        case 0x1B64:
        {
            int pos = *pStream;
            *pStream = pos + 1;
            *(float*)(pLeaf + 0x44) = (float)((double)*(unsigned char*)(pStream[2] + pos) * Glob_82000A98);
            break;
        }
        case 0x1B65:
            *(int*)(pLeaf + 0x48) = sub_82726F90(pStream);
            break;
        case 0x1B67:
        {
            long long* p = (long long*)sub_82727008(vecA, pStream);
            *(long long*)(pLeaf + 0x10) = p[0];
            *(long long*)(pLeaf + 0x18) = p[1];
            break;
        }
        case 0x1B68:
            sub_82726F50(pStream);
            break;
        default:
            sub_8213B778(strTmp, "malformed billboard leaf");
            sub_827228B8(excTmp, strTmp, 0);
            sub_82ABF3B8(excTmp, ThrowInfo_820EECF4);
            break;
        }
        tok = sub_82726F90(pStream);
    } while (tok != 0x1B5D);
    return pLeaf;
}

// retail 82740148 (PROVISIONAL name): constructor with position (16 bytes at pPos), size, flag and texture index.
void* BillboardLeaf_ConstructAt_82740148(char* pThis, const long long* pPos, float fSize, unsigned char nFlag, int nUnused,
    int nIndex)
{
    sub_82727290(pThis);
    *(char**)pThis = Vtbl_820022CC;
    float f = Glob_82000A94;
    pThis[0x20] = nFlag;
    *(float*)(pThis + 0x38) = f;
    *(float*)(pThis + 0x34) = f;
    *(float*)(pThis + 0x30) = f;
    pThis[0x40] = 0;
    *(float*)(pThis + 0x44) = fSize;
    *(int*)(pThis + 0x48) = nIndex;
    *(long long*)(pThis + 0x10) = pPos[0];
    *(long long*)(pThis + 0x18) = pPos[1];
    return pThis;
}
