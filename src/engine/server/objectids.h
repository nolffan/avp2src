// Free object numbers.

#ifndef __OBJECTIDS_H__
#define __OBJECTIDS_H__

// The object pool provides two links and a 32-bit index. Sound file IDs stay 16-bit.
class CObjIDRec
{
public:
	CObjIDRec* m_pPrev;                      // +0x00
	CObjIDRec* m_pNext;                      // +0x04
	uint32     m_nIndex;                     // +0x08
};

#endif  // __OBJECTIDS_H__
