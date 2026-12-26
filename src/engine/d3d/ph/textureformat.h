// A texture format of the device.  Include it after <ddraw.h>.

#ifndef __PH_TEXTUREFORMAT_H__
#define __PH_TEXTUREFORMAT_H__

struct D3DTextureFormat
{
	LTLink			m_Link;                             // 0x00
	DDPIXELFORMAT	m_PF;                               // 0x0c
	uint32			m_PixelShift;                       // 0x2c
	uint32			m_PixelSize;                        // 0x30
	uint32			m_nRBits;                           // 0x34
	uint32			m_nGBits;                           // 0x38
	uint32			m_nBBits;                           // 0x3c
	uint32			m_nABits;                           // 0x40
	uint32			m_8888Shifts[4][2];                 // 0x44  (right, left): r, g, b, a
	uint32			m_565Shifts[3][2];                  // 0x64
	uint32			m_555Shifts[3][2];                  // 0x7c
	uint16			m_Masks[4];                         // 0x94
	uint32			m_b1555;                            // 0x9c
	uint32			m_b565;                             // 0xa0
};

#endif  // __PH_TEXTUREFORMAT_H__
