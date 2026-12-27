// Sound data and instances.

#ifndef __SOUNDTYPES_H__
#define __SOUNDTYPES_H__

// ParseWaveFile produces the record read by the sound loader. Only the format is packed.
#pragma pack(push, 1)
struct WaveFormatEx
{
	uint16 wFormatTag;                       // 0x00
	uint16 nChannels;                        // 0x02
	uint32 nSamplesPerSec;                   // 0x04
	uint32 nAvgBytesPerSec;                  // 0x08
	uint16 nBlockAlign;                      // 0x0c
	uint16 wBitsPerSample;                   // 0x0e
	uint16 cbSize;                           // 0x10
};
#pragma pack(pop)

struct WaveInfo
{
	WaveFormatEx m_Format;                   // 0x00  eighteen bytes + two pad
	uint32       m_nDataOffset;              // 0x14
	uint32       m_nDataSize;                // 0x18
	uint32       m_nSampleCount;             // 0x1c
	uint32       m_nLithFlags;               // 0x20  the 'lith'/'info' pair,
	uint32       m_nLithUnknown24;           // 0x24  eight bytes read whole
	uint32       m_bHasLoop;                 // 0x28
	uint32       m_nLoopName;                // 0x2c  the cue point's dwName
	uint32       m_nLoopStart;              	// 0x30  in samples
	uint32       m_nLoopLength;              // 0x34  in samples, from 'ltxt'
};

struct WaveChunkData
{
	uint32 m_dwName;                         // 0x00
	uint32 m_dwPosition;                     // 0x04
	uint32 m_fccChunk;                       // 0x08
	uint32 m_dwChunkStart;                   // 0x0c
	uint32 m_dwBlockStart;                   // 0x10
	uint32 m_dwSampleOffset;                 // 0x14
};

struct WaveLabelText
{
	uint32 m_dwName;                         // 0x00
	uint32 m_dwSampleLength;                 // 0x04
	uint32 m_dwPurpose;                      // 0x08
	uint16 m_wCountry;                       // 0x0c
	uint16 m_wLanguage;                      // 0x0e
	uint16 m_wDialect;                       // 0x10
	uint16 m_wCodePage;                      // 0x12
};

// The voice table and recycling list use a sample followed by an embedded LTLink.
struct SoundVoice
{
	// Empty inline constructor: Alloc3DVoices/AllocSWVoices' `new SoundVoice[n]`
	// leaves the dead count-1 store of VC6's construction loop (0x00480698).
	SoundVoice() {}

	void*  m_hSample;   // 0x00
	LTLink m_Link;      // 0x04
};                      // 0x10

// Both sound pools grow through sb_AllocateNewStructPage with the same page layout.
struct StructBankQ47C
{
	uint32 m_StructSize;                     // +0x00
	uint32 m_AlignedStructSize;              // +0x04
	uint32 m_CacheSize;                      // +0x08
	uint32 m_nPages;                         // +0x0c
	uint32 m_nTotalObjects;                  // +0x10
	void*  m_pPageHead;                      // +0x14
	void*  m_FreeListHead;                   // +0x18
};                                           // 0x1c

#endif  // __SOUNDTYPES_H__
