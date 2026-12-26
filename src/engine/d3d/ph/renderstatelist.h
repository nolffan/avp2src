// The render-state list a texture carries (d3d_statelist.cpp and
// d3d_savedstates.cpp have the whole class).

#ifndef __PH_RENDERSTATELIST_H__
#define __PH_RENDERSTATELIST_H__

class CRenderStateList
{
public:
	void		Restore();                              // 0x10022a86
	void		Apply(CRenderStateList* pList, uint32 iStage);  // 0x10022a97
};

#endif  // __PH_RENDERSTATELIST_H__
