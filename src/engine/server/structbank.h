// The struct bank and its inline allocate and free.

#ifndef __STRUCTBANK_H__
#define __STRUCTBANK_H__

struct StructBank;
void sb_Grow(StructBank* pBank, uint32 nCount);

class StructBank
{
public:
	// +0x00 — the record size the CLEARED allocate memsets, which is not the
	// stride sb_Grow multiplies by (that is 0x04). Named from
	// sb_AllocateCleared, the only thing that reads it.
	uint32 m_StructSize;                     // +0x00
	uint32 m_Unknown04;                      // +0x04  sb_Grow's stride
	uint32 m_nCacheSize;                     // Init pokes the message bank's to 0x40
	uint8  m_pad_0c[0x18 - 0x0c];
	void*  m_pFreeList;                      // +0x18  intrusive free list
};

inline void* sb_Allocate(StructBank* pBank)
{
	void* pStruct = pBank->m_pFreeList;

	if (!pStruct)
	{
		sb_Grow(pBank, pBank->m_nCacheSize);

		pStruct = pBank->m_pFreeList;
		if (!pStruct)
			return LTNULL;
	}

	pBank->m_pFreeList = *(void**)pStruct;
	return pStruct;
}

inline void sb_Free(StructBank* pBank, void* pStruct)
{
	if (pStruct && pBank)
	{
		*(void**)pStruct = pBank->m_pFreeList;
		pBank->m_pFreeList = pStruct;
	}
}

#endif  // __STRUCTBANK_H__
