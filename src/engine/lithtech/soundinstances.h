// Sound instances of the client.

#ifndef __SOUNDINSTANCES_H__
#define __SOUNDINSTANCES_H__

// Use the implementation of the nonvirtual KillFade call. Preserve all virtual slots.
class CSoundInstanceView
{
public:
	// +0x00 is one shared scalar-deleting destructor, 0x004836d0, in ALL
	// FOUR vtables: the derived classes add no destructor of their own, so
	// their deleting thunks came out identical and the linker folded them.
	CSoundInstanceView();                                  // 0x0047d310
	virtual ~CSoundInstanceView();                         // +0x00 0x0047d3e0
	// +0x04 — the base body is 0x0047d3f0 (soundinst2.cpp's name, Init);
	// each derived class overrides it and calls it first.
	virtual LTRESULT Init(class CSoundDataView* pData, PlaySoundInfo* pInfo,
	                      uint32 nStartMS);                // +0x04 0x0047d3f0
	virtual void   Term();                                 // +0x08 0x0047d5c0
	virtual LTRESULT _v0c();                               // +0x0c 0x0047db20
	virtual void   _v10()=0;                               // +0x10 pure
	virtual void   _v14()=0;                               // +0x14 pure
	virtual LTRESULT Stop(int nUnknown);                   // +0x18 (name ours)
	virtual LTRESULT _v1c(int nUnknown);                   // +0x1c 0x0047d6e0
	virtual LTRESULT Hold();                               // +0x20 (name ours)
	virtual LTRESULT ReleaseHold();                        // +0x24 (name ours)
	virtual LTRESULT SetObstruction(LTFLOAT fLevel)=0;     // +0x28
	virtual LTRESULT GetObstruction(LTFLOAT* pLevel)=0;    // +0x2c
	virtual LTRESULT SetOcclusion(LTFLOAT fLevel)=0;       // +0x30
	virtual LTRESULT GetOcclusion(LTFLOAT* pLevel)=0;      // +0x34
	virtual LTRESULT SetPosition(LTVector* pPos, int nUnknown);     // +0x38
	virtual LTRESULT GetPosition(LTVector* pPos);          // +0x3c
	virtual LTRESULT GetListenerOffset(LTVector* pOffset)=0;  // +0x40 (soundinst2.cpp)
	// The three filter slots are the base's own: the same three bodies sit
	// at +0x44/+0x48/+0x4c of all four vtables. They answer LTRESULTs
	// (LT_INVALIDPARAMS, LT_NOTFOUND, LT_OK), not LTBOOLs.
	virtual LTRESULT SetFilter(const char* pFilter);       // +0x44 0x0047e3c0
	virtual LTRESULT SetFilterParam(const char* pParam,
	                                float fValue);         // +0x48 0x0047e480
	virtual LTRESULT GetFilterParam(const char* pParam,
	                                float* pValue);        // +0x4c 0x0047e540
	// +0x50 has one shared body in all four vtables and it is the whole of
	// what says +0x7c means anything: `return m_iFilter != -1`. What -1
	// stands for is NOT established, so the name is by address.
	virtual LTBOOL HasFilter();                           // +0x50 0x0047d3b0
	// +0x54 — one body in all four vtables: (re)start playback from the
	// current position (see its banner, before KillLoop).  (name ours)
	virtual LTRESULT Play();                               // +0x54 0x0047df30
	virtual void   _v58()=0;                               // +0x58 0x0047e610

	// Three more members, none of them virtual: 0x0047d690 is reached by a
	// direct call from Term (0x0047d5cf) and from the client's sweep at
	// 0x0047a1a3, and the other two by direct call only.
	LTRESULT ReleaseObjectID();                                 // 0x0047d690
	LTRESULT DetachData();                                 // 0x0047e360
	LTBOOL   ReattachData();                                 // 0x0047e390
	LTRESULT KillLoop();                                   // 0x0047e2c0 (cchandler.cpp's name)
	LTRESULT KillFade(float fFadeOutTime);                 // 0x0049a9d0 (name ours)
	// inline stand-in; see ReattachData
	inline LTBOOL AttachTo(class CSoundDataView* p);

public:
	// 0x04 — which class this is. The base constructor zeroes it and each
	// derived constructor overwrites it (1 and 2 below; the sound module's
	// own derived class is not read here).
	uint32   m_Type;                         // 0x04
	// 0x08 — the sample. Term() reaches its instance count at +0x88 and
	// unloads it through its vtable when the count falls to zero, which is
	// what identifies it as clientsound.h's CSoundData.
	class CSoundDataView* m_pData;           // 0x08
	void*    m_pFile;                        // 0x0c  see ReattachData
	// 0x10 — a flag word, read as a dword and tested at bit 9 (0x200) by
	// ReleaseTableSlot and at bit 12 (0x1000) by Term.
	uint32   m_dwFlags;                        // 0x10
	// 0x14 — an index into a table the client manager owns; 0xffff is
	// "none", which is what the constructor stores.
	uint32   m_nTableSlot;                   // 0x14
	uint8    m_nBasePriority;                // 0x18
	uint8    m_pad_19[0x1c - 0x19];
	uint32   m_fPriority;                    // 0x1c
	uint8    m_nVolume;                     // 0x20  constructed to 100
	uint8    m_pad_21[0x24 - 0x21];
	// 0x24 — stowed in m_nSavedTimeLeftMS across a hold and restored when the last
	// hold goes; CSoundData::GetLowestPriorityInstance picks the instance with the SMALLEST
	// value here, so it is what the sound system drops first (name ours).
	uint32   m_nTimeLeftMS;                  // 0x24
	uint32   m_nStartMS;                     // 0x28
	uint32   m_nDurationMS;                  // 0x2c  see Init
	uint32   m_nLastUpdateMS;                // 0x30
	float    m_fPitchShift;                  // 0x34  constructed to 1.0f
	// Two words NOLF does not have, which push everything from the hold
	// count on up by eight in AvP2 1.0.9.6 and Primal Hunt.  The
	// constructor (0x004998c0) zeroes the first and stores 1.0f into the
	// second beside m_fPitchShift; what they mean is not established (names ours).
	uint32   m_nFadeOutMS;                   // 0x38
	float    m_fFadeVolume;                  // 0x3c  constructed to 1.0f
	uint32   m_nHoldCount;                   // 0x40  (name ours)
	uint32   m_nSavedTimeLeftMS;             // 0x44  (name ours; NOLF's 0x3c)
	// From here on every offset is NOLF's plus eight; the names keep
	// NOLF's numbers.
	// 0x48 — the state flags this file works in: bit 2 (0x04) is set by
	// Stop, bit 1 (0x02) is tested by Hold, bit 5 (0x20) marks a live hold.
	uint32   m_StateFlags;                   // 0x48
	// 0x4c — the Miles HSAMPLE: the filter slots hand it to
	// AIL_set_sample_processor and friends when it is set.
	void*    m_hSample;                      // 0x4c
	// 0x50 — the Miles 3D sample handle on the m_Type == 2 class; zero on
	// the others. Term closes an AIL stream out of 0x54 and a Win32 handle
	// out of 0x58.
	void*    m_h3DSample;                    // 0x50
	void*    m_hStream4c;                    // 0x54
	void*    m_hFile50;                      // 0x58
	uint16   m_nSkipped;                     // 0x5c
	uint8    m_pad_56[0x58 - 0x56];
	uint32   m_nMgrIndex;                    // 0x60
	// 0x64 — this instance's place in its CSoundData's list.
	LTLink   m_DataLink;                     // 0x64
	// 0x70 — the sound's world position. Not initialised by the base
	// constructor; each derived constructor zeroes it.
	LTVector m_vPos;                         // 0x70
	uint32   m_fMinDistance;                 // 0x7c
	uint32   m_fMaxDistance;                 // 0x80
	// 0x84 — the index of the Miles filter set on this sound, -1 for none:
	// SetFilter (0x0047e3c0) stores the enumeration index it found here and
	// the two parameter slots hand it to the manager's GetFilterName.
	int      m_iFilter;                      // 0x84  constructed to -1
	// Two seven-element arrays, and the count is not inferred: the
	// constructor's tail loop runs seven times writing -1 at 0x88+4k and 0
	// at 0xa4+4k. Term repeats it exactly. They are the filter parameters
	// set on the sound, index and value (SetFilterParam, 0x0047e480, `fstps
	// 0x9c(%esi,%eax,4)`), -1 marking a free entry.
	int      m_FilterParams[7];              // 0x88
	float    m_FilterValues[7];              // 0xa4
	// A byte past the filter values, cleared by the constructor
	// (0x0049992a) and by Term, and copied from PlaySoundInfo's
	// m_nUserSoundType by Init (0x00499a0d); CSoundInstance2's own vectors
	// start at 0xc4.
	uint8    m_nUserSoundType;               // 0xc0
};

#endif  // __SOUNDINSTANCES_H__
