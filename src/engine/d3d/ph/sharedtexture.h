// A texture as the engine shares it with the renderer.

#ifndef __PH_SHAREDTEXTURE_H__
#define __PH_SHAREDTEXTURE_H__

class RTexture;
class CRenderStateList;
struct SharedTexture;
struct WorldPoly;

// A polygon queued behind its texture.
struct QueuedPoly
{
	WorldPoly*	m_pPoly;                                // 0x00
	uint32		m_iFirstVert;                           // 0x04
	uint32		m_nVerts;                               // 0x08
	uint32		m_ClipFlags;                            // 0x0c
	QueuedPoly*	m_pNext;                                // 0x10
	uint32		m_Type;                                 // 0x14
};

// The polygons of one texture in one of the queues.
struct TexQueue
{
	SharedTexture*	m_pTexture;                         // 0x00
	QueuedPoly*		m_pPolys;                           // 0x04
	TexQueue*		m_pNext;                            // 0x08
};

struct SharedTexture
{
	uint8			m_pad_00[0x0c];
	RTexture*		m_pRenderData;                      // 0x0c
	uint8			m_pad_10[0x1c - 0x10];
	TexQueue*		m_Queues[3];                        // 0x1c  lightmapped, gouraud
	SharedTexture*	m_pLinkedTexture;                   // 0x28  a detail texture or an environment map
	uint32			m_LinkType;                         // 0x2c  0: detail
	uint16			m_FrameCode;                        // 0x30
	uint8			m_pad_32[0x34 - 0x32];
	CRenderStateList*	m_pStateList;                   // 0x34
	uint8			m_pad_38[0x3c - 0x38];
	uint32			m_MipShift;                         // 0x3c  the first mipmap used
};

#endif  // __PH_SHAREDTEXTURE_H__
