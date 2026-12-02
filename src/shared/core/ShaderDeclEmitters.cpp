// Shader-source emitters (PROVISIONAL names): format one fixed HLSL declaration into the buffer at the first argument
// (the register number is the third argument) and return the end of the written text.
extern int FormatToBuffer(char* pBuf, const char* pFmt, ...); // retail 82AB67E0 (sprintf)

char* ShaderDeclEmit_8293FDB8(char* pBuf, int nUnused, int nReg) // retail 8293FDB8
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 MaterialColor : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_8293FE88(char* pBuf, int nUnused, int nReg) // retail 8293FE88
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float3 FogColor : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82940660(char* pBuf, int nUnused, int nReg) // retail 82940660
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float2 fogParams : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_829406A8(char* pBuf, int nUnused, int nReg) // retail 829406A8
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float fogParams : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82940700(char* pBuf, int nUnused, int nReg) // retail 82940700
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 MorphingBlend : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82940AD0(char* pBuf, int nUnused, int nReg) // retail 82940AD0
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 HeightMapLODBlend : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_829416D0(char* pBuf, int nUnused, int nReg) // retail 829416D0
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 PointSizeScale: register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82947540(char* pBuf, int nUnused, int nReg) // retail 82947540
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 ProjectedMapProjection[3] : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82947888(char* pBuf, int nUnused, int nReg) // retail 82947888
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 TextureLightingDirection : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82947920(char* pBuf, int nUnused, int nReg) // retail 82947920
{
    return pBuf + FormatToBuffer(pBuf, "Current.texcoord%d.x = dot(Current.normal.xyz, -TextureLightingDirection.xyz);\n", nReg);
}

char* ShaderDeclEmit_82947C40(char* pBuf, int nUnused, int nReg) // retail 82947C40
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 ShadowVolumeLightDirection: register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82947F80(char* pBuf, int nUnused, int nReg) // retail 82947F80
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 WorldTransform[3] : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82948010(char* pBuf, int nUnused, int nReg) // retail 82948010
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 SphericalHarmonicsCoef[7]: register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82948110(char* pBuf, int nUnused, int nReg) // retail 82948110
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 SphericalHarmonicsOneChannelCoef[3]: register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82948E38(char* pBuf, int nUnused, int nReg) // retail 82948E38
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 EyePosition : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82948EF8(char* pBuf, int nUnused, int nReg) // retail 82948EF8
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 EnvMapProjection[2] : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_82949020(char* pBuf, int nUnused, int nReg) // retail 82949020
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 CubeMapTransform[3] : register(c%d);\n", nReg);
}

char* ShaderDeclEmit_8294C2B8(char* pBuf, int nUnused, int nReg) // retail 8294C2B8
{
    return pBuf + FormatToBuffer(pBuf, "extern uniform float4 AmbientColor : register(c%d);\n", nReg);
}

