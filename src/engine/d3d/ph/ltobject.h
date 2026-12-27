// The engine's objects as the renderer reads them.  LTObject is what they
// share (0x1b0 bytes); the rest of each type follows it.

#ifndef __PH_LTOBJECT_H__
#define __PH_LTOBJECT_H__

struct Attachment;
struct SharedTexture;
struct PSParticle;
struct SpriteEntry;
class ILTCustomDraw;
class WorldBsp;

// `class', as ltbasetypes.h declares it: the word is part of every mangled name.
class LTObject
{
public:
	virtual void	Slot00();
	virtual void	Slot04();
	virtual void	Slot08();
	virtual void	GetBBox(LTVector *pMin, LTVector *pMax);  // slot 0x0c
	virtual void	Slot10();
	virtual void	Slot14();
	virtual void	Slot18();
	virtual void	Slot1c();
	virtual void	Slot20();
	virtual void	Slot24();
	virtual void	Slot28();
	virtual void	Slot2c();
	virtual void	Slot30();
	virtual LTBOOL	HasWorldModel();                    // slot 0x34, the last of the base's

	float			GetRadius()			{return m_Radius;}
	float			GetRadiusSquared()	{return m_Radius * m_Radius;}
	LTVector&		GetPos()			{return m_Pos;}

	uint8			m_pad_004[0x58 - 0x04];
	uint32			m_WTFrameCode;                      // 0x058
	uint8			m_pad_05c[0x88 - 0x5c];
	uint32			m_Flags;                            // 0x088
	uint32			m_Flags2;                           // 0x08c
	uint32			m_FogFlags;                         // 0x090  fog volumes
	uint8			m_ColorR;                           // 0x094
	uint8			m_ColorG;                           // 0x095
	uint8			m_ColorB;                           // 0x096
	uint8			m_ColorA;                           // 0x097
	Attachment*		m_Attachments;                      // 0x098
	LTRotation		m_Rotation;                         // 0x09c
	LTVector		m_Scale;                            // 0x0ac
	uint8			m_pad_0b8[0xbc - 0xb8];
	char			m_ObjectType;                       // 0x0bc
	uint8			m_pad_0bd[0xf4 - 0xbd];
	LTVector		m_MinBox;                           // 0x0f4
	LTVector		m_MaxBox;                           // 0x100
	uint8			m_pad_10c[0x124 - 0x10c];
	uint32			m_InternalFlags;                    // 0x124
	uint8			m_pad_128[0x188 - 0x128];
	union                                               // 0x188
	{
		uint8		m_ClientFlags;
		uint32		m_Flags3;                       //        a model's
	};
	uint8			m_pad_18c[0x190 - 0x18c];
	uint32			m_bInsideBsp;                       // 0x190
	LTVector		m_Pos;                              // 0x194
	LTVector		m_Dims;                             // 0x1a0
	float			m_Radius;                           // 0x1ac
};

class DynamicLight : public LTObject
{
public:
	virtual float	GetRadius(LTObject *pObj);          // slot 0x38

	float			m_LightRadius;                      // 0x1b0
};

class Canvas : public LTObject
{
public:
	void			(*m_Fn)(ILTCustomDraw *pInterface, LTObject *hCanvas, void *pUserData);  // 0x1b0
	void*			m_pFnUserData;                      // 0x1b4
};

class WorldModelInstance : public LTObject
{
public:
	virtual LTBOOL	IsMainWorldModel();                 // slot 0x38

	WorldBsp*		m_pWorldBsp;                        // 0x1b0
	uint8			m_pad_1b4[0x1f8 - 0x1b4];
	LTMatrix		m_Transform;                        // 0x1f8
	LTMatrix		m_BackTransform;                    // 0x238
};

class ParticleSystem : public LTObject
{
public:
	uint8			m_pad_1b0[0x1d0 - 0x1b0];
	PSParticle*		m_pFirstParticle;                   // 0x1d0
	uint8			m_pad_1d4[0x1f0 - 0x1d4];
	SharedTexture*	m_pCurTexture;                      // 0x1f0
	uint8			m_pad_1f4[0x210 - 0x1f4];
	LTVector		m_SystemCenter;                     // 0x210
	float			m_SystemRadius;                     // 0x21c
	uint8			m_pad_220[0x230 - 0x220];
	int32			m_nParticles;                       // 0x230
};

class SpriteInstance : public LTObject
{
public:
	uint8			m_pad_1b0[0x1b4 - 0x1b0];
	void*			m_pCurAnim;                         // 0x1b4
	SpriteEntry*	m_pCurFrame;                        // 0x1b8
	uint8			m_pad_1bc[0x1c4 - 0x1bc];
	HPOLY			m_ClipperPoly;                      // 0x1c4
};

// One frame of a sprite, and the clock that walks the frames.
struct SpriteEntry
{
	SharedTexture*	m_pTex;                             // 0x00
};

struct SpriteTracker
{
	uint8			m_pad_00[0x08];
	SpriteEntry*	m_pCurFrame;                        // 0x08
	uint8			m_pad_0c[0x18 - 0x0c];
};

class PolyGrid : public LTObject
{
public:
	int8*			m_Data;                             // 0x1b0  the heights
	uint16*			m_Indices;                          // 0x1b4
	void*			m_pSprite;                          // 0x1b8
	SpriteTracker	m_SpriteTracker;                    // 0x1bc
	float			m_xPan;                             // 0x1d4
	float			m_yPan;                             // 0x1d8
	float			m_xScale;                           // 0x1dc
	float			m_yScale;                           // 0x1e0
	uint32			m_nTris;                            // 0x1e4
	uint32			m_nIndices;                         // 0x1e8
	LTLink			m_LeafLinks;                        // 0x1ec
	uint32			m_Width;                            // 0x1f8
	uint32			m_Height;                           // 0x1fc
	PGColor			m_ColorTable[256];                  // 0x200
};

#endif  // __PH_LTOBJECT_H__
