// World updates from the server.

#ifndef __WORLDUPDATES_H__
#define __WORLDUPDATES_H__

#include "clientcreate.h"

// The client's world, as far as this run reaches it.  Offsets read off
// 0x00414550 (+0x04 taken as an address, so an inline char run), 0x00414553
// (+0x48), 0x0041455f (+0x140) and 0x0041475e (+0xe8).  What fixes +0x13c /
// +0x140 as a run of 0xc0-byte vis-container records and not something else
// is the name PARSER at 0x00424f52, which splits a "#$#%d %s" name back
// apart, bounds the index it recovers against this same +0x140, and then
// indexes +0x13c by `(i + i*2) << 6` -- 192 bytes a record.  (names ours)
class CBlockerArrayQ414
{
public:
	uint32 GetSize() const { return m_nElements; }

	void*  m_pVTable;                                          // +0x00
	void*  m_pArray;                                           // +0x04 (0x13c)
	uint32 m_nElements;                                        // +0x08 (0x140)
};

class CClientWorldQ414
{
public:
	uint8    m_pad_00[0x04];
	char     m_Name[0x48 - 0x04];                              // 0x04
	// Bit 3 selects the per-blocker branch and bits 4-5 the whole-world
	// branch; the shipped test is on the low byte of a dword load
	// (0x00414556 / 0x00414685), so the field is at least a dword wide.
	uint32   m_Flags;                                          // 0x48
	uint8    m_pad_4c[0xe8 - 0x4c];
	LTVector m_vPos;                                           // 0xe8
	uint8    m_pad_f4[0x138 - 0xf4];
	CBlockerArrayQ414 m_Blockers;                              // 0x138
};

// One element of the run at CClientMgr+0x18c.  Only the two pointers this
// run follows are modelled.  +0x0c's own +0x04 is handed straight to
// strncpy as a `char*` source (0x00414741 computes the address rather than
// loading through it), so it is an inline name and not a pointer to one --
// the same shape CClientFileRef would have if its name were inline, and
// deliberately NOT called that here because nothing proves they are the same
// class.  (names ours)
class CClientWorldRecQ414
{
public:
	uint8              m_pad_00[0x04];
	CClientWorldQ414*  m_pWorld;                               // 0x04
	uint8              m_pad_08[0x0c - 0x08];
	class CWorldFileNameQ414* m_pFile;                         // 0x0c
};

class CWorldFileNameQ414
{
public:
	uint8 m_pad_00[0x04];
	char  m_Name[1];                                           // 0x04
};

// The CClientMgr, as far as this run reaches it.  The array pair at
// +0x18c/+0x190 is the one src/engine/lithtech/clientmgr2.cpp models as
// CArray18C; this file agrees with it offset for offset and only adds the
// element type.  (Worth recording against that file: its
// cs_ReleaseArrayItems takes the array as a SECOND argument typed
// CClientShell* / CArray18C*, and DoLoadWorld's call site at 0x004140fa
// pushes `0x78(%esi)` for BOTH -- two separate loads of the same
// CClientMgr*, so both parameters are CClientMgr*.)
class CWorldRecArrayQ414
{
public:
	CClientWorldRecQ414*& operator[](const uint32 index) const { return Get(index); }
	uint32 GetSize() const { return m_nElements; }
	CClientWorldRecQ414*& Get(uint32 index) const { return m_pArray[index]; }

	void*                 m_pVTable;                           // +0x00
	CClientWorldRecQ414** m_pArray;                            // +0x04
	uint32                m_nElements;                         // +0x08
};

#include "clientmgrlayout.h"

// clientmgr.h / clientmgr2.cpp's g_pClientMgr.  Read by both the inherit
// check (0x0041495c, 0x004149b6) and the model walk (0x00414a00).

// src/engine/lithtech/clientmgr2.cpp's CClientShell, cut down to the two
// things this file needs.  The manager at +0x78 is that file's
// m_pClientMgr, and GetClientMgr (0x00414b10) is its four-byte accessor.
class CClientShellQ414
{
public:
	uint8            m_pad_00[0x78];
	CClientMgr*  m_pClientMgr;                             // 0x078

	CClientMgr*  GetClientMgr();                           // 0x00414b10

	LTBOOL CreateVisContainerObjects();                        // 0x004144e0
};

#endif  // __WORLDUPDATES_H__
