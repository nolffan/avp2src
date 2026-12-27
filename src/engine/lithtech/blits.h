// Blit requests.

#ifndef __BLITS_H__
#define __BLITS_H__

#include "pixelformat.h"

class PFormatS;

class BlitRequestQ40C
{
public:
    BlitRequestQ40C();
    union { PFormat* m_pSrcFormat; PFormatQ40C* m_pSrcScreen; PFormatS* m_pSrcVideo; };
    void*    m_pSrc;
    uint32   m_nSrcPitch;
    void*    m_pSrcPalette;
    union { PFormat* m_pDestFormat; PFormatQ40C* m_pDestScreen; PFormatS* m_pDestVideo; };
    void*    m_pDest;
    uint32   m_nDestPitch;
    uint32   m_nWidth;
    uint32   m_nHeight;
    uint32   m_Flags;
    PFormat  m_SrcFormat;
    PFormat  m_DestFormat;
};

// What the renderer's BlitToScreen, WarpToScreen and BlitFromScreen take.
// The constructor leaves m_TransColor and the warp's points alone.
class CIBlitRequest
{
public:
	CIBlitRequest()
	{
		m_pSurfaceData = LTNULL;
		m_bTransparent = 0;
		m_pSrcRect     = LTNULL;
		m_pDestRect    = LTNULL;
		m_fAlpha       = 1.0f;
	}

	void*   m_pSurfaceData;                  // 0x00
	uint32  m_bTransparent;                  // 0x04
	uint32  m_TransColor;                    // 0x08
	LTRect* m_pSrcRect;                      // 0x0c
	LTRect* m_pDestRect;                     // 0x10
	float   m_fAlpha;                        // 0x14
	void*   m_pPoints;                       // 0x18  a warp only
	uint32  m_nPoints;                       // 0x1c
};

class CBlitterQ40C
{
public:
	LTRESULT Blt(BlitRequestQ40C* pRequest);                   // 0x0045f3d0
	void     ConvertColor(PFormatQ40C* pFormat, HLTCOLOR hColor,
	                      uint32* pOut);                       // 0x0045f5e0
};

#endif  // __BLITS_H__
