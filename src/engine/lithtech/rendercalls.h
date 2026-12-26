// What the client asks of the renderer for a world.

#ifndef __RENDERCALLS_H__
#define __RENDERCALLS_H__

#include "renderstruct.h"

class CGLinkedListQ40C;
extern CGLinkedListQ40C g_SurfaceListQ40C;        // 0x004b1798  (cissurf.cpp)
struct CSurfaceListViewQ2C
{
	void*         m_pVtbl;                        // 0x004b1798
	uint32        m_nElements;                    // 0x004b179c
	CSurfaceView* m_pHead;                        // 0x004b17a0
};
#define g_pSurfaceList (((CSurfaceListViewQ2C*)&g_SurfaceListQ40C)->m_pHead)

#endif  // __RENDERCALLS_H__
