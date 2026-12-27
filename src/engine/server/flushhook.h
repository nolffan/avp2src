// The hook list that the memory flush walks.

#ifndef __FLUSHHOOK_H__
#define __FLUSHHOOK_H__

class CFlushHook
{
public:
	void        (*m_pFn)(void* pUser);       // +0x00
	void*       m_pUser;                     // +0x04
	CFlushHook* m_pNext;                     // +0x08
};

#endif  // __FLUSHHOOK_H__
