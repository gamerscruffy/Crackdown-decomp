// z:\rtw\depts\prog\libraries\shared\vfx\cShader.h
// VFX::cShader (name from RuffKing's PDB and the CD2 decomp). Only what the decompiled code uses so far: retail's base
// vtable is 820D845C and derived shaders (cSkidMarksShader, 0x58 bytes, set up by 825AFEE8) start with the virtual
// destructor, then the reload-callback getter (CD2: GetReloadCallback). The rest of the class is not modelled yet.
#ifndef VFX_CSHADER_H
#define VFX_CSHADER_H

namespace VFX
{

class cShader
{
public:
    virtual ~cShader();
};

} // namespace VFX

#endif // VFX_CSHADER_H
