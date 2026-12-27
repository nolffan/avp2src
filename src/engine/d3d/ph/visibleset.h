// What a frame draws: the lists of visible polygons and objects (tagnodes.cpp).

#ifndef __PH_VISIBLESET_H__
#define __PH_VISIBLESET_H__

#include "../../LT2/lithshared/stdlith/dynarray.h"
#include "objectset.h"

struct WorldPoly;

// A world-polygon queue: the array only grows, m_nUsed counts this frame's.
struct PolyQueue
{
	void		Add(WorldPoly *pPoly)
	{
		if(m_nUsed >= m_Polies.GetSize())
		{
			if(m_Polies.Insert2(m_Polies.GetSize(), pPoly, &g_DefAlloc))
				m_nUsed++;
		}
		else
		{
			m_Polies[m_nUsed] = pPoly;
			m_nUsed++;
		}
	}

	CMoArray<WorldPoly*>	m_Polies;                   // 0x00
	uint32	m_nUsed;                                    // 0x14
};

struct LMAnimEntry
{
	WorldPoly*	m_pPoly;                                // 0x00
	LTMatrix*	m_pTransform;                           // 0x04
};

#define MAX_LMANIM_POLIES	32

struct VisibleSet
{
				VisibleSet();

	LTBOOL		Init();                                 // 0x10039aa0
	void		Term();

	void		ClearSet();                             // 0x10039e80

	void		AddLMAnimPoly(WorldPoly *pPoly, LTMatrix *pTransform)
	{
		uint32 i;
		LMAnimEntry *pEntry;

		if(m_nLMAnimPolies >= MAX_LMANIM_POLIES)
			return;

		for(i=0; i < m_nLMAnimPolies; i++)
		{
			if(m_LMAnimPolies[i].m_pPoly == pPoly)
				return;
		}

		pEntry = &m_LMAnimPolies[m_nLMAnimPolies];
		pEntry->m_pPoly = pPoly;
		pEntry->m_pTransform = pTransform;
		m_nLMAnimPolies++;
	}

	LTLink	m_Sets;                                     // 0x000  the list of sets
	uint32	m_Flags;                                    // 0x00c

	PolyQueue	m_SolidPolies;                          // 0x010
	PolyQueue	m_SkyPortalPolies;                      // 0x028

	LMAnimEntry	m_LMAnimPolies[MAX_LMANIM_POLIES];      // 0x040
	uint32	m_nLMAnimPolies;                            // 0x140

	AllocSet	m_SolidModels;                          // 0x144
	AllocSet	m_TranslucentModels;                    // 0x164
	AllocSet	m_ChromakeyModels;                      // 0x184

	AllocSet	m_TranslucentSprites;                   // 0x1a4
	AllocSet	m_NoZSprites;                           // 0x1c4

	AllocSet	m_SolidWorldModels;                     // 0x1e4
	AllocSet	m_TranslucentWorldModels;               // 0x204
	AllocSet	m_ChromakeyWorldModels;                 // 0x224

	AllocSet	m_Lights;                               // 0x244

	AllocSet	m_SolidPolyGrids;                       // 0x264
	AllocSet	m_TranslucentPolyGrids;                 // 0x284

	AllocSet	m_LineSystems;                          // 0x2a4
	AllocSet	m_ParticleSystems;                      // 0x2c4

	AllocSet	m_SolidCanvases;                        // 0x2e4
	AllocSet	m_TranslucentCanvases;                  // 0x304
};

#endif  // __PH_VISIBLESET_H__
