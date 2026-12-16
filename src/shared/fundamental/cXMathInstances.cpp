// Out-of-line copies of XDK xboxmath inline functions that retail contains (XMQuaternionSlerpV 8224B150,
// XMVectorATan2 8224B278, XMMatrixRotationX 824091C8, XMMatrixRotationZ 82409288,
// XMConvertFloatToHalfStream 826012D0). Taking their addresses makes our build emit them.
#include <xtl.h>
#include <xboxmath.h>

void* g_apXMathInstances[] =
{
    (void*)&XMQuaternionSlerpV,
    (void*)&XMVectorATan2,
    (void*)&XMMatrixRotationX,
    (void*)&XMMatrixRotationZ,
    (void*)&XMConvertFloatToHalfStream,
};
