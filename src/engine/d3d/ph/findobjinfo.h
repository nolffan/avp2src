// What the world tree's walk calls back (tagnodes.cpp).

#ifndef __PH_FINDOBJINFO_H__
#define __PH_FINDOBJINFO_H__

struct WorldLeaf;
class LTObject;

typedef void (*VisFn)();

struct FindObjInfo
{
	FindObjInfo()
	{
		m_Pos.Init();
		m_MaxDist = 0.0f;
		m_ObjectCB = (VisFn)DefaultObjectCB;
		m_ObjListCB = LTNULL;
		m_pUser = LTNULL;
		m_LeafCB = (VisFn)DefaultLeafCB;
		m_Flags = 0;
		m_NodeFilterCB = (VisFn)ReturnTrue;
		m_PortalFilterCB = LTNULL;
	}

	// Two do-nothing defaults and a yes, which the link folds into
	// lmpaging.cpp's identical LMPager_End and LMPager_True (0x1003530c);
	// lmpaging.cpp defines them, /O1 as they are.
	static void	DefaultObjectCB(LTObject *pObject);
	static void	DefaultLeafCB(WorldLeaf *pLeaf);
	static int	ReturnTrue();                           // 0x1003530d

	uint32	m_Flags;                                    // 0x00
	LTVector	m_Pos;                                  // 0x04
	float	m_MaxDist;                                  // 0x10
	VisFn	m_ObjectCB;                                 // 0x14
	VisFn	m_ObjListCB;                                // 0x18
	void*	m_pUser;                                    // 0x1c
	VisFn	m_LeafCB;                                   // 0x20
	VisFn	m_NodeFilterCB;                             // 0x24
	VisFn	m_PortalFilterCB;                           // 0x28
	uint8	m_pad_2c[0x48 - 0x2c]; //       the walk's own state
};

#endif  // __PH_FINDOBJINFO_H__
