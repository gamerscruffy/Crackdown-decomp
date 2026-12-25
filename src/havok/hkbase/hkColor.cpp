// hkColor (Havok 4.x) packed ARGB helpers, raw style. PROVISIONAL owner: Havok colour helpers used by the visual debugger
// viewers (callers pass 0-255 channel values / 0-1 floats); sits directly before the hkVisualDebugger code (829F1C08).
extern float g_f820ED464;            // retail 820ED464 (255.0f scale)
extern int sub_829A4B50(float fValue); // retail 829A4B50 (float -> int round)

// retail 829F1AD8: hkColor::rgbFromChars(r, g, b, a) -> 0xAARRGGBB
int LinearHelper_829F1AD8(int r, int g, int b, int a)
{
    return ((((((a & 0xFF) << 8) + (r & 0xFF)) << 8) + (g & 0xFF)) << 8) + (b & 0xFF);
}

// retail 829F1B00: hkColor::rgbFromFloats(r, g, b, a)
int hkColor_RgbFromFloats_829F1B00(float r, float g, float b, float a)
{
    int nA = sub_829A4B50(a * g_f820ED464);
    int nR = sub_829A4B50(r * g_f820ED464);
    int nG = sub_829A4B50(g * g_f820ED464);
    int nB = sub_829A4B50(b * g_f820ED464);
    return ((((((nA & 0xFF) << 8) + (nR & 0xFF)) << 8) + (nG & 0xFF)) << 8) + (nB & 0xFF);
}
