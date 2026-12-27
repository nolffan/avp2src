// Counters.

#ifndef __COUNTERTYPES_H__
#define __COUNTERTYPES_H__

// Keep the constructor and the 17-entry counter table in the original order.
class CCounterEntryQ428
{
public:
	CCounterEntryQ428(uint32* pCounter, const char* pName)
	{
		m_pCounter = pCounter;
		m_pName    = pName;
		m_nMin     = (uint32)-1;
		m_nMax     = 0;
	}

	uint32*     m_pCounter;                  // +0x00
	const char* m_pName;                     // +0x04
	uint32      m_nMin;                      // +0x08
	uint32      m_nMax;                      // +0x0c
};

#endif  // __COUNTERTYPES_H__
