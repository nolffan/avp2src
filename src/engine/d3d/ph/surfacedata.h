// The renderer's side of the engine's surfaces, and a blit of one.  Include it
// after <ddraw.h>.

#ifndef __PH_SURFACEDATA_H__
#define __PH_SURFACEDATA_H__

struct OptimizedSurface;

// The render data behind a CSurface.
struct D3DRenderData
{
	LPDIRECTDRAWSURFACE7	m_pSurface;                 // 0x00
	DDSURFACEDESC2	m_Desc;                             // 0x04
	uint32	m_ColorKey;                                 // 0x80
	OptimizedSurface*	m_pOptimized;                   // 0x84
	LTBOOL	m_bTransparent;                             // 0x88
};

struct RenderBlitRequest
{
	D3DRenderData*	m_pSurface;                         // 0x00
	uint32	m_BlitOptions;                              // 0x04
	uint32	m_TransparentColor;                         // 0x08
	LTRect*	m_pSrcRect;                                 // 0x0c
	LTRect*	m_pDestRect;                                // 0x10
	float	m_Alpha;                                    // 0x14
	LTWarpPt*	m_pWarpPts;                             // 0x18
	int	m_nWarpPts;                                     // 0x1c
};

#endif  // __PH_SURFACEDATA_H__
