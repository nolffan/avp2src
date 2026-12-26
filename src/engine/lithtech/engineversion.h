// The engine version.

#ifndef __ENGINEVERSION_H__
#define __ENGINEVERSION_H__

struct CEngineVersionQ42E
{
	void GetString(char* pStr, uint32 nStrLen);   // 0x0048a4b0

	uint32 m_nMajor;                         // 0x00
	uint32 m_nMinor;                         // 0x04
};

#endif  // __ENGINEVERSION_H__
