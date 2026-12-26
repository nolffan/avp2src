// A texture in video memory (d3d_texture.cpp).

#ifndef __PH_RENDERTEXTURE_H__
#define __PH_RENDERTEXTURE_H__

struct IDirectDrawSurface7;
struct SharedTexture;

class RTexture
{
public:
	virtual void	Slot00();
	virtual uint32	GetType();                          // slot 0x04
	virtual LTBOOL	IsTranslucent();                    // slot 0x08
	virtual uint32	GetWidth();                         // slot 0x0c
	virtual uint32	GetHeight();                        // slot 0x10

	float			m_fInvWidth;                        // 0x04
	float			m_fInvHeight;                       // 0x08
	IDirectDrawSurface7*	m_pSurface;                 // 0x0c
	uint32			m_MemoryUse;                        // 0x10
	uint16			m_FrameCode;                        // 0x14
	uint16			m_AlphaRef;                         // 0x16
	RTexture*		m_pTexture;                         // 0x18
	LTLink			m_Link;                             // 0x1c
	uint16			m_Width;                            // 0x28
	uint16			m_Height;                           // 0x2a
	SharedTexture*	m_pSharedTexture;                   // 0x2c
	RTexture*		m_pNext;                            // 0x30  its copy for the next stage
	float			m_DetailTextureScale;               // 0x34
	float			m_DetailTextureAngleC;              // 0x38
	float			m_DetailTextureAngleS;              // 0x3c
	uint16			m_Flags;                            // 0x40
	uint16			m_Stage;                            // 0x42
	uint16			m_LOD;                              // 0x44
	uint8			m_FirstMip;                         // 0x46
	uint8			m_nMipmaps;                         // 0x47
	uint8			m_FormatIndex;                      // 0x48
	uint8			m_TexFlags;                         // 0x49
	uint8			m_pad_4a[0x4c - 0x4a];
};

#endif  // __PH_RENDERTEXTURE_H__
