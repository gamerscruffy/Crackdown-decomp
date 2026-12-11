// z:\rtw\depts\prog\libraries\shared\vfx\cSkidMarks.h
// VFX::cSkidMarks : cNonGameBase, GDb::cDebugPageHandler. Names and member order from RuffKing's PDB; retail is 0x350
// bytes (RuffKing 0x318): cNonGameBase is 0x100 here and retail has one more word, the vertex declaration at +0x128.
// Layout from the constructor 825B0CC0, the destructor 825B0E18, HandleAttributes 825B0FA8 and AllocBuffers 825B1100.
// Vtables: 820D9220 (primary: overrides only the destructor, HandleAttributes and RetName), 820D9324 (CEventHandler:
// HandleEvents), 820D933C, 820D9354 (cRegisteredClass: RetClass/IsA), 820D935C and 820D9374 (cDebugPageHandler).
#ifndef VFX_CSKIDMARKS_H
#define VFX_CSKIDMARKS_H

#include <map>
#include "fundamental/cString.h"
#include "fundamental/Memory.h"
#include <xtl.h>
#include <xboxmath.h>
#include "gameobjectmanager/cNonGameBase.h"
#include "graphicaldebug/cDebugPageHandler.h"
#include "fundamental/cClass.h"

namespace RWS
{
class CAttributePacket;
class CMsg;
}

namespace VFX
{

class cShader;

struct SkidMarkVertex
{
    XMFLOAT3 Position; // +0x00
    XMFLOAT2 UV;       // +0x0C
    float Alpha;       // +0x14
    float Time;        // +0x18
};

class cSkidMarks : public cNonGameBase, public GDb::cDebugPageHandler
{
public:
    enum LoadParameterTypes
    {
        CMD_MaxPoints = 0,
        CMD_FadeTime = 1,
        SIZE_ATTRIBUTE = 2,
        LAST_ATTRIBUTE = 0x7fffffff
    };

    cSkidMarks(const RWS::CAttributePacket& attr); // retail 825B0CC0
    virtual ~cSkidMarks();                         // retail 825B0E18 (deleting 825B0DB0)

    virtual void HandleEvents(RWS::CMsg& msg);                      // CEventHandler +0x14, retail 825B0EF0 (no .pdata)
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 825B0FA8
    virtual const char* RetName();                                  // +0x2C, retail 825B0B00 (no .pdata)
    virtual const Fun_Runtime::cClass& RetClass() const;            // retail 825B0A18 (no .pdata)
    virtual bool IsA(const Fun_Runtime::cClass& TestClass) const;   // retail 825B0A28 (no .pdata)

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825B0A98
    // retail 825B0B10. Builds the class descriptor on first use: class ID 518504671, size 0x350.
    static Fun_Runtime::cClass& StaticCreateClass();
    static const Fun_Runtime::cClass* ms_pcSkidMarksClass; // retail 83194DBC

    static unsigned int GetTextureID(const char* name); // retail 825B1430

private:
    // One index ring per skid texture.
    struct SkidMarkTextureBuffer
    {
        D3DIndexBuffer IndexBuffer;          // +0x00
        unsigned short* Indices;             // +0x20
        unsigned int IndexBufferHead;        // +0x24
        unsigned int IndexBufferTail;        // +0x28
        unsigned int IndexBufferUsed;        // +0x2C
        unsigned int RenderIndexBufferUsed;  // +0x30
        unsigned int RenderIndexBufferHead;  // +0x34
        unsigned int RenderIndexBufferTail;  // +0x38
    };

    void Update(); // RuffKing: Update(const float dt); inlined into HandleEvents, which passes no time
    void AllocBuffers();                                    // retail 825B1100
    void FreeBuffers();                                     // retail 825B1220
    void InitShaders();                                     // retail 825B15A8
    void InitTextureBuffer(const unsigned int texture);    // retail 825B1330

    unsigned int m_FadeTime;          // +0x104 in ticks
    unsigned int m_VertexBufferSize;  // +0x108
    unsigned int m_IndexBufferSize;   // +0x10C
    unsigned int m_VertexBufferMask;  // +0x110
    unsigned int m_IndexBufferMask;   // +0x114
    unsigned int m_NextVertex;        // +0x118
    unsigned int m_Time;              // +0x11C ticks counted by HandleEvents
    unsigned int m_RenderTime;        // +0x120
    SkidMarkVertex* m_pVertices;      // +0x124
    D3DVertexDeclaration* m_pVertexDeclaration; // +0x128 not in RuffKing's class; InitShaders sets it, the destructor releases it
    D3DVertexBuffer m_VertexBuffer;   // +0x12C
    cShader* m_pShader;               // +0x14C
    SkidMarkTextureBuffer m_TextureBuffer[8]; // +0x150
    unsigned int m_QuadBufferUsed;    // +0x330
    unsigned int m_QuadBufferHead;    // +0x334
    unsigned int m_QuadBufferTail;    // +0x338
    unsigned int m_QuadBufferSize;    // +0x33C
    unsigned int m_QuadBufferMask;    // +0x340
    unsigned int* m_pQuadTime;        // +0x344
    unsigned char* m_pQuadTexture;    // +0x348
    float* m_pVertexV;                // +0x34C

    typedef std::map<Fun_Runtime::cString, unsigned int, std::less<Fun_Runtime::cString>,
                     Fun_Runtime::cAllocator<std::pair<const Fun_Runtime::cString, unsigned int>, eMem_Effects> > tTextureIDMap;

    static tTextureIDMap ms_TextureIDs;   // retail 83194DC0 PROVISIONAL name
    static unsigned int ms_NumTextures;   // retail 82DE425C
    static D3DTexture* ms_pTextures[8];   // retail 82D9D8FC
};

extern cSkidMarks* g_pSkidMarks; // retail 82DE4260 (RuffKing's name)

} // namespace VFX

#endif // VFX_CSKIDMARKS_H
