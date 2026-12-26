// Writing a string or a block to a message.

#ifndef __MSGWRITER_H__
#define __MSGWRITER_H__

class CMsgStringWriter
{
public:
	void WriteString(char* pStr);            // 0x10026137
	void WriteData(void* pData, uint32 nBytes);   // 0x1002616a
};

#endif  // __MSGWRITER_H__
