// The model drawer's work vertices, and the texture coordinates of its bank's.

#ifndef __PH_MODELVERT_H__
#define __PH_MODELVERT_H__

// A transformed and lit model vertex: the drawer's work array; the uv generator
// fills the rest.
struct ModelTLVert
{
	LTVector	m_vPos;                                 // 0x00
	float	m_fRHW;                                     // 0x0c
	union                                               // 0x10
	{
		uint32	m_nColor;
		struct
		{
			uint8	m_nB, m_nG, m_nR, m_nA;
		};
	};
	uint8	m_pad_14[0x20 - 0x14];
};

// A bank vertex's texture coordinates: one pair, or two.
struct UVVert
{
	void SetUV(float fU, float fV) { m_fU = fU; m_fV = fV; }

	uint8	m_pad_00[0x18];
	float	m_fU;                                       // 0x18
	float	m_fV;                                       // 0x1c
	float	m_fU2;                                      // 0x20
	float	m_fV2;                                      // 0x24
};

#endif  // __PH_MODELVERT_H__
