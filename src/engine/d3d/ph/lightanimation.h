// The world's lightmap animations and dynamic lightmaps.

#ifndef __PH_LIGHTANIMATION_H__
#define __PH_LIGHTANIMATION_H__

struct LightAnimFrame
{
	uint8*		m_pData;                                // 0x00  compressed
	uint16		m_DataLen;                              // 0x04
	uint8		m_pad_06[0x08 - 0x06];
	uint8*		m_R;                                    // 0x08  per vertex
	uint8*		m_G;                                    // 0x0c
	uint8*		m_B;                                    // 0x10
	uint8		m_nVerts;                               // 0x14
	uint8		m_pad_15[0x18 - 0x15];
};

struct LightAnim
{
	uint8		m_pad_00[0x20];
	LTBOOL		m_bDynamic;                             // 0x20  an intensity mask lit by a light
	LightAnimFrame**	m_Frames;                       // 0x24  per frame, one per polygon
	uint32		m_nFrames;                              // 0x28
	uint8		m_pad_2c[0x30 - 0x2c];
	uint16		m_nPolies;                              // 0x30
	uint8		m_pad_32[0x34 - 0x32];
	int32		m_iFrames[2];                           // 0x34  the two frames blended
	union                                               // 0x3c
	{
		uint8	m_Blend;                                //       0..255
		int32	m_nBlend;
	};
	float		m_fBrightness;                          // 0x40
	LTVector	m_vLightPos;                            // 0x44  dynamic: the light
	float		m_fLightR;                              // 0x50
	float		m_fLightG;                              // 0x54
	float		m_fLightB;                              // 0x58
	float		m_fLightRadius;                         // 0x5c
};

#endif  // __PH_LIGHTANIMATION_H__
