// Console state and variables.

#ifndef __CONSOLETYPES_H__
#define __CONSOLETYPES_H__

class ConsoleStateView
{
public:
	uint8 m_pad_00[0x4c];
};

class LTCommandVarView
{
public:
	uint8  m_pad_00[0x14];
	char*  m_pStringVal;                     // 0x14
	float  m_FloatVal;                       // 0x18
};

// Console allocation and history traversal use the same circular line records.
class CcnTextLine
{
public:
	CcnTextLine* m_pPrev;                    // 0x000
	CcnTextLine* m_pNext;                    // 0x004
	uint8        m_Rest[0x10c - 0x008];      // 0x008  colour + 0x100 of text
};

#endif  // __CONSOLETYPES_H__
