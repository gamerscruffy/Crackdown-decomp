// Syntax-check stand-in for the XDK's xboxmath.h / the Xenon __vector4 builtin (host MSVC only; never
// used for matching). Only the members the decompiled code touches are declared.
#pragma once
typedef union __declspec(align(16)) __vector4
{
    float v[4];
    unsigned int u[4];
    struct { float x, y, z, w; };
} __vector4;
typedef __vector4 XMVECTOR;
typedef struct __declspec(align(16)) _XMMATRIX
{
    XMVECTOR r[4];
} XMMATRIX;
