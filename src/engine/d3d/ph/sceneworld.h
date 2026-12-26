// The world the engine hands the renderer: its light animations, its object
// tree, the light grid and the world models.

#ifndef __PH_SCENEWORLD_H__
#define __PH_SCENEWORLD_H__

#include "worldbsp.h"

class LTObject;

typedef LTBOOL (*WorldTreeISFn)(LTObject *pObj, void *pUser);

struct WorldTreeNode
{
	uint8	m_pad_00[0x18];
	LTVector	m_BBoxMin;                              // 0x18
	LTVector	m_BBoxMax;                              // 0x24
	uint8	m_pad_30[0x40 - 0x30];
	float	m_fSize;                                    // 0x40
	uint8	m_pad_44[0x4c - 0x44];
	WorldTreeNode*	m_Children[4];                      // 0x4c
};

// The object tree.  The queries take the caller's own record of what to find.
class WorldTree
{
public:
	virtual void	Slot00();
	virtual void	Slot04();
	virtual void	FindObjectsInBox(void *pInfo);  // slot 0x08
	virtual void	FindObjectsInSphere(LTVector *pPos, void *pFn, void *pUser, uint32 flags);  // slot 0x0c
	virtual void	IntersectSegment(LTVector *pPoint1, LTVector *pPoint2,
					WorldTreeISFn fn, void *pUser, void *pUser2);  // slot 0x10
	virtual void	FindObjectsInFrustum(void *pInfo);  // slot 0x14

	uint8	m_pad_04[0x0c - 0x04];
	WorldTreeNode	m_RootNode;                         // 0x0c
	uint8	m_pad_68[0x8c - 0x68];
};

// The light grid: one b, g, r sample per cell.
struct LightSample
{
	uint8	m_b;
	uint8	m_g;
	uint8	m_r;
	uint8	m_a;
};

struct LightTable
{
	LightSample*	m_pData;                            // 0x00
	uint32	m_n04;                                      // 0x04
	int	m_nYStride;                                     // 0x08
	uint32	m_n0c;                                      // 0x0c
	uint32	m_n10;                                      // 0x10
	int	m_nMaxX;                                        // 0x14
	int	m_nMaxY;                                        // 0x18
	int	m_nMaxZ;                                        // 0x1c
	int	m_nZStride;                                     // 0x20
	LTVector	m_vCellSize;                            // 0x24
	LTVector	m_vScale;                               // 0x30
	LTVector	m_vBase;                                // 0x3c
};

struct SceneWorld
{
	virtual LightAnim*	FindLightAnim(const char *pName, uint32 flags);  // slot 0x00
	virtual WorldBsp*	GetVisBSP();                       // slot 0x04

	WorldPoly* GetPolyFromHPoly(HPOLY hPoly)                // 0x1000be09
	{
		uint32 iWorld;
		WorldModelData* pModel;

		iWorld = hPoly >> 16;
		if (iWorld >= m_nWorldModels)
			return LTNULL;

		pModel = m_WorldModels[iWorld];
		if (!pModel)
			return LTNULL;

		return pModel->m_pWorldBsp->GetPolyFromHPoly(hPoly);
	}

	uint8	m_pad_004[0x08 - 0x04];
	LightAnim*	m_Lights;                               // 0x008
	uint32	m_nLights;                                  // 0x00c
	uint8	m_pad_010[0x6c - 0x10];
	WorldTree	m_WorldTree;                            // 0x06c
	float	m_LMGridSize;                               // 0x0f8  world units per lightmap texel
	LightTable	m_LightTable;                           // 0x0fc
	LTVector	m_ExtentsMin;                           // 0x144
	LTVector	m_ExtentsMax;                           // 0x150
	uint8	m_pad_15c[0x180 - 0x15c];
	uint32	m_Flags;                                    // 0x180
	uint8	m_pad_184[0x18c - 0x184];
	WorldModelData**	m_WorldModels;                          // 0x18c
	uint32	m_nWorldModels;                             // 0x190
	uint8	m_pad_194[0x1a0 - 0x194];
	WorldPoly**	m_SkyPortals;                           // 0x1a0
	uint32	m_nSkyPortals;                              // 0x1a4
};

#endif  // __PH_SCENEWORLD_H__
