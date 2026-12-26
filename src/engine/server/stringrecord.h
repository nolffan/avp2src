// A record of the string bank.

#ifndef __STRINGRECORD_H__
#define __STRINGRECORD_H__

class CStringRec
{
public:
	// The links run next-then-prev, which is the opposite order to the SDK's
	// LTLink; the third field points back at the record the way an LTLink's
	// data field does.
	CStringRec* m_pNext;                     // 0x00
	CStringRec* m_pPrev;                     // 0x04
	CStringRec* m_pSelf;                     // 0x08
	uint32      m_RefCount;                  // 0x0c
	uint16      m_nChars;                    // 0x10  characters, which is not the
	uint16      m_Len;                       // 0x12  byte count on a lead-byte set
	char        m_Data[1];                   // 0x14
};

#endif  // __STRINGRECORD_H__
