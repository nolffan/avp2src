// Sprites and their animations.

#ifndef __SPRITETYPES_H__
#define __SPRITETYPES_H__

class CSpriteFrameQ414
{
public:
	uint32 m_pTexture;                                         // 0x00
};

class CSpriteAnimQ414
{
public:
	uint8             m_pad_00[0x20];
	CSpriteFrameQ414* m_Frames;                                // 0x20
	uint32            m_nFrames;                               // 0x24
	uint32            m_MsAnimLength;                          // 0x28
	uint32            m_MsFrameRate;                           // 0x2c
	uint8             m_pad_30[0x3c - 0x30];   // 0x3c records: 0x00483c91
};

#define SC_PLAYQ414  1
#define SC_LOOPQ414  2

class CSpriteTrackerQ414
{
public:
	void*             m_pSprite;                               // 0x00
	CSpriteAnimQ414*  m_pCurAnim;                              // 0x04
	CSpriteFrameQ414* m_pCurFrame;                             // 0x08
	uint32            m_MsCurTime;                             // 0x0c
	uint32            m_Flags;                                 // 0x10
};

class CSpriteAnimQ474
{
public:
	char   m_sName[32];                                        // 0x00
	void** m_Frames;                                           // 0x20
	uint32 m_nFrames;                                          // 0x24
	uint32 m_MsAnimLength;                                     // 0x28
	uint32 m_MsFrameRate;                                      // 0x2c
	uint32 m_bKeyed;                                           // 0x30
	uint32 m_ColourKey;                                        // 0x34
	uint32 m_bTranslucent;                                     // 0x38
};

class CSpriteQ474
{
public:
	LTLink           m_Link;                                   // 0x00  m_pData
	                                                           //       points at
	                                                           //       the sprite
	CSpriteAnimQ474* m_Anims;                                  // 0x0c
	uint32           m_nAnims;                                 // 0x10
};

class ILTStreamQ474
{
public:
	virtual void _v00() = 0;
	virtual void Release() = 0;                                // slot 0x04
	// ltbasedefs.h's ILTStream order: Read at 0x08 and ErrorStatus at 0x10.
	virtual LTRESULT Read(void* pData, uint32 size) = 0;       // slot 0x08
	virtual LTRESULT ReadString(char* pStr, uint32 max) = 0;   // slot 0x0c
	virtual LTRESULT ErrorStatus() = 0;                        // slot 0x10
};

#endif  // __SPRITETYPES_H__
