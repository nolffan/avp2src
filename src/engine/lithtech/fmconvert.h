// The pixel format converters.

#ifndef __FMCONVERT_H__
#define __FMCONVERT_H__

class FMFormat
{
public:
	// 0x0045f1e0.  __thiscall, one argument, `ret $0x4`; compares +0x04 and
	// the four masks and returns 1/0.  Declared, not defined -- it lives with
	// PFormat::Init past the end of this cluster.  Declaring it as a member
	// is the only spelling that reproduces the `mov ...,%ecx; push arg; call`
	// the seven guarding blitters emit.
	int IsSame(FMFormat* pOther);            // 0x0045f1e0

	// 0x0045f1d0 (defined in section G below): log2 bytes/pixel.
	uint32 GetBPPShift();                    // 0x0045f1d0

public:
	uint32 m_pVTable;                        // 0x00  -> 0x004a1ab4
	uint32 m_nCode;                          // 0x04  1=8bit 2=565 3=32bit ...
	uint32 m_Masks[NUM_COLORPLANES];         // 0x08  A, R, G, B
	uint32 m_nBits[NUM_COLORPLANES];         // 0x18  bits per plane
	uint32 m_nShifts[NUM_COLORPLANES];       // 0x28  low bit index per plane

	// 0x0045f230: bytes per pixel for the format code (defined at the end).
	uint32 GetBytesPerPixel();               // 0x0045f230
};                                           // 0x38

class FMConvertMgr
{
public:
	FMFormat m_FormatPValue;                 // 0x000  32-bit A8R8G8B8
	FMFormat m_Format565;                    // 0x038  R5G6B5
	uint8    m_ToTables[9][256];             // 0x070
	uint8*   m_pFromTables[9];               // 0x970
	uint8    m_TableData[511];               // 0x994
};                                           // 0xb94

class FMConvertRequest
{
public:
	FMFormat* m_pSrcFormat;                  // 0x00
	uint8*    m_pSrcData;                    // 0x04
	int32     m_nSrcPitch;                   // 0x08
	uint8*    m_pSrcPalette;                 // 0x0c
	FMFormat* m_pDestFormat;                 // 0x10
	uint8*    m_pDestData;                   // 0x14
	int32     m_nDestPitch;                  // 0x18
	uint32    m_nWidth;                      // 0x1c
	uint32    m_nHeight;                     // 0x20
	uint32    m_Flags;                       // 0x24
};

class FMFormatConvert
{
public:
	void   Init(FMConvertMgr* pMgr, FMFormat* pFormat);     // 0x0045d530
	uint8  Convert8 (PValue* pValue);                       // 0x0045d580
	uint16 Convert16(PValue* pValue);                       // 0x0045d760
	PValue Convert32(PValue* pValue);                       // 0x0045d9c0

	// Expanded bodies of the four above; see "INLINE HERE, CALL THERE" in F.
	void   InitInline(FMConvertMgr* pMgr, FMFormat* pFormat);
	uint8  Convert8Inline (PValue* pValue);
	uint16 Convert16Inline(PValue* pValue);
	PValue Convert32Inline(PValue* pValue);
	// The same, reading the value where it lies (AvP2 1.0.9.6's out-of-line
	// converters and the pixel writers); the blits convert a value they hold.
	uint8  Convert8Direct (PValue* pValue);
	uint16 Convert16Direct(PValue* pValue);
	PValue Convert32Direct(PValue* pValue);

public:
	uint8*    m_pTables[NUM_COLORPLANES];    // 0x00
	FMFormat* m_pFormat;                     // 0x10
};

class FMFormatRead
{
public:
	void   Init(FMConvertMgr* pMgr, FMFormat* pFormat);     // 0x0045dbb0
	PValue Read8 (uint8*  pSrc);                            // 0x0045dc00
	PValue Read16(uint16* pSrc);                            // 0x0045e0d0
	PValue Read32(uint32* pSrc);                            // 0x0045e490

	// Expanded bodies of the four above; see "INLINE HERE, CALL THERE" in F.
	void   InitInline(FMConvertMgr* pMgr, FMFormat* pFormat);
	PValue Read8Inline (uint8*  pSrc);
	PValue Read16Inline(uint16* pSrc);
	PValue Read32Inline(uint32* pSrc);

public:
	FMFormat* m_pFormat;                     // 0x00
	uint8*    m_pTables[NUM_COLORPLANES];    // 0x04
};

struct FMPaletteEntry
{
	uint8 m_a;                               // 0
	uint8 m_r;                               // 1
	uint8 m_g;                               // 2
	uint8 m_b;                               // 3
};

class FMPaletteRead
{
public:
	PValue ReadRGB (uint8* pSrc);                           // 0x0045d990
	PValue ReadARGB(uint8* pSrc);                           // 0x0045eb60

	// Expanded bodies of the two above (see ReadRGB's note in section F).
	PValue ReadRGBInline (uint8* pSrc);
	PValue ReadARGBInline(uint8* pSrc);

public:
	FMPaletteEntry* m_pPalette;              // 0x00
};

inline void FMFormatConvert::InitInline(FMConvertMgr* pMgr, FMFormat* pFormat)
{
	m_pFormat = pFormat;

	m_pTables[CP_ALPHA] = pMgr->m_ToTables[pFormat->m_nBits[CP_ALPHA]];
	m_pTables[CP_RED]   = pMgr->m_ToTables[pFormat->m_nBits[CP_RED]];
	m_pTables[CP_GREEN] = pMgr->m_ToTables[pFormat->m_nBits[CP_GREEN]];
	m_pTables[CP_BLUE]  = pMgr->m_ToTables[pFormat->m_nBits[CP_BLUE]];
}

inline void FMFormatRead::InitInline(FMConvertMgr* pMgr, FMFormat* pFormat)
{
	m_pTables[CP_ALPHA] = pMgr->m_pFromTables[pFormat->m_nBits[CP_ALPHA]];
	m_pTables[CP_RED]   = pMgr->m_pFromTables[pFormat->m_nBits[CP_RED]];
	m_pTables[CP_GREEN] = pMgr->m_pFromTables[pFormat->m_nBits[CP_GREEN]];
	m_pTables[CP_BLUE]  = pMgr->m_pFromTables[pFormat->m_nBits[CP_BLUE]];

	m_pFormat = pFormat;
}

#endif  // __FMCONVERT_H__
