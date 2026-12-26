// The renderer's pixel format, surfaces and blits.

#ifndef __PIXELFORMAT_H__
#define __PIXELFORMAT_H__

class PFormat
{
public:
	// NOT pure, and NO declared constructor: LockTexture builds one of these
	// by value and the shipped code's whole constructor is the inline
	// `movl $0x4a1ab4,...` an implicit one emits, so declaring either would
	// add a call that is not there. The cost is that the emitted vtable
	// references an Init this file does not define - a link-time alias to
	// 0x0045f0e0, the same treatment the sub_* entries below need.
	virtual void Init(uint32 nBitDepth, uint32 aMask, uint32 rMask,
	                  uint32 gMask, uint32 bMask);          // +0x00 0x0045f0e0

	void   InitPValue();                     // 0x0045f1b0 (name ours)
	LTBOOL IsSame(PFormat* pOther);          // 0x0045f1e0 (name ours)
	uint32 GetBytesPerPixel();               // 0x0045f230

	// 0x004476b0, `mov 0x4(%ecx),%eax; ret` -- a linker-folded one-line
	// getter shared with other classes' identical accessors. Convert
	// (0x0045f3f1 / 0x0045f3fa) calls it out of line for both formats.
	uint32 GetType();                        // 0x004476b0 (name ours)

public:
	uint32 m_nBitDepth;                      // 0x04
	uint32 m_Masks[4];                       // 0x08  A, R, G, B
	// Written by pf_InitPlane (0x0045f120): 0x0045f14b / 0x0045f14f.
	uint32 m_nBits[4];                       // 0x18  bits per plane
	uint32 m_nShifts[4];                     // 0x28  low bit index per plane
};

class PFormatQ40C
{
public:
	virtual void Init(uint32 nBitDepth, uint32 aMask, uint32 rMask,
	                  uint32 gMask, uint32 bMask);          // 0x0045f0e0

	uint32 m_nBitDepth;                      // 0x04
	uint32 m_Masks[4];                       // 0x08
	uint32 m_nBits[4];                       // 0x18
	uint32 m_nShifts[4];                     // 0x28
	uint32 GetBytesPerPixel();                                  // 0x0045f230
};

extern PFormatQ40C g_ScreenFormat;
extern PFormatQ40C g_SavedScreenFormatQ40C;

// The same screen global, render data, dimensions and pitch. Keep signed readers separate.
class CSurfaceQ40C
{
public:
	CSurfaceQ40C*  m_pPrev;                  // 0x000  0x0040c215; also the
	                                         //        bank's free link, 0x0040ee79
	CSurfaceQ40C*  m_pNext;                  // 0x004  0x0040ee57
	void*          m_pSysMem;                // 0x008  0x0040efc0 / 0x0040c5d5
	void*          m_pRenderData;            // 0x00c  0x0040c5a5
	uint32         m_nWidth;                 // 0x010  0x0040d8b2
	uint32         m_nHeight;                // 0x014  0x0040d8c1
	uint32         m_nPitch;                 // 0x018  0x0040c3c2
	uint32         m_nFlags;                 // 0x01c  0x0040c3db
	HLTCOLOR       m_hTransColor;            // 0x020  0x0040f031
	void*          m_pUserData;              // 0x024
	float          m_fAlpha;                 // 0x028
};

#endif  // __PIXELFORMAT_H__
