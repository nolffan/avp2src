// The struct bank, as client units see it.

#ifndef __STRUCTBANKVIEW_H__
#define __STRUCTBANKVIEW_H__

class StructBankView
{
public:
	uint32 m_StructSize;                           // +0x00
	uint32 m_Unknown04;                            // +0x04
	uint32 m_Unknown08;                            // +0x08
	uint8  m_pad_0c[0x18 - 0x0c];
	void*  m_pFreeList;                            // +0x18  intrusive list
};

#endif  // __STRUCTBANKVIEW_H__
