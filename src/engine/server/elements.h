// Elements of smgr.cpp's collections.

#ifndef __ELEMENTS_H__
#define __ELEMENTS_H__

// Use the actual 0x60 array element with its out-of-line constructor.
class CCollElem60
{
public:
	CCollElem60();

	uint8  m_flag;                 // +0x00
	uint8  m_pad0[0x1f];
	uint32 m_a;                    // +0x20
	uint32 m_b;                    // +0x24
	uint8  m_c;                    // +0x28
	uint8  m_pad1[3];
	uint32 m_d;                    // +0x2c
	uint16 m_e;                    // +0x30
	uint16 m_pad2;
	int32  m_f;                    // +0x34
	int32  m_g;                    // +0x38
	uint32 m_h;                    // +0x3c
	float  m_i;                    // +0x40
	LTVector m_v1;                 // +0x44
	LTVector m_v2;                 // +0x50
	float  m_k;                    // +0x5c
};

#endif  // __ELEMENTS_H__
