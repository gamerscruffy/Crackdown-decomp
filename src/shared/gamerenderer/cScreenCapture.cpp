// z:\rtw\depts\prog\libraries\shared\gamerenderer\cScreenCapture.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include <xtl.h>
#include <string.h>
#include <xgraphics.h>
#include "fundamental/cParser.h"
#include "cScreenCapture.h"
#include "commandprocessor/cConsoleCommand.h"
#include "fundamental/inplace.h"
#include <string>
#include "fundamental/Memory.h"
#include <new>

// retail 823B05B0 (no .pdata)
const char* cScreenCapture::RetName() const
{
    return "cScreenCapture";
}

// retail 82B22B28: static initialiser registering the class with the RWS class factory (object 8307635B).
RWS_REGISTERCLASS(cScreenCapture, 0x7C);

extern void* sub_8292F738(int nSize, int nAlign); // retail 8292F738
extern int Wrapper_829328B8(int p0);              // retail 829328B8
extern void sub_827102D0(void* pHandler, void* pId, unsigned short priority); // retail 827102D0 (CEventHandler::LinkMsgToEventHandler)
extern Cmd::cConsoleCommand g_83077F70; // retail 83077F70
extern void sub_823B1F08(void* pObject, wchar_t* pArgs); // retail 823B1F08
extern Cmd::cConsoleCommand g_83077F90; // retail 83077F90
extern void ConsoleCmd_setcapturetiling_823B1F28(void* pObject, wchar_t* pArgs); // retail 823B1F28
extern Cmd::cConsoleCommand g_83077FB0; // retail 83077FB0
extern void sub_823B2018(void* pObject, wchar_t* pArgs); // retail 823B2018
extern Cmd::cConsoleCommand g_83077FD0; // retail 83077FD0
extern void sub_823B2040(void* pObject, wchar_t* pArgs); // retail 823B2040
extern Cmd::cConsoleCommand g_83077FF0; // retail 83077FF0
extern void ConsoleCmd_capname_823B2090(void* pObject, wchar_t* pArgs); // retail 823B2090
extern Cmd::cConsoleCommand g_83078010; // retail 83078010
extern void sub_823B2150(void* pObject, wchar_t* pArgs); // retail 823B2150
extern Cmd::cConsoleCommand g_83078030; // retail 83078030
extern void sub_823B2140(void* pObject, wchar_t* pArgs); // retail 823B2140
extern Cmd::cConsoleCommand g_83078050; // retail 83078050
extern void sub_823B2070(void* pObject, wchar_t* pArgs); // retail 823B2070
extern char Vtbl_82080E3C[]; // retail 82080E3C
extern char Vtbl_820A4228[]; // retail 820A4228
extern char Vtbl_820A425C[]; // retail 820A425C
extern cScreenCapture* g_p82DE26F0; // retail 82DE26F0
extern int g_82DE26F4;              // retail 82DE26F4
extern std::string g_8306F3E0;      // retail 8306F3E0
extern float g_f82C43080;           // retail 82C43080
extern float g_f83077F18;           // retail 83077F18
extern int g_831A4680;              // retail 831A4680
extern int g_831A46A8;              // retail 831A46A8
extern void* sub_827101E0(void* pHandler, int* pId); // retail 827101E0 (CEventHandler message unlink)
extern void sub_8270E458(void* pBase); // retail 8270E458
extern char Vtbl_82075144[]; // retail 82075144
extern int g_831A4BD8;              // retail 831A4BD8 (ERROR_NOT_A_VALID_MESSAGE_ID)

// retail 823B0B60 (PROVISIONAL name): grabs the screen via 823B0698 (texture + lock info + 28-byte surface description) and
// writes it to pFileName as an uncompressed 32bpp BMP (rows flipped, each pixel byte-reversed to little-endian BGRA).
int sub_823B0698(cScreenCapture* pThis, void** ppTexture, void* pLockInfo, void* pDesc); // retail 823B0698
extern void sub_826ACB80(void* pTex, unsigned nBase, unsigned nMip); // retail 826ACB80
extern void D3DResource_Release(void* pResource); // retail D3DResource_Release

static void PutLE16_823B0B60(unsigned char* p, unsigned int v)
{
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
}

static void PutLE32_823B0B60(unsigned char* p, unsigned int v)
{
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
    p[2] = (unsigned char)(v >> 16);
    p[3] = (unsigned char)(v >> 24);
}

int cScreenCapture::SaveBMP(const char* pFileName)
{
    void* pTexture = 0;
    unsigned int aLock[2] = { 0, 0 };   // +4 = locked bits pointer
    unsigned int aDesc[15];             // +4 = width, +8 = height, +0x14 = row pitch
    memset(aDesc, 0, sizeof(aDesc));
    int hr = sub_823B0698(this, &pTexture, aLock, aDesc);
    unsigned int nWidth = aDesc[1];
    unsigned int nHeight = aDesc[2];
    unsigned int nRowBytes = nHeight * 4;
    unsigned int nImageBytes = nRowBytes * nWidth;
    unsigned char hdr[0x36];
    DWORD nWritten = 0;

    PutLE16_823B0B60(hdr + 0x00, 0x4D42); // 'BM'
    PutLE32_823B0B60(hdr + 0x02, nImageBytes + 0x36);
    PutLE32_823B0B60(hdr + 0x06, 0);
    PutLE32_823B0B60(hdr + 0x0A, 0x36);
    PutLE32_823B0B60(hdr + 0x0E, 0x28);
    PutLE32_823B0B60(hdr + 0x12, nWidth);
    PutLE32_823B0B60(hdr + 0x16, nHeight);
    PutLE16_823B0B60(hdr + 0x1A, 1);
    PutLE16_823B0B60(hdr + 0x1C, 0x20);
    PutLE32_823B0B60(hdr + 0x1E, 0);
    PutLE32_823B0B60(hdr + 0x22, nImageBytes);
    PutLE32_823B0B60(hdr + 0x26, 0);
    PutLE32_823B0B60(hdr + 0x2A, 0);
    PutLE32_823B0B60(hdr + 0x2E, 0);
    PutLE32_823B0B60(hdr + 0x32, 0);

    if (hr >= 0)
    {
        HANDLE hFile = CreateFileA(pFileName, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        if (hFile == INVALID_HANDLE_VALUE)
        {
            hr = (int)0x80004005;
        }
        else
        {
            if (!WriteFile(hFile, hdr, 0x36, &nWritten, 0))
            {
                hr = (int)0x80004005;
            }
            else
            {
                unsigned char* pOut = (unsigned char*)::operator new(nImageBytes);
                if (!pOut)
                {
                    hr = (int)0x8007000E;
                }
                else
                {
                    if (nHeight != 0)
                    {
                        const unsigned char* pSrcRow = (const unsigned char*)aLock[1];
                        unsigned char* pDstRow = pOut + (nRowBytes - 4) * nWidth;
                        unsigned int nRows = nHeight;
                        do
                        {
                            const unsigned char* pSrc = pSrcRow;
                            unsigned char* pDst = pDstRow;
                            for (unsigned int x = nWidth; x != 0; x--)
                            {
                                pDst[0] = pSrc[3];
                                pDst[1] = pSrc[2];
                                pDst[2] = pSrc[1];
                                pDst[3] = pSrc[0];
                                pSrc += 4;
                                pDst += 4;
                            }
                            nRows--;
                            pDstRow -= nWidth * 4;
                            pSrcRow += aDesc[5];
                        } while (nRows != 0);
                    }
                    if (!WriteFile(hFile, pOut, nImageBytes, &nWritten, 0))
                        hr = (int)0x80004005;
                    ::operator delete(pOut);
                }
            }
            CloseHandle(hFile);
        }
    }
    if (pTexture)
    {
        unsigned int* pT = (unsigned int*)pTexture;
        sub_826ACB80(pTexture, pT[0x20 / 4] & ~0xFFFu, pT[0x30 / 4] & ~0xFFFu);
        D3DResource_Release(pTexture);
    }
    return hr;
}

// retail 823B0EE8
cScreenCapture::cScreenCapture()
{
    char* p = (char*)this;
    *(int*)(p + 0x4) = 0;
    *(int*)(p + 0x8) = 0;
    *(int*)(p + 0xc) = 0;
    *(int*)(p + 0x10) = 0;
    *(int*)(p + 0x14) = 0;
    *(char**)(p + 0x18) = Vtbl_82080E3C;
    *(int*)(p + 0x1c) = 1;
    *(char**)p = Vtbl_820A4228;
    *(char**)(p + 0x18) = Vtbl_820A425C;
    std::string* pName = (std::string*)(p + 0x44);
    std::string* pFile = (std::string*)(p + 0x60);
    new (pName) std::string;
    new (pFile) std::string;
    g_83077F70.Add(L"screencapture", sub_823B1F08, 0, L"Takes a screenshot", L"capture", true, 0);
    g_83077F90.Add(L"setcapturetiling", ConsoleCmd_setcapturetiling_823B1F28, 0, L"Sets horizontal & vertical screen tiling for captures", L"capture", true, 0);
    g_83077FB0.Add(L"stopmc", sub_823B2018, 0, L"Stops current movie capture", L"capture", true, 0);
    g_83077FD0.Add(L"startmc", sub_823B2040, 0, L"Starts movie capture", L"capture", true, 0);
    g_83077FF0.Add(L"capname", ConsoleCmd_capname_823B2090, 0, L"Sets capture base filename", L"capture", true, 0);
    g_83078010.Add(L"capforcefx", sub_823B2150, 0, L"Force special effects on for captures", L"capture", true, 0);
    g_83078030.Add(L"capdefaultfx", sub_823B2140, 0, L"Use ingame effect settings for captures", L"capture", true, 0);
    g_83078050.Add(L"resetfc", sub_823B2070, 0, L"Resets the frame counter for output filenames back to zero", L"capture", true, 0);
    *(bool*)(p + 0x3c) = false;
    *(bool*)(p + 0x3d) = false;
    g_p82DE26F0 = this;
    *(int*)(p + 0x40) = g_82DE26F4;
    *pFile = g_8306F3E0;
    *pName = std::string("capture");
    *(int*)(p + 0x34) = -1;
    *(float*)(p + 0x30) = g_f82C43080;
    *(int*)(p + 0x28) = 1;
    *(int*)(p + 0x2c) = 1;
    if (g_831A4680 != g_831A4BD8)
        sub_827102D0(p + 0x18, &g_831A4680, 0x8000);
    if (g_831A46A8 != g_831A4BD8)
        sub_827102D0(p + 0x18, &g_831A46A8, 0x8000);
    *(int*)(p + 0x38) = Wrapper_829328B8((int)sub_8292F738(0x90, 0x10));
    if (g_f83077F18 > 0.0001)
    {
        *(float*)(p + 0x30) = g_f83077F18;
        *(bool*)(p + 0x3c) = true;
        *(bool*)(p + 0x3d) = true;
    }
}

// retail 823B1F28
void ConsoleCmd_setcapturetiling_823B1F28(void* pObject, wchar_t* pArgs) // PROVISIONAL name
{
    if (g_p82DE26F0)
    {
        int nX = 0;
        int nY = 0;
        Fun_Runtime::cParser parser;
        parser.InitString(pArgs);
        if (!parser.HaveInt32(&nX))
        {
            nX = 1;
            nY = 1;
        }
        else
        {
            int nSecond = parser.HaveInt32(&nY) ? nY : nX;
            int nFirst = nX;
            if (nFirst < 1)
                nFirst = 1;
            else if (nFirst > 30)
                nFirst = 30;
            if (nSecond < 1)
                nSecond = 1;
            else if (nSecond > 30)
                nSecond = 30;
            nX = nFirst;
            nY = nSecond;
        }
        *(int*)((char*)g_p82DE26F0 + 0x28) = nX;
        *(int*)((char*)g_p82DE26F0 + 0x2c) = nY;
    }
}

// retail 823B2090
void ConsoleCmd_capname_823B2090(void* pObject, wchar_t* pArgs) // PROVISIONAL name
{
    if (g_p82DE26F0)
    {
        Fun_Runtime::cParser parser;
        parser.InitString(pArgs);
        wchar_t aName[100];
        if (parser.HaveString(aName, 100))
            *(std::wstring*)((char*)g_p82DE26F0 + 0x44) = std::wstring(aName);
    }
}

// retail 823B1230: deleting destructor (vtable 820A4228; the CEventHandler base sits at +0x18)
char* cScreenCapture_DeletingDtor_823B1230(char* pThis, unsigned flags)
{
    char* pHandler = pThis + 0x18;
    *(char**)pThis = Vtbl_820A4228;
    *(char**)pHandler = Vtbl_820A425C;
    g_p82DE26F0 = 0;
    void* pRet = sub_827101E0(pHandler, &g_831A46A8);
    sub_827101E0(pRet, &g_831A4680);
    ((std::wstring*)(pThis + 0x60))->~basic_string();
    ((std::wstring*)(pThis + 0x44))->~basic_string();
    *(char**)pHandler = Vtbl_82080E3C;
    *(char**)pThis = Vtbl_82075144;
    sub_8270E458(pThis + 8);
    if (flags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

extern void sub_823B1230(void* pThis, unsigned nFlags); // retail 823B1230 (cScreenCapture scalar deleting destructor)

// retail 823C1280 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cScreenCapture_Slot0_823C1280(char* pThis, unsigned nFlags)
{
    sub_823B1230(pThis - 0x18, nFlags);
}

// retail 823B05C0 PROVISIONAL name: maps a tiled GPU texture format value to the linear format used when reading the
// surface back (-1 = unsupported). Only caller is 823B0698.
int sub_823B05C0(int nFormat)
{
    switch (nFormat)
    {
    case 0x18280186:
    case 0x28280186:
        return 0x18280086;
    case 0x1A20015A:
        return 0x1A20005A;
    case 0x1A22AB60:
        return 0x1A22AA60;
    case 0x2D200199:
        return 0x2D200099;
    case 0x2D22AB9F:
        return 0x2D22AA9F;
    case 0x2D22ABA5:
        return 0x2D22AAA5;
    case 0x2DA2ABA4:
        return 0x2DA2AAA4;
    default:
        return -1;
    }
}

struct cCaptureSource82D07F98
{
    char m_Unknown0[8];
    IDirect3DTexture9* m_pTexture; // +0x08
    char m_UnknownC[0x20 - 0xC];
    unsigned int m_nSamples; // +0x20
};
extern cCaptureSource82D07F98 g_CaptureSource_82D07F98; // retail 82D07F98
extern float g_afUnknown82C43070[6];                    // retail 82C43070

// retail 823B0698 PROVISIONAL name (file and caller SaveBMP): copies the captured surface into a linear A8R8G8B8 texture
// and returns it locked, with its descriptor.
int sub_823B0698(cScreenCapture* pThis, void** ppTexture, void* pLockInfo, void* pDesc)
{
    const D3DFORMAT eLinear = (D3DFORMAT)0x18280086;
    const int nOutOfMemory = (int)0x8007000E;
    bool bKeepFirst = false;
    int hr;
    XGTEXTURE_DESC desc;
    XGTEXTURE_DESC newDesc;
    D3DLOCKED_RECT lock;
    D3DLOCKED_RECT newLock;

    XGGetTextureDesc(g_CaptureSource_82D07F98.m_pTexture, 0, &desc);
    IDirect3DTexture9* pTexture = (IDirect3DTexture9*)D3DDevice_CreateTexture(desc.Width, desc.Height, 1, 1, 0, desc.Format,
                                                                              0, D3DRTYPE_TEXTURE);
    if (!pTexture)
    {
        hr = nOutOfMemory;
    }
    else
    {
        if (g_CaptureSource_82D07F98.m_nSamples <= 1)
            D3DDevice_Resolve((D3DDevice*)pThis, 0, 0, pTexture, 0, 0, 0, 0, g_afUnknown82C43070[5], 0, 0);
        if (g_CaptureSource_82D07F98.m_nSamples > 1)
            bKeepFirst = true;
        XGGetTextureDesc(pTexture, 0, &desc);
        pTexture->LockRect(0, &lock, 0, 0);
        hr = 0;
    }

    if (desc.Format & 0x100)
    {
        RECT rect = { 0, 0, (LONG)desc.Width, (LONG)desc.Height };
        if (hr >= 0)
        {
            IDirect3DTexture9* pNew = (IDirect3DTexture9*)D3DDevice_CreateTexture(
                desc.Width, desc.Height, 1, 1, 0, (D3DFORMAT)sub_823B05C0(desc.Format), 0, D3DRTYPE_TEXTURE);
            if (!pNew)
            {
                hr = nOutOfMemory;
            }
            else
            {
                XGGetTextureDesc(pNew, 0, &newDesc);
                pNew->LockRect(0, &newLock, 0, 0);
                XGUntileSurface(newLock.pBits, newDesc.RowPitch, 0, lock.pBits, desc.RowPitch / desc.BytesPerBlock,
                                desc.HeightInBlocks, &rect, desc.BytesPerBlock);
                hr = 0;
                lock = newLock;
                pTexture->UnlockRect(0);
                if (bKeepFirst)
                    bKeepFirst = false;
                else
                    D3DResource_Release(pTexture);
                memcpy(&desc, &newDesc, sizeof(desc));
                pTexture = pNew;
            }
        }
    }

    if (desc.Format != eLinear && hr >= 0)
    {
        IDirect3DTexture9* pNew = (IDirect3DTexture9*)D3DDevice_CreateTexture(desc.Width, desc.Height, 1, 1, 0, eLinear, 0,
                                                                              D3DRTYPE_TEXTURE);
        if (!pNew)
        {
            hr = nOutOfMemory;
        }
        else
        {
            XGGetTextureDesc(pNew, 0, &newDesc);
            pNew->LockRect(0, &newLock, 0, 0);
            if (desc.Format == (D3DFORMAT)0x1A20005A)
                desc.Format = (D3DFORMAT)0x14C005A;
            hr = XGCopySurface(newLock.pBits, newDesc.RowPitch, newDesc.Width, newDesc.Height, newDesc.Format, 0,
                               lock.pBits, desc.RowPitch, desc.Format, 0, 0, g_afUnknown82C43070[5]);
            if (hr >= 0)
            {
                pTexture->UnlockRect(0);
                if (bKeepFirst)
                    bKeepFirst = false;
                else
                    D3DResource_Release(pTexture);
                memcpy(&desc, &newDesc, sizeof(desc));
                pTexture = pNew;
                lock = newLock;
            }
        }
    }

    if (bKeepFirst && hr >= 0)
    {
        IDirect3DTexture9* pNew = (IDirect3DTexture9*)D3DDevice_CreateTexture(desc.Width, desc.Height, 1, 1, 0, eLinear, 0,
                                                                              D3DRTYPE_TEXTURE);
        if (!pNew)
        {
            hr = nOutOfMemory;
        }
        else
        {
            XGGetTextureDesc(pNew, 0, &newDesc);
            pNew->LockRect(0, &newLock, 0, 0);
            const void* pSource = lock.pBits;
            lock = newLock;
            hr = XGCopySurface(newLock.pBits, newDesc.RowPitch, newDesc.Width, newDesc.Height, newDesc.Format, 0, pSource,
                               desc.RowPitch, desc.Format, 0, 0, g_afUnknown82C43070[5]);
            if (hr >= 0)
            {
                pTexture->UnlockRect(0);
                memcpy(&desc, &newDesc, sizeof(desc));
                pTexture = pNew;
            }
        }
    }

    if (hr < 0)
    {
        *ppTexture = 0;
        return hr;
    }
    *ppTexture = pTexture;
    memcpy(pDesc, &desc, sizeof(desc));
    *(D3DLOCKED_RECT*)pLockInfo = lock;
    return hr;
}

extern const unsigned int* g_pIdentityRows_82B9E754; // retail 82B9E754, four 16-byte rows

// retail 82932800: PROVISIONAL name; resets the capture parameter block (identity transform and defaults).
void cScreenCapture_InitParams_82932800(unsigned int** ppParams)
{
    const unsigned int* pSrc = g_pIdentityRows_82B9E754;
    unsigned int* p = *ppParams;
    for (int i = 0; i < 16; i++)
        p[i] = pSrc[i];
    for (int j = 0x10; j < 0x17; j++)
        p[j] = 0;
    float* f = (float*)p;
    f[0x17] = 1.0f;
    f[0x18] = 1.0f;
    f[0x19] = 1.0f;
    f[0x1A] = 1.0f;
    p[0x1B] = 1;
    f[0x1C] = 1.0f;
    p[0x1E] = 0;
    f[0x1D] = 10.0f;
    p[0x1F] = 0;
    p[0x20] = 0;
    p[0x21] = 0;
    p[0x22] = 0;
}
