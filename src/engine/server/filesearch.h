// The file search of the resource trees.

#ifndef __FILESEARCH_H__
#define __FILESEARCH_H__

// stdlith's LTLink, as src/engine uses it.
class LTLinkQ468
{
public:
	LTLinkQ468* m_pPrev;                     // 0x00
	LTLinkQ468* m_pNext;                     // 0x04
	void*       m_pData;                     // 0x08
};

// src/engine/server/filemgr.cpp:66.
class CFileFindStateQ468
{
public:
	int    m_Type;                           // 0x000
	char   m_Name[0x100];                    // 0x004
	uint32 m_Time;                           // 0x104
	uint32 m_nSize;                          // 0x108
	void*  m_pCursor;                        // 0x10c
#ifdef PRIMAL_HUNT
	char   m_szRezPath[0x104];               // 0x110 (PH)
#endif
};                                           // 0x110, PH: 0x214

// src/engine/server/serverengine.h:70.
class CFileTreeRecQ468
{
public:
	uint8 m_pad_00[0x0c];
	void* m_pTree;                           // 0x0c
};

// src/engine/server/servermgr.h:1527, first field only.
class CFileMgrQ468
{
public:
	LTLinkQ468 m_Trees;                      // 0x00
};

// 0x00420d50 / server 0x10006fb4.
int ar_GetFileInfoQ468(void* pTree, char* pFilename, CFileFindStateQ468* pState);

int fs_FindFileInTreesQ468(CFileMgrQ468* pFileMgr, char* pFilename,
                           CFileTreeRecQ468** ppTreeRec, uint32* pUnknown);

#endif  // __FILESEARCH_H__
