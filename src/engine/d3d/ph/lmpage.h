// The lightmap pages: a page (lmpaging.cpp) and the pools of its textures
// (lmsurfaces.cpp).  Include it after <ddraw.h>.

#ifndef __PH_LMPAGE_H__
#define __PH_LMPAGE_H__

// The texture base class (vtable 0x100483ac; TU19 has its destructor).
class CLMTextureBase
{
public:
	virtual		~CLMTextureBase() {}
	virtual uint32	GetData()=0;
	virtual uint32	GetPitch()=0;
};

// One lightmap page (vtable 0x100484d0).
class CLMPage : public CLMTextureBase
{
public:
				CLMPage();

	virtual uint32	GetData()		{return 0;}         // 0x10035069 (both)
	virtual uint32	GetPitch()		{return 0;}
	virtual uint32	GetWidth()		{return 64;}        // 0x1003506c (both)
	virtual uint32	GetHeight()		{return 64;}

	uint32	m_Unused04;                                 // 0x04
	uint32	m_Unused08;                                 // 0x08
	uint8*	m_pBits;                                    // 0x0c  the allocation map (4x4 blocks)
	uint32	m_nUsed;                                    // 0x10  pixels used
	uint32	m_TextureSize;                              // 0x14  bytes of texture memory
	uint32	m_Unused18;                                 // 0x18
	LPDIRECTDRAWSURFACE7	m_pSurface;                 // 0x1c
	LTBOOL	m_bDirty;                                   // 0x20
	CLMPage*	m_pNext;                                // 0x24
};

#endif  // __PH_LMPAGE_H__
