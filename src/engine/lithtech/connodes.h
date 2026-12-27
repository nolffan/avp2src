// Nodes of the TCP query list.

#ifndef __CONNODES_H__
#define __CONNODES_H__

// The client splice and the server table use next, previous, then payload.
class TCPConnNode
{
public:
	TCPConnNode* m_pNext;                    // 0x00
	TCPConnNode* m_pPrev;                    // 0x04
	void*        m_pData;                    // 0x08
};

#endif  // __CONNODES_H__
