#pragma once
// Global vector-like containers whose atexit destructors release a plain buffer (PROVISIONAL names).
struct sStaticVector { int m_Unknown0; char* m_pBegin; char* m_pEnd; char* m_pCapEnd; };
extern sStaticVector g_StaticVector_82DF3D78; // retail 82DF3D78 - 4 (begin at +4)
extern sStaticVector g_StaticVector_8306D7C8; // retail 8306D7C8
extern sStaticVector g_StaticVector_83071088; // retail 83071088
extern sStaticVector g_StaticVector_83194EDC; // retail 83194EDC
extern sStaticVector g_StaticVector_831A4650; // retail 831A4650
extern sStaticVector g_StaticVector_835D4464; // retail 835D4464
