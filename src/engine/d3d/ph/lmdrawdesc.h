// A lightmap being drawn into its page (lmsurfaces.cpp).

#ifndef __PH_LMDRAWDESC_H__
#define __PH_LMDRAWDESC_H__

#include "pixelformat.h"

struct WorldPoly;
struct LMTextureList;
class RTexture;

struct LMDrawDesc
{
	LTBOOL		Begin(WorldPoly *pPoly, LTBOOL bCopy, uint32 width, uint32 height);  // 0x100358b3
	LTBOOL		End(LTBOOL bChanged);                   // 0x10035a3f

	void*		m_pData;                                // 0x00
	uint32		m_Pitch;                                // 0x04  bytes
	uint32		m_iSize;                                // 0x08
	PFormat		m_Format;                               // 0x0c
	uint32		m_Width;                                // 0x44
	uint32		m_Height;                               // 0x48
	LMTextureList*	m_pList;                            // 0x4c  its size's textures
	RTexture*	m_pScratch;                             // 0x50
};

#endif  // __PH_LMDRAWDESC_H__
