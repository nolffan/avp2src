// The pixel formats and the conversion between them (pixelformat.cpp).

#ifndef __PH_PIXELFORMAT_H__
#define __PH_PIXELFORMAT_H__

struct RPaletteColor;

enum BPPIdent
{
	BPP_8P=0,
	BPP_8,
	BPP_16,
	BPP_32,
	BPP_S3TC_DXT1,
	BPP_S3TC_DXT3,
	BPP_S3TC_DXT5
};

class PFormat
{
public:
	virtual void	Init(BPPIdent Type, uint32 aMask, uint32 rMask, uint32 gMask, uint32 bMask);

	void			InitPValueFormat();                 // 0x100374a6
	BPPIdent		GetType();                          // 0x100374cc
	uint32			GetBPPShift();                      // 0x100374c1
	uint32			GetBytesPerPixel();                 // 0x10037506
	LTBOOL			IsSameFormat(PFormat *pOther);

	BPPIdent		m_eType;                            // 0x04
	uint32			m_Masks[4];                         // 0x08
	uint32			m_nBits[4];                         // 0x18
	uint32			m_FirstBits[4];                     // 0x28
};

class FMConvertRequest
{
public:
					FMConvertRequest();                 // 0x10037511
	LTBOOL			IsValid();

	PFormat*		m_pSrcFormat;                       // 0x00
	uint8*			m_pSrc;                             // 0x04
	long			m_SrcPitch;                         // 0x08
	RPaletteColor*	m_pSrcPalette;                      // 0x0c
	PFormat*		m_pDestFormat;                      // 0x10
	uint8*			m_pDest;                            // 0x14
	long			m_DestPitch;                        // 0x18
	uint32			m_Width;                            // 0x1c
	uint32			m_Height;                           // 0x20
	uint32			m_Flags;                            // 0x24  FMCONVERT_ flags
	PFormat			m_DefaultSrcFormat;                 // 0x28
	PFormat			m_DefaultDestFormat;                // 0x60
};

union GenericColor
{
	uint32		dwVal;
	uint16		wVal;
	uint8		bVal;
};

// The converter, as its users see it: the two PFormats (0x70), the nine
// 256-byte scale-from-8 tables (to 0x970), the nine scale-to-8 pointers (to
// 0x994) and the 0..8-bit tables they point at, 1+2+...+256 bytes (to 0xb93).
// Its constructor fills all of it, so the object must have its whole size.
class FormatMgr
{
public:
					FormatMgr();                        // 0x10037600
	LTRESULT		ConvertPixels(FMConvertRequest *pRequest);  // 0x1003764c
	LTRESULT		PValueToFormatColor(PFormat *pFormat, uint32 in, GenericColor &out);  // 0x10037780

	uint8			m_Data[0xb94];
};

#endif  // __PH_PIXELFORMAT_H__
