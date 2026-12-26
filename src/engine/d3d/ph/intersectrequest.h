// One segment's trip through a world model (intersect_line.cpp).

#ifndef __PH_INTERSECTREQUEST_H__
#define __PH_INTERSECTREQUEST_H__

struct IntersectQuery;
struct Node;
class WorldBsp;

struct IntersectRequest
{
	IntersectRequest()
	{
		m_pPoints[0] = LTNULL;
		m_pPoints[1] = LTNULL;
		m_pIPos = LTNULL;
		m_pNodeHit = LTNULL;
		m_pQuery = LTNULL;
		m_pWorldBsp = LTNULL;
	}

	LTVector*	m_pPoints[2];                           // 0x00
	LTVector*	m_pIPos;                                // 0x08
	IntersectQuery*	m_pQuery;                           // 0x0c
	WorldBsp*	m_pWorldBsp;                            // 0x10
	Node*	m_pNodeHit;                                 // 0x14
};

#endif  // __PH_INTERSECTREQUEST_H__
