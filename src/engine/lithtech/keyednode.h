// The keyed list.

#ifndef __KEYEDNODE_H__
#define __KEYEDNODE_H__

// The node allocated by dl_MakeLink is traversed by FindByKey. Preserve the data pointer.
class CKeyedNodeView
{
public:
	void*           m_pKey;                                    // 0x00
	void*           m_pData;                                   // 0x04
	CKeyedNodeView* m_pNext;                                   // 0x08
};

class CKeyedListView
{
public:
	CKeyedNodeView* m_pHead;                 // 0x000

	CKeyedNodeView* FindByKey(void* pKey);                            // 0x0045a430
};

#endif  // __KEYEDNODE_H__
