// The video manager and its instances.

#ifndef __VIDEOTYPES_H__
#define __VIDEOTYPES_H__

class LTLinkQ46C
{
public:
	LTLinkQ46C* m_pPrev;                     // 0x00
	LTLinkQ46C* m_pNext;                     // 0x04
	void*       m_pData;                     // 0x08
};

struct LTListK
{
	void Init() { m_pHead = LTNULL; m_nElements = 0; }

	uint32   m_nElements;                    // 0x00
	LTLinkQ46C* m_pHead;                        // 0x04
};

struct LTListInitK : public LTListK
{
	LTListInitK() { m_nElements = 0; m_pHead = LTNULL; }
};

inline void k_AddToList(LTListK* pList, LTLinkQ46C* pLink, void* pObj)
{
	if (pList->m_pHead)
	{
		LTLinkQ46C* pAfter = pList->m_pHead->m_pPrev;

		pAfter->m_pNext->m_pPrev = pLink;
		pLink->m_pNext = pAfter->m_pNext;
		pLink->m_pPrev = pAfter;
		pAfter->m_pNext = pLink;
		pLink->m_pData = pObj;
	}
	else
	{
		// TieOff: `m_pPrev = m_pNext = this`, which is why the +0x04 store
		// comes out before the +0x00 one at 0x00401b2f.
		pLink->m_pPrev = pLink->m_pNext = pLink;
		pLink->m_pData = pObj;
		pList->m_pHead = pLink;
	}

	++pList->m_nElements;
}

class ILTClientSoundMgrK
{
public:
	uint8 m_pad_00[0x124];
	void* m_pSoundSys;                       // 0x124
	uint8 m_pad_128[0x130 - 0x128];
	void* m_hDigDriver;                      // 0x130  (name ours)
};

ILTClientSoundMgrK* ci_GetSoundMgrK();           // 0x0040f7f0

struct LTListBindingsK : public LTListK
{
	LTListBindingsK() { m_nElements = 0; m_pHead = LTNULL; }
	~LTListBindingsK() { m_pHead = LTNULL; m_nElements = 0; }
};

class CBankLinkQ46C
{
public:
	CBankLinkQ46C();                         // 0x0045a350
	unsigned int Init(void* pOwner);               // 0x0045a370
	void   Release();                        // 0x0045a360

public:
	void* m_pNextFree;                       // 0x00
	void* m_pOwner;                          // 0x04
};

#endif  // __VIDEOTYPES_H__
