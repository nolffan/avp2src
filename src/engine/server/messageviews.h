// The message reader and writer, by the methods the units call.

#ifndef __MESSAGEVIEWS_H__
#define __MESSAGEVIEWS_H__

class ServerMessageTypeView
{
public:
	uint16 ReadWord(uint16* pDummy);         // 0x1000ebd0
	uint32 ReadDWord(uint32* pDummy);        // 0x100240f8
	// 0x100260d9 again, with a *uint16* length. servermsg.h types it uint32
	// because that is what LMessageImpl::ReadRawFL hands it, and a uint32
	// variable pushes the same dword either way; the sub-type-3 call site
	// here is the one that separates them — it pushes the raw dword its
	// uint16 local sits in without zero-extending, which a uint32
	// parameter would have forced.
	void   ReadData(void* pData, uint16 nBytes);
	// 0x1002616a with the same narrowing, and the same evidence: the
	// fragment replay computes its length with a 16-bit `dec %cx` and
	// pushes the dword it sits in.
	void   WriteData(void* pData, uint16 nBytes);
	// STAND-IN (name ours): WriteData through one inline level. See
	// WriteSubPacket for why the level is measured.
	void   WriteDataInline(void* pData, uint16 nBytes) { WriteData(pData, nBytes); }
	// STAND-IN (name ours): ReadData through the same one inline level, for
	// net_LogPacket's sub-packet copies, whose destination is loaded into a
	// register and pushed (server.dll 0x1002b773 `mov 0x54(%eax),%eax ; push
	// %eax`) where a direct call pushes the field.
	void   ReadDataInline(void* pData, uint16 nBytes) { ReadData(pData, nBytes); }
	void   WriteByte(uint8 nValue);          // 0x1001393e
	void   WriteWord(uint16 nValue);         // 0x1000ec3d
	void   WriteDWord(uint32 nValue);        // 0x1000ecd6
};

class CServerMessageStrQ528
{
public:
	const char* ReadString();                // 0x10031041 / 0x0046f380
};

#endif  // __MESSAGEVIEWS_H__
