// Pathing check wrappers (retail strings "VisibleGo", "VisibilityCheck" in the AI pathing registration tables).
// PROVISIONAL layouts: owner class is not modeled.
struct cPathCheckInfo { char m_Unknown00[0x14]; int m_Field14; };
struct cPathCheckParams { char m_Unknown00[4]; float m_Value04; };
struct cPathCheckOwner
{
    char m_Unknown00[4];
    cPathCheckInfo* m_pInfo;
    char m_Unknown08[0x10C - 8];
    char m_Sub10C[0x154 - 0x10C];
    cPathCheckParams* m_pParams;
};

extern bool PathVisibilityTest_82185F18(void* sub, int a, int mode, int b, int c, float f); // retail 82185F18

// retail 82A3BBE8
bool VisibilityCheck_82A3BBE8(cPathCheckOwner* pThis, int a, int unused, int b)
{
    return PathVisibilityTest_82185F18(pThis->m_Sub10C, a, 2, b, pThis->m_pInfo->m_Field14, pThis->m_pParams->m_Value04) == 0;
}
