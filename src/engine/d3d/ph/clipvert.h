// The bank vertices as the clippers see them.

#ifndef __PH_CLIPVERT_H__
#define __PH_CLIPVERT_H__

union VColor
{
	uint32      m_n;
	uint8       m_b[4];
};

// The 32-byte bank vertex (FVF 0x1c4) as the clippers see it.
struct ClipVert
{
	LTVector    m_vPos;                                     // +0x00
	float       m_fRHW;                                     // +0x0c
	VColor      m_Diffuse;                                  // +0x10
	VColor      m_Specular;                                 // +0x14
	float       m_fU;                                       // +0x18
	float       m_fV;                                       // +0x1c
};

// The 40-byte bank vertex (FVF 0x2c4): two texture coordinate pairs.
struct ClipVert2
{
	void        SetUV(float u, float v) { m_fU = u; m_fV = v; }

	LTVector    m_vPos;                                     // +0x00
	float       m_fRHW;                                     // +0x0c
	VColor      m_Diffuse;                                  // +0x10
	VColor      m_Specular;                                 // +0x14
	float       m_fU;                                       // +0x18
	float       m_fV;                                       // +0x1c
	float       m_fU2;                                      // +0x20
	float       m_fV2;                                      // +0x24
};

#endif  // __PH_CLIPVERT_H__
