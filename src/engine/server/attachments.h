// Object attachments.

#ifndef __ATTACHMENTS_H__
#define __ATTACHMENTS_H__

// Both attachment walks use the server transform, object IDs, node and next pointer.
class Attachment
{
public:
	LTransform  m_Offset;                    // 0x00  position + rotation offset
	uint16      m_nParentID;                 // 0x1c
	uint16      m_nChildID;                  // 0x1e
	int         m_iNode;                     // 0x20  socket/node index; -1 = none
	Attachment* m_pNext;                     // 0x24
};

class CAttachMgrView
{
public:
	uint8 m_pad_00[0x64];
	class Attachment* m_pFreeList;           // +0x64
};

#endif  // __ATTACHMENTS_H__
