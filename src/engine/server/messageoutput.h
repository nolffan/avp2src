// The outgoing message.

#ifndef __MESSAGEOUTPUT_H__
#define __MESSAGEOUTPUT_H__

class CMsgWriteView
{
public:
	void WriteDWord(uint32 nValue);          // 0x1000ecd6
	void WriteString(char* pStr);            // 0x10026137

	// 0x1000ebd0 — CPacket::ReadType<uint16>, the read side of the same
	// template family (netmgr.cpp's ServerMessageTypeView names all six).
	// The dummy pointer carries the template argument and every call site
	// pushes a literal zero for it.
	uint16 ReadWord(uint16* pDummy);         // 0x1000ebd0

	// 0x1000e845 — the payload bytes still free: the limit, less the write
	// cursor, less the seven-byte wire header, floored at zero. Eighteen
	// bytes, and `inline` because lithtech.exe has no out-of-line copy of it
	// inside xfer_SendPendingFiles: 0x0042fead/0x0042feb3 read m_Unknown38
	// and m_MaxDataLen straight off %esi and 0x0042febe/0x0042fec1/0x0042fec3
	// are the `sub $0x7 / jns / xor` floor, with the zero-extension of
	// m_MaxDataLen riding on the %eax the inline strlen had just cleared.
	//
	// /O1-safe by construction rather than by the size rule: the original
	// source must have had this body visible in this translation unit (only
	// an inline candidate can be expanded at /Ob1), and server.dll's build of
	// the SAME unit still CALLS 0x1000e845 from xfer_SendPendingFiles
	// (0x1000e7ce). So /Os declines it at this size and marking it here
	// cannot move the /O1 bytes. Nothing of ours defines the symbol today —
	// the view was declaration-only — so there is no standalone match to
	// lose either.
	int GetSpaceLeft()
	{
		int nLeft = (int)m_MaxDataLen - (int)m_Unknown38 - 7;

		// lithtech.exe: an if, not a ternary -- /O2 shows `sub $7; jns;
		// xor %eax,%eax` at 0x0042febe where the ternary gives the
		// branchless setl/dec/and. server.dll keeps the ternary: the if-form
		// is expanded at /O1 too (xfer_SendPendingFiles 218 -> 234 bytes,
		// server matched 110 -> 108), and shipped 0x1000e7ce still calls.
#ifndef LT_SERVER_BUILD
		if (nLeft < 0)
			nLeft = 0;

		return nLeft;
#else
		return nLeft < 0 ? 0 : nLeft;
#endif
	}

	uint8  m_pad_00[0x36];
	uint16 m_MaxDataLen;                     // 0x36  the payload limit
	uint16 m_Unknown38;                      // 0x38  the write cursor
};

// The server copies the five-word descriptor whose callbacks are bound in smgr.
class CPacketHolderDesc
{
public:
	void*  (*m_pfnGet74)(void* pHolder, void* pArg);          // +0x00
	uint32 (*m_pfnDispatch)(void* pUnused, void* pObj);       // +0x04
	int    (*m_pfnAccept)(void);                              // +0x08
	void*   m_pNetMgr;                                        // +0x0c
	void*   m_pConn;                                          // +0x10
};

#endif  // __MESSAGEOUTPUT_H__
