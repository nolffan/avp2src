// The world as the renderer reads it (the engine's): its models, their BSPs,
// its tree and its light grid.

#ifndef __PH_WORLDBSP_H__
#define __PH_WORLDBSP_H__

#include "worldpoly.h"

struct LMPagerHooks;
struct LightAnim;

// A polygon's header, kept apart from the polygons.
struct WorldPolyHeader
{
	uint8	m_pad_00[0x2c];
	uint16	m_FrameCode;                                // 0x2c
	uint8	m_pad_2e[0x30 - 0x2e];
};

// A leaf of the visibility tree.
struct BspLeaf
{
	uint8	m_pad_00[0x0c];
	LTLink	m_Objects;                                  // 0x0c
};

class WorldBsp
{
public:
	virtual uint32	GetBspType();                      // slot 0x00
	virtual Node*	GetRootNode();                     // slot 0x04
	virtual HPOLY	MakeHPoly(const Node *pNode);      // slot 0x08
	virtual WorldPoly*	GetPolyFromHPoly(HPOLY hPoly);  // slot 0x0c
	virtual void	Slot10();
	virtual void	Slot14();
	virtual void	Slot18();
	virtual void	Slot1c();
	virtual void	Slot20();
	virtual void	Slot24();
	virtual float	GetBoundRadius();                  // slot 0x28
	virtual void	ForEachLightAnimPoly(LMPagerHooks *pHooks);  // slot 0x2c

	uint8	m_pad_04[0x20 - 0x04];
	WorldPoly**	m_LMPolies;                           // 0x20
	uint32	m_nLMPolies;                              // 0x24
	uint8	m_pad_28[0x54 - 0x28];
	WorldPoly**	m_TerrainPolies;                        // 0x54
	uint32	m_nTerrainPolies;                           // 0x58
	uint8	m_pad_5c[0x70 - 0x5c];
	BspLeaf*	m_Leafs;                                // 0x70
	uint32	m_nLeafs;                                   // 0x74
	uint8	m_pad_78[0x84 - 0x78];
	uint32	m_nLightAnims;                              // 0x84
	WorldPolyHeader*	m_Headers;                      // 0x88
	uint32	m_nHeaders;                                 // 0x8c
	uint8	m_pad_90[0x9c - 0x90];
	Node*	m_pRootNode;                                // 0x9c
	WorldPoly**	m_Polies;                               // 0xa0
	uint32	m_nPolies;                                  // 0xa4
};

// One of the world's models.
struct WorldModelData
{
	uint8	m_pad_00[0x04];
	WorldBsp*	m_pWorldBsp;                            // 0x04
};

#endif  // __PH_WORLDBSP_H__
