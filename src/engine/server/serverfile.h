// The server's file records.

#ifndef __SERVERFILE_H__
#define __SERVERFILE_H__

class CFileTreeRec;
class CFileRef
{
public:
	// The record's own hash element. CServerMgr::OnModelLoaded gets the
	// file's name back out of it with dhash_GetKey, which is what says the
	// first word is an element handle and that the key it was filed under is
	// the filename.
	void*  m_hElement;                       // 0x00
	// The one dword the tree lookup hands back about the file, out of the
	// 0x110-byte record 0x10006fb4 filled (at its +0x108). What it means is
	// not visible from anything reconstructed so far.
	uint32 m_nFileSize;                       // 0x04
	// The manager's running file count at the moment this record was made,
	// so: a per-file serial number, not a flags word. se_LoadModelData
	// copies it into the model, where commonmodel.h calls the destination
	// m_FileFlags — that name was read off the model side before this
	// evidence existed, and commonmodel.h is not a file this reconstruction
	// owns.
	uint32 m_nFileID;                        // 0x08
	// se_LoadFile stores its nFlags argument here as a *word*, so the field
	// is at least sixteen bits wide; se_InitModel and se_RegisterModel then
	// set and clear bit 0 through it with byte-wide instructions, which is
	// only VC6 narrowing the operation to the immediate.
	uint16 m_Flags;                          // 0x0c  bit 0 = still loading
	uint8  m_pad_0e[0x10 - 0x0e];
	CFileTreeRec* m_pTreeRec;                // 0x10
};

class CDepRecord
{
public:
	LTRESULT (*m_pfnRun)(void* pArg1, class CDepLink* pLink, int nArg3);  // 0x00
	void*  m_pUnknown04;                     // 0x04
	uint32 m_Unknown08;                      // 0x08
	uint32 m_Unknown0c;                      // 0x0c
};

#endif  // __SERVERFILE_H__
