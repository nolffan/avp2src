// What the current Direct3D device can do (d3d_init.cpp).  Include it
// after <d3d.h>.

#ifndef __PH_D3DCAPS_H__
#define __PH_D3DCAPS_H__

struct D3DCaps
{
	LTBOOL			m_bSrcBlendSrcColor;                // 0x000
	LTBOOL			m_bDestBlendSrcAlpha;               // 0x004
	LTBOOL			m_bTBlendAdd;                       // 0x008
	LTBOOL			m_bTBlendModulate;                  // 0x00c
	LTBOOL			m_bDither;                          // 0x010
	LTBOOL			m_bDrawPrim;                        // 0x014
	LTBOOL			m_bVidMemTextures;                  // 0x018
	LTBOOL			m_bSysMemTextures;                  // 0x01c
	LTBOOL			m_bAGPTextures;                     // 0x020
	int32			m_nZBufferBits;                     // 0x024
	int32			m_nDeviceBits;                      // 0x028
	uint32			m_dwTextureMem;                     // 0x02c
	uint32			m_dwVideoMem;                       // 0x030
	LTBOOL			m_bSurfacesLargerThanScreen;        // 0x034
	D3DDEVICEDESC7	m_Desc;                             // 0x038
	D3DPRIMCAPS		m_TriCaps;                          // 0x124
};

#endif  // __PH_D3DCAPS_H__
