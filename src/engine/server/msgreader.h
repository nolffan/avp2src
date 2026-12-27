// Strings read in place from a message.

#ifndef __MSGREADER_H__
#define __MSGREADER_H__

class CMsgStringReader : public CPacket
{
public:
	char* ReadStringInPlace();               // 0x1002609f
};

#endif  // __MSGREADER_H__
