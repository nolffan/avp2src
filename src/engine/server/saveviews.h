// What saveio.cpp and savobj.cpp see of the save data.

#ifndef __SAVEVIEWS_H__
#define __SAVEVIEWS_H__

struct SavClassDef
{
	char*        m_ClassName;                // 0x00
	SavClassDef* m_ParentClass;              // 0x04
	uint32       m_ClassFlags;               // 0x08
};

struct SavLink
{
	SavLink* m_pPrev;                        // 0x00
	SavLink* m_pNext;                        // 0x04
	void*    m_pData;                        // 0x08
};

class SavBaseClass
{
public:
	virtual ~SavBaseClass();
	virtual uint32 EngineMessageFn(uint32 messageID, void* pData, float fData);
};

class SavClient
{
public:
	uint8  m_pad_000[0x3c0];
	uint32 m_ClientFlags;                    // 0x3c0  servermgr.h's name
	char*  m_pName;                          // 0x3c4  servermgr.h's name
};

class SavConsoleState
{
public:
	uint8 m_pad_00[0x3c];
	void* m_hVarHash;                        // 0x3c  (manager +0xab0)
	uint8 m_pad_40[0x4c - 0x40];
};

class SavFileMgr
{
public:
	uint8 m_pad_00[0x48];
};

class CSaveLoadMessage
{
public:
	// The stream is stored before the class manager: the order decides
	// which dead parameter slot sm_RestoreNextObject (0x10010e13) homes each
	// offset in, and this is the order the server build has.
	CSaveLoadMessage(void* pClassMgr, ILTStream* pStream)
	{
		m_pStream = pStream;
		m_pClassMgr = pClassMgr;
	}

	virtual LTRESULT _v00();

	void*      m_pClassMgr;                  // 0x04
	ILTStream* m_pStream;                     // 0x08
};

// Both restore paths allocate the same inline client name after a 0x12-byte prefix.
class SavClientRecQ4S
{
public:
	LTLink m_Link;                           // 0x00
	uint32 m_nClientFlags;                   // 0x0c
	uint16 m_nObjectID;                      // 0x10
	char   m_szName[2];                      // 0x12
};

#endif  // __SAVEVIEWS_H__
