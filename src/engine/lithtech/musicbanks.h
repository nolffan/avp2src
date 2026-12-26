// The banks and the chunks of the DirectMusic loader.

#ifndef __MUSICBANKS_H__
#define __MUSICBANKS_H__

struct CDMBankNodeQ522;

class CDMChunkQ440
{
public:
	CDMChunkQ440* m_pNext;                   // 0x000
	CDMChunkQ440* m_pPrev;                   // 0x004
	void*         m_pRecords;                // 0x008
};

class CDMChunkListQ440
{
public:
	CDMChunkQ440* m_pHead;                   // 0x000
	CDMChunkQ440* m_pTail;                   // 0x004

	// 0x00442cc0 out of line, inline at 0x00442b9c.  Same shape either way.
	void AddHead(CDMChunkQ440* pChunk);
	// 0x00442c90, defined in dmgrow.cpp.  Term calls it at four of its five
	// bank blocks and the shipped image expands it at the fifth.
	void Remove(CDMChunkQ440* pChunk);

	// The same body, in class: Term's style-def block (0x0043fc1f..
	// 0x0043fc4a) is the one site the shipped image expands.  Stand-in
	// twin, name ours.
	void RemoveInlineQ440(CDMChunkQ440* pChunk)
	{
		if (pChunk->m_pPrev)
			pChunk->m_pPrev->m_pNext = pChunk->m_pNext;
		else
			m_pHead = pChunk->m_pNext;

		if (pChunk->m_pNext)
			pChunk->m_pNext->m_pPrev = pChunk->m_pPrev;
		else
			m_pTail = pChunk->m_pPrev;
	}
};

struct CDMBankListQ522
{
	CDMBankNodeQ522* m_pHead;                // 0x000
	CDMBankNodeQ522* m_pTail;                // 0x004

	~CDMBankListQ522() {}
};

template<class T>
class CDMRecordBankQ522
{
public:
	int              m_bInitialized;         // 0x000
	uint32           m_nGrowCount;           // 0x004
	CDMBankListQ522  m_Chunks;               // 0x008
	void*            m_pFree;                // 0x010

	CDMRecordBankQ522();
	~CDMRecordBankQ522();
};

// The DirectMusic setter takes four floats by value through the Q440 adapter.
struct DMUS_WAVES_REVERB_PARAMS
{
	float fInGain;                           // 0x000
	float fReverbMix;                        // 0x004
	float fReverbTime;                       // 0x008
	float fHighFreqRTRatio;                  // 0x00c
};

#endif  // __MUSICBANKS_H__
