// z:\rtw\depts\prog\libraries\shared\hud\base\HUD_cImage.h
// HUD image shader singletons (lazy accessors at 82404860..82404C60). Each instance is a VFX shader object (base ctor
// 823D15D8, shader setup 825AFEE8) and is also published in a global pointer next to the other HUD/core singletons.
#ifndef HUD_CIMAGE_H
#define HUD_CIMAGE_H

// Fixed-address globals (retail 82DE2808..82DE2818).
extern void* g_pSingleton_82DE2808; // cImage
extern void* g_pSingleton_82DE280C; // cColourImage
extern void* g_pSingleton_82DE2810; // cMaskImage
extern void* g_pSingleton_82DE2814; // cDynamicImage
extern void* g_pSingleton_82DE2818; // cDynamicImageArc

#endif // HUD_CIMAGE_H
