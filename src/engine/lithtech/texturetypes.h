// The shared texture.

#ifndef __TEXTURETYPES_H__
#define __TEXTURETYPES_H__

// Sprite and polygon lookups follow the same texture to its file and name.
class CRenderFileIdent
{
public:
	uint8 m_pad_00[0x1c];
	char* m_pName;                                              // 0x1c
};

class CTextureFileView
{
public:
	uint8        m_pad_00[0x24];
	CRenderFileIdent* m_pTexRef;                                    // 0x24
};

class WorldSurfaceAvP2
{
public:
	uint8  m_pad_00[0x2c];
	CTextureFileView* m_pTexture;            // 0x2c
	uint32 m_nFlags;                         // 0x30
	uint16 m_nTextureFlags;                  // 0x34
};

#endif  // __TEXTURETYPES_H__
