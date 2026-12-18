// cNetProp.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetProp.cpp
// PROVISIONAL name: builds the net-prop create record from a source prop (module known by string).

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // retail 82381650, declared only
extern unsigned int g_NetPropDefault_82BA9090;  // DAT_82BA9090
extern unsigned int g_NetPropOutValue_8309153C; // DAT_8309153C

static const char s_cNetProp_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetProp.cpp";

// 82477ED0
void cNetProp_BuildCreateRecord_82477ED0(unsigned int* pOutValue, char* pSrc, unsigned char* pOutType, char* pRec)
{
    *(unsigned int*)(pRec + 8) = *(unsigned int*)(pSrc + 0x60);
    *(unsigned int*)(pRec + 4) = *(unsigned int*)(pSrc + 0x58);
    *(unsigned short*)(pRec + 0xC) = *(unsigned short*)(pSrc + 0x5C);
    pRec[0] = pSrc[0x64];
    unsigned char b = (unsigned char)pSrc[0x65];
    *(unsigned int*)(pRec + 0x10) = 0;
    pRec[3] = 1;
    pRec[1] = b;
    *(void**)(pRec + 0x14) = sub_82381650(0x3E, 0, s_cNetProp_File, 0x71);
    *(unsigned int*)(pRec + 0x20) = *(unsigned int*)(pSrc + 0x70);
    *(unsigned int*)(pRec + 0x1C) = *(unsigned int*)(pSrc + 0x68);
    unsigned short w = *(unsigned short*)(pSrc + 0x6C);
    *(float*)(pRec + 0x28) = 0.0f;
    pRec[0x1B] = 1;
    *(unsigned short*)(pRec + 0x24) = w;
    char* p = (char*)sub_82381650(0xD, 0, s_cNetProp_File, 0x7A);
    unsigned int v = g_NetPropDefault_82BA9090;
    *(char**)(pRec + 0x2C) = p;
    *(unsigned int*)(p + 9) = v;
    *pOutType = 2;
    *pOutValue = g_NetPropOutValue_8309153C;
}
