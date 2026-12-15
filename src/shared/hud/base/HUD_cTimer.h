#ifndef HUD_CTIMER_H
#define HUD_CTIMER_H

// PROVISIONAL: owning buffer slot used by the HUD timer objects (pointer at +4); retail 82407DD0 replaces it.
struct sHUDBufferSlot { int m_Unknown0; char* m_pData; };

sHUDBufferSlot* ReplaceBuffer_82407DD0(sHUDBufferSlot* pThis, char* pNew);

#endif
