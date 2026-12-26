// Threads, their queues and the loader message.

#ifndef __THREADTYPES_H__
#define __THREADTYPES_H__

class LThreadMessage
{
public:
	LThreadMessage();                        // 0x100155ba — only the first
	                                         // two payload dwords are cleared

	// The list threads through the messages themselves; the payload follows.
	LThreadMessage* m_pNext;                 // +0x00
	LThreadMessage* m_pPrev;                 // +0x04
	uint32          m_Data[6];               // +0x08
};

class LThreadQueueQ414
{
public:
	LTRESULT GetMessage(LThreadMessage* pMsg, LTBOOL bWait);
	LTRESULT PostMessage(LThreadMessage* pMsg);            // 0x004442c0

	uint8 m_Opaque[0x28];
};

class CThreadMessageView
{
public:
	void*   m_pNext;                              // 0x00  (lthread.h)
	void*   m_pPrev;                              // 0x04  (lthread.h)
	uint32  m_nID;                                // 0x08  payload[0]
	uint32  m_Data0c;                             // 0x0c  payload[1]
	uint32  m_dResult;                            // 0x10  payload[2]
	void*   m_pFileRec;                           // 0x14  payload[3]
	void*   m_pModel;                             // 0x18  payload[4]
	uint32  m_Data1c;                             // 0x1c  payload[5]
};

#endif  // __THREADTYPES_H__
