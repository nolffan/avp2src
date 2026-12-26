// A pair of texture coordinates, or the size of a texel.

#ifndef __PH_TEXPAIR_H__
#define __PH_TEXPAIR_H__

struct TexPair
{
	void		Init(float fU, float fV)	{ u = fU; v = fV; }

	float		u;                                      // 0x00
	float		v;                                      // 0x04
};

#endif  // __PH_TEXPAIR_H__
