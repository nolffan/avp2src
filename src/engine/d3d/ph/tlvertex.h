// The transformed vertices the renderer hands to Direct3D.

#ifndef __PH_TLVERTEX_H__
#define __PH_TLVERTEX_H__

struct TLVertex
{
	void		SetTCoords(float u, float v)	{ tu = u; tv = v; }

	LTVector	m_Vec;                                  // 0x00
	float		rhw;                                    // 0x0c
	union                                               // 0x10
	{
		uint32	color;
		uint8	m_Color[4];                             //       b, g, r, a
		struct { uint8 b, g, r, a; } rgb;
	};
	uint32		specular;                               // 0x14
	float		tu;                                     // 0x18
	float		tv;                                     // 0x1c
};

#endif  // __PH_TLVERTEX_H__
