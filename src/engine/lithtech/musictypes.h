// The records of the DirectMusic code.

#ifndef __MUSICTYPES_H__
#define __MUSICTYPES_H__

struct IDirectMusicBand;
struct IDirectMusicSegmentState;
class CDMSegment;

struct DMGUID { uint32 m_Data[4]; };

// 24 bytes, and only ever passed to the two calls below.
struct DMCRITICAL_SECTION { uint8 m_Data[24]; };

class CDMDLSBankNode
{
public:
	CDMDLSBankNode* m_pNext;                 // 0x000
	CDMDLSBankNode* m_pPrev;                 // 0x004
	IDirectMusicSegmentState* m_pDMObject;   // 0x008  only slot 0x08 is used
};

class CDMPlayingNode
{
public:
	CDMPlayingNode* m_pNext;                 // 0x000
	uint8  m_pad_04[0x08 - 0x04];
	IDirectMusicSegmentState* m_pSegState;   // 0x008
	CDMSegment* m_pSegment;                  // 0x00c
};

struct DMUS_PORTPARAMS8
{
	uint32 dwSize;                           // 0x000  0x24
	uint32 dwValidParams;                    // 0x004  0xf
	uint32 dwVoices;                         // 0x008  VOICES
	uint32 dwChannelGroups;                  // 0x00c  (PCHANNELS - 1) / 16 + 1
	uint32 dwAudioChannels;                  // 0x010  PCHANNELS
	uint32 dwSampleRate;                     // 0x014  SYNTHSAMPLERATE
	uint32 dwEffectFlags;                    // 0x018
	int    fShare;                           // 0x01c
	uint32 dwFeatures;                       // 0x020
};

class CDMBand
{
public:
	CDMBand* m_pNext;                        // 0x000
	CDMBand* m_pPrev;                        // 0x004
	IDirectMusicBand* m_pDMBand;             // 0x008
	IDirectMusicSegmentState* m_pDMBandSegment; // 0x00c  released; only slot 0x08 is used
};

class CDMSearchDir
{
public:
	CDMSearchDir* m_pNext;                   // 0x000
	CDMSearchDir* m_pPrev;                   // 0x004
	DMGUID        m_guidClass;               // 0x008
	uint16        m_wzPath[0x104];           // 0x018
};

struct IDirectMusicSegmentState
{
	virtual long __stdcall QueryInterface(const DMGUID& riid, void** ppv)=0;
	virtual uint32 __stdcall AddRef()=0;
	virtual uint32 __stdcall Release()=0;                           // 0x08
	virtual long __stdcall GetRepeats(uint32* pdwRepeats)=0;       // 0x0c
	// 0x10: the notification thread (0x0043f5e2) asks a finished state for
	// its segment.
	virtual long __stdcall GetSegment(void** ppSegment)=0;          // 0x10
};

#endif  // __MUSICTYPES_H__
