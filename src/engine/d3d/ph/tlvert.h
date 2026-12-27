// The model drawer's bank vertices, before their texture coordinates.

#ifndef __PH_TLVERT_H__
#define __PH_TLVERT_H__

// A bank vertex, pre-transformed (FVF 0x1c4 / 0x2c4): the first 0x18 bytes; the
// uv generator writes the rest.
struct TLVert
{
	LTVector	m_vPos;                                 // 0x00
	float	m_fRHW;                                     // 0x0c
	uint32	m_nDiffuse;                                 // 0x10
	uint32	m_nSpecular;                                // 0x14
};

#endif  // __PH_TLVERT_H__
