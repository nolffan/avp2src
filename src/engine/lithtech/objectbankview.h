// The object bank, as client units see it.

#ifndef __OBJECTBANKVIEW_H__
#define __OBJECTBANKVIEW_H__

template<class T>
class CObjBankView : public CBankBase
{
public:
	virtual ~CObjBankView() { sb_FreeChunks(&m_Bank, 1); }
	virtual void* AllocVoid();
	virtual void  FreeVoid(void* pObj);
	virtual void  Term();

	StructBankView m_Bank;
	uint32         m_Unknown20;
};

#endif  // __OBJECTBANKVIEW_H__
