// The renderer's colours and colour tables (d3d_tables.cpp).

#ifndef __PH_COLORS_H__
#define __PH_COLORS_H__

struct FogColor
{
	union                                               // 0x00
	{
		struct { uint8 r, g, b; };
		uint8	m_Color[3];
	};
};

struct ColorBytes
{
	uint8		b, g, r, a;                             // 0x00
};

#endif  // __PH_COLORS_H__
