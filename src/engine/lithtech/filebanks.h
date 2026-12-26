// The client file manager's records.

#ifndef __FILEBANKS_H__
#define __FILEBANKS_H__

// 0x0042f740 / 0x0042f780 / 0x0042f7c0 / 0x0042f7d0 -- the message-record
// queue clientdsi.cpp's survey found at 0x0042f660..0x00430da7.  Create
// takes a 28-byte descriptor and copies it to the object's +0x08; the user
// pointer lives at +0x24 and 0x0042f7c0/0x0042f7d0 are its get/set.
struct CluQueueDesc
{
	int   (*m_pfnOnServerFile)(void* pQueue, char* pName, uint32 nUnused, uint32 nID);
	int   (*m_pfn04)();
	void  (*m_pfn08)();
	void  (*m_pfn0c)();
	void  (*m_pfn10)();
	void*  m_pNetMgr;
	int    m_nUnknown18;
};

void* clu_fq_Create(CluQueueDesc* pDesc);                   // 0x0042f740
void  clu_fq_Destroy(void* pQueue);                          // 0x0042f780
void* clu_fq_GetUserData(void* pQueue);                          // 0x0042f7c0
void  clu_fq_SetUserData(void* pQueue, void* pUser);             // 0x0042f7d0

// The archive/tree layer this run reaches.  0x00420b70 opens a tree by name
// and hands it back through its second argument (it clears *ppTree first);
// 0x00420cd0 closes one; 0x00420d30 answers the type word a tree opens with
// (1 for a plain directory) or 1 when there is no tree; 0x00420d50 fills a
// 0x110-byte find record for one name inside one tree.
struct CluFileInfo
{
	uint8 m_Data[0x110];
#ifdef PRIMAL_HUNT
	// PH: 0x104 more (MAX_PATH), as src/engine/server/filemgr.cpp's
	// CFileFindState: the frame below is 0x214 there (0x00404810).  AvP2
	// 1.0.9.6 keeps the 0x110 record (unguarded, its copy stops matching).
	uint8 m_DataPH[0x104];
#endif
};

int  clu_fs_OpenTree(char* pName, void** ppTree);            // 0x00420b70
void clu_fs_CloseTree(void* pTree);                          // 0x00420cd0
int  clu_fs_GetTreeType(void* pTree);                        // 0x00420d30
int  clu_fs_GetFileInfo(void* pTree, char* pName,
                        CluFileInfo* pInfo);                 // 0x00420d50

// 0x00436520 -- turn a set of open trees into the FileEntry chain
// ILTClient::GetFileList hands out (the client's own; the server's
// fs_BuildFileList is a different address entirely).
void* clu_fs_BuildFileList(void** pTrees, int nTrees, char* pDirName);

// stdlith's struct bank.  sb_Grow is the only piece of it that is a call
// here; sb_Allocate is inline in the header the client used, which is why
// the two record allocations below expand rather than call.
class CluStructBank
{
public:
	uint32 m_StructSize;                     // +0x00
	uint32 m_Unknown04;                      // +0x04
	uint32 m_GrowCount;                      // +0x08
	uint8  m_pad_0c[0x18 - 0x0c];
	void*  m_pFreeList;                      // +0x18
};

void clu_sb_Init(CluStructBank* pBank, uint32 nStructSize, uint32 nCache);
void clu_sb_Init2(CluStructBank* pBank, uint32 nStructSize, uint32 nCache,
                  uint32 nGrow);                             // 0x00490ba0
void clu_sb_FreeChunks(CluStructBank* pBank, int bAll);      // 0x00490bd0
void clu_sb_Grow(CluStructBank* pBank, uint32 nCount);       // 0x00490c20

inline void* clu_sb_Allocate(CluStructBank* pBank)
{
	void* pStruct = pBank->m_pFreeList;

	if (!pStruct)
	{
		clu_sb_Grow(pBank, pBank->m_GrowCount);

		pStruct = pBank->m_pFreeList;
		if (!pStruct)
			return LTNULL;
	}

	pBank->m_pFreeList = *(void**)pStruct;
	return pStruct;
}

// stdlith's sb_Free as servermgr.h expands it: AVP2: the record and then
// the bank are tested before the two stores.
inline void clu_sb_FreeQ501(CluStructBank* pBank, void* pStruct)
{
	if (pStruct && pBank)
	{
		*(void**)pStruct = pBank->m_pFreeList;
		pBank->m_pFreeList = pStruct;
	}
}

// The 0x18-byte string holder the file manager keeps at +0x0c: a vptr
// (0x004a3c24) over four dwords and a uint16 chunk size at +0x14.
// It is stdlith's CStringHolder (StdLith.lib), so this is that class under
// its own name, cut to the four methods used.
class CStringHolder
{
public:
	CStringHolder();                         // 0x00490f60
	~CStringHolder();                        // 0x00490fe0
	void  SetAllocSize(uint16 nSize);        // 0x00491060
	// stdlith's CStringHolder::AddString(const char*, LTBOOL) -- the
	// parameter is const there, so it is here.
	char* AddString(const char* pString, int bUnique);   // 0x00491070

	void*  m_pVTable;                        // 0x00
	void*  m_pUnknown04;                     // 0x04
	void*  m_pUnknown08;                     // 0x08
	void*  m_pUnknown0c;                     // 0x0c
	void*  m_pUnknown10;                     // 0x10
	uint16 m_nChunkSize;                     // 0x14
	uint16 m_nUnknown16;                     // 0x16
};

// The two record pools.  Over bankbase.h's CBankBase: base vtable
// 0x004a14c8 (slots 1..3 are _purecall), derived 0x004a14b8 and 0x004a14a8.
// ltnew2.cpp already reads the same three tables out of the image.
#include "bankbase.h"

class CluFileRecBank : public CBankBase                      // vtable 0x004a14b8
{
public:
	CluFileRecBank() { clu_sb_Init(&m_Bank, 0x20, 0x20); }
	virtual ~CluFileRecBank() { clu_sb_FreeChunks(&m_Bank, 1); }
	virtual void* AllocVoid();               // 0x004049d0
	virtual void  FreeVoid(void* pObj);      // 0x004049c0
	virtual void  Term();                    // 0x00444820 (ICF)

	CluStructBank m_Bank;                    // +0x04
	uint32        m_Unknown20;               // +0x20
};

class CluNetFileRecBank : public CBankBase                   // vtable 0x004a14a8
{
public:
	CluNetFileRecBank() { clu_sb_Init(&m_Bank, 0x28, 0x20); }
	virtual ~CluNetFileRecBank() { clu_sb_FreeChunks(&m_Bank, 1); }
	virtual void* AllocVoid();               // 0x004049d0 (ICF)
	virtual void  FreeVoid(void* pObj);      // 0x004049c0 (ICF)
	virtual void  Term();                    // 0x00404a00

	CluStructBank m_Bank;                    // +0x04
	uint32        m_Unknown20;               // +0x20
};

// The game DLL's interface, reached ONLY through its vtable and only from
// two slots.  Both call sites are `mov <shell>,%ecx; mov (%ecx),%edx; push
// ...; call *0xNN(%edx)` with NO caller cleanup, so these are __thiscall
// virtuals and the arguments below are exactly what each site pushes.
// The slots in between are declared only to put those two at the right
// index; nothing here claims to know what they are.
//
// AVP2: both slots sit eight bytes later than NOLF's 0x4c / 0x60, and the
// second takes two arguments, not three -- OnEvent at 0x54 (0x00403924
// `push $0; push $7; call *0x54(%edx)`) and OnMessage at 0x68 (0x00404741
// `push %esi; push $1; call *0x68(%edx)`), the same in AvP2 1.0.9.6's image
// (0x004035b4, 0x00404235 file offsets).
class CluClientShell
{
public:
	virtual void Slot00() = 0;  virtual void Slot01() = 0;
	virtual void Slot02() = 0;  virtual void Slot03() = 0;
	virtual void Slot04() = 0;  virtual void Slot05() = 0;
	virtual void Slot06() = 0;  virtual void Slot07() = 0;
	virtual void Slot08() = 0;  virtual void Slot09() = 0;
	virtual void Slot10() = 0;  virtual void Slot11() = 0;
	virtual void Slot12() = 0;  virtual void Slot13() = 0;
	virtual void Slot14() = 0;  virtual void Slot15() = 0;
	virtual void Slot16() = 0;  virtual void Slot17() = 0;
	virtual void Slot18() = 0;  virtual void Slot19() = 0;
	virtual void Slot20() = 0;
	virtual void OnEvent(int nEventCode, int nParam) = 0;    // +0x54
	virtual void Slot22() = 0;  virtual void Slot23() = 0;
	virtual void Slot24() = 0;  virtual void Slot25() = 0;
	virtual void OnMessage(int nCode, char* pName) = 0;      // +0x68
};

// The object CClientMgr keeps at +0x1614: one virtual is reached, slot
// 0x1c (index 7), with no arguments.
class CluUnknown1614
{
public:
	virtual void Slot00() = 0;  virtual void Slot01() = 0;
	virtual void Slot02() = 0;  virtual void Slot03() = 0;
	virtual void Slot04() = 0;  virtual void Slot05() = 0;
	virtual void Slot06() = 0;
	virtual void OnFocusGained() = 0;                        // +0x1c
};

// The client sound manager, reached as a SUB-OBJECT at CClientMgr+0x774 and
// as the whole of ci_GetSoundMgr's answer.  All three entries are
// __thiscall with no arguments (`mov ...,%ecx; call`, nothing pushed), so
// they are methods and not the cdecl helpers a first reading suggests.
// They are clientsoundmgr.cpp's CSoundMgrView methods under that file's
// names (each returns an LTRESULT nobody here reads), so this is that class,
// cut to the three.
class CSoundMgrView
{
public:
	uint32 ReleaseDigitalHandle();                     // 0x00481e70  pause
	uint32 ReacquireDigitalHandle();                     // 0x00481ef0  resume
	uint32 StopAllSounds();                  // 0x00480ca0
};

// CClientMgr+0x11d0: `sprintf(buf, "%lu.%lu", this[1], this[0])` bounded by
// the caller's size.  __thiscall, two arguments.
class CluVersionView
{
public:
	void GetString(char* pBuf, int nSize);   // 0x0048a4b0
};

// The music manager ci_GetMusicMgr answers with.  +0x44 is called with ONE
// argument and cleaned by the caller (`push $0; call *0x44(%eax); add
// $0x4,%esp`) -- a cdecl function POINTER field, not a virtual: a virtual
// would have gone through `mov (%eax),%ecx` first.
struct CluMusicMgrView
{
	uint8 m_pad_00[0x44];
	void (*m_pfnUnknown44)(int);             // 0x44
	uint8 m_pad_48[0x5c - 0x48];
	void* m_pUnknown5c;                      // 0x5c
};

// CClientMgr+0x1508's function table (clientmgr.h's CClientInput), cut to
// the one entry ClearInput calls: `call *0x1c(%eax)` with nothing pushed.
struct CluInputView
{
	uint8 m_pad_00[0x1c];
	void (*m_pfnClearInput)();               // 0x1c
};

#include "clientmgrlayout.h"

#endif  // __FILEBANKS_H__
