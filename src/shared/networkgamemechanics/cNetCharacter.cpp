// cNetCharacter.cpp - owner evidenced by retail path string
// z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetCharacter.cpp
#include <stddef.h>

extern int g_nSessionOk_8309153C; // DAT_8309153C
void* operator new(size_t nSize, int eMemType, const char* pFile, int nLine);

static const char kFile[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetCharacter.cpp";
extern const float g_fOne_820722DC; // retail 820722DC

// PROVISIONAL name: builds the nine-channel snapshot descriptor (pDst) from pSrc.
// retail 82471518
int* cNetCharacter_BuildSnapshot_82471518(int* pOut, char* pSrc, unsigned char* pCount, char* pDst)
{
    float fOne = g_fOne_820722DC;

    *(int*)(pDst + 0x8) = *(int*)(pSrc + 0x60);
    *(int*)(pDst + 0x4) = *(int*)(pSrc + 0x58);
    *(short*)(pDst + 0xC) = *(short*)(pSrc + 0x5C);
    pDst[0] = pSrc[0x64];
    *(float*)(pDst + 0x10) = fOne;
    pDst[3] = 1;
    pDst[1] = pSrc[0x65];
    *(void**)(pDst + 0x14) = operator new(0x55, 0, kFile, 0xC1);

    *(int*)(pDst + 0x20) = *(int*)(pSrc + 0x70);
    *(int*)(pDst + 0x1C) = *(int*)(pSrc + 0x68);
    *(float*)(pDst + 0x28) = fOne;
    pDst[0x1B] = 1;
    *(short*)(pDst + 0x24) = *(short*)(pSrc + 0x6C);
    *(void**)(pDst + 0x2C) = operator new(0x35, 0, kFile, 0xC8);

    *(int*)(pDst + 0x38) = *(int*)(pSrc + 0x80);
    *(int*)(pDst + 0x34) = *(int*)(pSrc + 0x78);
    *(float*)(pDst + 0x40) = fOne;
    pDst[0x33] = 1;
    *(short*)(pDst + 0x3C) = *(short*)(pSrc + 0x7C);
    *(void**)(pDst + 0x44) = operator new(0x1A, 0, kFile, 0xD0);

    *(int*)(pDst + 0x50) = *(int*)(pSrc + 0x90);
    *(int*)(pDst + 0x4C) = *(int*)(pSrc + 0x88);
    *(short*)(pDst + 0x54) = *(short*)(pSrc + 0x8C);
    *(float*)(pDst + 0x58) = fOne;
    pDst[0x4B] = 1;
    pDst[0x49] = pSrc[0x95];
    *(void**)(pDst + 0x5C) = operator new(0x13, 0, kFile, 0xDA);

    *(int*)(pDst + 0x68) = *(int*)(pSrc + 0xA0);
    *(int*)(pDst + 0x64) = *(int*)(pSrc + 0x98);
    *(short*)(pDst + 0x6C) = *(short*)(pSrc + 0x9C);
    *(float*)(pDst + 0x70) = fOne;
    pDst[0x63] = 1;
    pDst[0x61] = pSrc[0xA5];
    *(void**)(pDst + 0x74) = operator new(0x35, 0, kFile, 0xE3);

    *(int*)(pDst + 0x80) = *(int*)(pSrc + 0xB0);
    *(int*)(pDst + 0x7C) = *(int*)(pSrc + 0xA8);
    *(short*)(pDst + 0x84) = *(short*)(pSrc + 0xAC);
    *(float*)(pDst + 0x88) = fOne;
    pDst[0x7B] = 1;
    pDst[0x79] = pSrc[0xB5];
    *(void**)(pDst + 0x8C) = operator new(0xF, 0, kFile, 0xEC);

    *(int*)(pDst + 0x98) = *(int*)(pSrc + 0xC0);
    *(int*)(pDst + 0x94) = *(int*)(pSrc + 0xB8);
    *(short*)(pDst + 0x9C) = *(short*)(pSrc + 0xBC);
    *(float*)(pDst + 0xA0) = fOne;
    pDst[0x93] = 1;
    pDst[0x91] = pSrc[0xC5];
    *(void**)(pDst + 0xA4) = operator new(0x1E, 0, kFile, 0xF5);

    *(int*)(pDst + 0xB0) = *(int*)(pSrc + 0xD0);
    *(int*)(pDst + 0xAC) = *(int*)(pSrc + 0xC8);
    *(float*)(pDst + 0xB8) = fOne;
    pDst[0xAB] = 1;
    *(short*)(pDst + 0xB4) = *(short*)(pSrc + 0xCC);
    *(void**)(pDst + 0xBC) = operator new(0xA, 0, kFile, 0xFD);

    *(int*)(pDst + 0xC8) = *(int*)(pSrc + 0xE0);
    *(int*)(pDst + 0xC4) = *(int*)(pSrc + 0xD8);
    *(float*)(pDst + 0xD0) = fOne;
    pDst[0xC3] = 1;
    *(short*)(pDst + 0xCC) = *(short*)(pSrc + 0xDC);
    *(int*)(pDst + 0xD4) = 0;

    *pCount = 9;
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}

// retail 82471460: vtable 820AE7B0 slot 7 (PROVISIONAL name): default replication channel settings, returns the
// session-ok status (hidden return buffer).
unsigned int* cNetCharacter_Slot7_82471460(unsigned int* pOut, char* pRec)
{
    *(int*)(pRec + 0x60) = 0;
    *(char*)(pRec + 0x65) = 0;
    *(int*)(pRec + 0x70) = 0;
    *(int*)(pRec + 0x78) = 0;
    *(short*)(pRec + 0x7C) = 0;
    *(int*)(pRec + 0x88) = 0;
    *(short*)(pRec + 0x8C) = 0;
    *(char*)(pRec + 0x95) = 0;
    *(int*)(pRec + 0x98) = 0;
    *(short*)(pRec + 0x9C) = 0;
    *(char*)(pRec + 0xA5) = 0;
    *(int*)(pRec + 0xA8) = 0;
    *(short*)(pRec + 0xAC) = 0;
    *(char*)(pRec + 0xB5) = 0;
    *(int*)(pRec + 0xB8) = 0;
    *(short*)(pRec + 0xBC) = 0;
    *(char*)(pRec + 0xC5) = 0;
    *(int*)(pRec + 0xD0) = 0;
    *(int*)(pRec + 0xD8) = 0;
    *(short*)(pRec + 0xDC) = 0;
    *(int*)(pRec + 0x58) = 1;
    *(short*)(pRec + 0x5C) = 200;
    *(char*)(pRec + 0x64) = 1;
    *(int*)(pRec + 0x68) = 1;
    *(short*)(pRec + 0x6C) = 500;
    *(int*)(pRec + 0x80) = 1;
    *(int*)(pRec + 0x90) = 1;
    *(int*)(pRec + 0xA0) = 1;
    *(int*)(pRec + 0xB0) = 1;
    *(int*)(pRec + 0xC0) = 1;
    *(int*)(pRec + 0xC8) = 1;
    *(short*)(pRec + 0xCC) = 1000;
    *(int*)(pRec + 0xE0) = 1;
    pRec[0x25] += 9;
    *pOut = g_nSessionOk_8309153C;
    return pOut;
}
