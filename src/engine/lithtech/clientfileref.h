// One file, by name or by the server's number.

#ifndef __CLIENTFILEREF_H__
#define __CLIENTFILEREF_H__

// The constructor is why it is a class and not a plain struct: its users
// open with three stores of zero -- dword, dword, then a sixteen-bit store --
// in exactly this order and before anything else in the function.
class CClientFileRef
{
public:
	CClientFileRef()
	{
		m_nFileType = 0;
		m_pFilename = 0;
		m_nLocalID  = 0;
	}

	unsigned long  m_nFileType;                                  // 0x00
	char*          m_pFilename;                                  // 0x04
	unsigned short m_nLocalID;                                   // 0x08
};

#endif  // __CLIENTFILEREF_H__
