// The message as the client interface sees it.

#ifndef __MESSAGEVIEW_H__
#define __MESSAGEVIEW_H__

// StartMessage writes the same id read by EndMessage2. Keep the 0x2c member.
class CLTMessageView
{
public:
	uint8  m_pad_00[0x08];
	class CLTMessageEntryView* m_pOwner;     // 0x08
	uint8  m_pad_0c[0x1c - 0x0c];
	uint32 m_MessageID;                      // 0x1c
	// StartHMessageWrite (0x00407630) reads m_DataLen at the entry's +0x34
	// with m_Write at +0x08, so the write interface is 0x2c bytes, not 0x20.
	// Without this every field of the entry from m_DataLen down came out
	// TWELVE bytes low -- seven differing instructions, all one shift.
	uint8  m_pad_20[0x2c - 0x20];
};

#endif  // __MESSAGEVIEW_H__
