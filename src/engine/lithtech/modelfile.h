// A model file on the client.

#ifndef __MODELFILE_H__
#define __MODELFILE_H__

class CFileRecQ414
{
public:
	void* m_pData;                                             // 0x00
	// cmodelload.cpp's CFileRecQ474::m_pName, the interned path the loader
	// thread prints and loads by (0x004156f4, 0x00415705).
	uint8 m_pad_04[0x1c - 0x04];
	char* m_pName;                                             // 0x1c
};

#endif  // __MODELFILE_H__
