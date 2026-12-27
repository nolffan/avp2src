// The client shell and what hangs on it, as the units around it see them.

#ifndef __CLIENTSHELLVIEWS_H__
#define __CLIENTSHELLVIEWS_H__
// ----------------------------------------------------------------------- //
//  Views
// ----------------------------------------------------------------------- //

// The world tree at CClientMgr+0x6c.  0x0048cde0 is __thiscall with two
// arguments (the site loads %ecx and does no cleanup): worldtree2.cpp's
// AddObject, as cchandler.cpp's CWorldTreeQ478 already declares it.
class CWorldTreeQ2C
{
public:
	void AddObject(void* pObj, uint32 nListIndex);                   // 0x0048cde0
};

// The client's CNetMgr sub-object at CClientMgr+0x50c.  0x00456360 is its
// send entry: __thiscall, three dword arguments (cchandler.cpp's
// CNetMgrQ478::SendTo), and SendToServer tail-returns its eax, so it answers
// an LTRESULT.  +0xb4 is the back pointer CClientShell::Init sets.
class CNetMgrQ2C
{
public:
	LTRESULT SendTo(void* pMsg, uint32 nConnID, uint32 nFlags);     // 0x00456360

	uint8            m_pad_00[0xb4];
	class CClientShell* m_pClientShell;           // 0x0b4
	uint8            m_pad_b8[0x104 - 0xb8];
};

#include "clientmgrlayout.h"

// The demo manager at CClientMgr+0x158c -- demodtx.cpp's CDemoMgrQ42C /
// startload.cpp's CDemoMgrQ2B, with only the entry this file reaches.  Stop()
// is a thiscall: the shipped call site at 0x00410353 loads `this + 0x158c`
// into %ecx and pushes nothing.
class CDemoMgrQ2C
{
public:
	void     Stop();                                                     // 0x0042c2a0

	uint8 m_pad_00[0x1720 - 0x169c];
};



// The object at CClientMgr+0x150c.  Two vptrs, at +0x00 (0x004a1d18, five
// slots) and +0x04 (0x004a1d40, forty-eight) — multiple inheritance, so the
// vptrs are spelled out as fields rather than modelled with `virtual`, the
// way clientmgr.h spells out CClientInput's table.  Nothing here calls one
// of its own virtuals, so nothing needs the C++ dispatch.
class CClientShell
{
public:
	void**           m_pVtable00;                 // 0x000  &0x004a1d18
	void**           m_pVtable04;                 // 0x004  &0x004a1d40
	uint8            m_pad_08[0x30 - 0x08];
	uint32           m_Unknown30;                 // 0x030  set, never read here
	// The third argument of every send through the manager's CNetMgr, and
	// the only thing 0x00413cd0 varies.
	uint32           m_nConnID;                   // 0x034
	uint8            m_pad_38[0x6c - 0x38];
	// Forced to 0xffff immediately before the teardown at 0x00414900.
	uint16           m_ClientObjectID;            // 0x06c
	uint8            m_pad_6e[0x78 - 0x6e];
	CClientMgr*  m_pClientMgr;                // 0x078
	// DoLoadWorld's last act is to set this to 1, and UnloadWorld's first
	// is to test it and clear it, so it is the "a world is up" flag.
	LTBOOL           m_bWorldLoaded;              // 0x07c
	uint8            m_pad_80[0x8c - 0x80];
	void*            m_hObjectRecHash;            // 0x08c

	// 0x00413310
	LTBOOL Init(CClientMgr* pClientMgr);
	// 0x00413430
	LTRESULT SetConnection(uint32 nValue);
	// 0x00413cd0
	LTRESULT SendToServer(void* pMsg);
	// 0x00413cf0
	void ResetRecords();
	// 0x004143d0
	void UnloadWorld();
	// 0x00414860 / 0x004148a0
	LTBOOL CreateRenderWorld();
	void   DestroyRenderWorld();
	// 0x00414b10
	CClientMgr* GetClientMgr();
	// 0x004143f0
	void   FreeWorldObjects();
	// 0x00477fb0 -- slot 4 of 0x004a1d18
	void   SetDisconnectCode(uint32 nCode, const char* pMsg);
};


// The 8-byte object at CClientMgr+0x508, vtable 0x004a1b00, 133 slots.  Only
// the vptr and the back pointer exist — 0x00410d70 allocates 8 bytes and
// stores exactly those two.  Slot numbers below are (displacement / 4) off
// 0x004a1b00.
class CClientCSBase
{
public:
	// Slots this file supplies.  Declared in slot order so the order is
	// visible; the bodies are further down.
	virtual void        _p00(void* p1, void* p2);                     // 0
	virtual CollisionInfo** GetCollisionInfo();                       // 1
	virtual void        TouchNotify(HLOCALOBJ hObj, HOBJECT hToucher,
	                                LTVector* pStopVel, float fForceMag); // 2
	virtual void        _p0c(void* p1, void* p2);                     // 3
	virtual void        _p10()=0;                                     // 4 -> 0x0048faa0
	// AVP2: slot 5 is the client's attachment walker (0x00419740); NOLF's
	// was the shared empty body 0x0048faa0.
	virtual void        UpdateAttachments(struct WMMoveState* pState); // 5
	virtual LTBOOL      IsMatch(void* pRec, uint32 nKey, void* pTest); // 6
	virtual void        _p1c(void* p1, void* p2);                     // 7
	virtual void        _p20(void* p1, void* p2);                     // 8
	virtual void        _p24()=0;                                     // 9 -> 0x0048fab0
	virtual void        _p28()=0;                                     // 10 -> 0x0048fa90
	virtual const char* GetSideName(void* pUnused);                   // 11
	virtual uint32      GetPhysicsLT();                               // 12
	virtual LTRESULT    GetGlobalForce(void* p1, LTVector* pVec);     // 13

	CClientMgr*     m_pClientMgr;                                 // 0x04
};

// What slot 6's third argument is called through: one virtual at 0x30
// (slot 12), asked for a yes/no.  A view of its own, because the shipped
// code only ever reaches that one slot (names ours).
class ISlot6TestView
{
public:
	virtual void _p00()=0; virtual void _p04()=0; virtual void _p08()=0;
	virtual void _p0c()=0; virtual void _p10()=0; virtual void _p14()=0;
	virtual void _p18()=0; virtual void _p1c()=0; virtual void _p20()=0;
	virtual void _p24()=0; virtual void _p28()=0; virtual void _p2c()=0;
	virtual LTBOOL Test()=0;                                          // 0x30

	// AVP2: compared against the record's +0x0c (PH 0x00419ab9, AvP2
	// 0x004179b9: `movzbl 0xbd(%ecx)`).
	uint8  m_pad_04[0xbd - 0x04];
	uint8  m_Unknown0bd;                                              // 0xbd
};

// The record slot 6 is handed.  Three fields, all read, none written.
class CSlot6Record
{
public:
	uint8  m_pad_00[0x08];
	uint32 m_nKey;                                // 0x08
	// AVP2: the gate, which must exceed the tested object's byte at +0xbd
	// (NOLF's was a flag at +0x10).
	uint32 m_Unknown0c;                           // 0x0c
};


// A surface, as far as the render-DLL teardown needs it.  The offsets past
// 0x0c are clientmgr.h's CSurface; what this file adds is the +0x04 link,
// proven by the wrap-terminated walk in surface_SaveAll, and the +0x08
// system-memory copy 0x0040f150 fills in.
class CSurfaceView
{
public:
	uint8           m_pad_00[0x04];
	CSurfaceView*   m_pNext;                      // 0x04
	void*           m_pSysMem;                    // 0x08
	void*           m_pRenderData;                // 0x0c  (clientmgr.h)
	uint32          m_nWidth;                     // 0x10  (clientmgr.h)
	uint32          m_nHeight;                    // 0x14  (clientmgr.h)
	uint32          m_nPitch;                     // 0x18  (clientmgr.h)
};

// clientmgr.h's m_nServerID: the id the server knows the object by, 0xffff
// for a client-only object (cltnew.cpp tests it the same way).
class CClientObjIDView
{
public:
	uint8   m_pad_00[0xb8];
	uint16  m_nServerID;                          // 0x0b8
	uint8   m_pad_ba[0xbc - 0xba];
	// ltbasedefs.h's OT_ type; movsbl at 0x0045bdea, so signed.  Read only
	// by cm_RemoveObject below (OT_MODEL == 1).
	char    m_ObjectType;                         // 0x0bc
	uint8   m_pad_bd[0x188 - 0xbd];
	// Bit 0 gates IClientShell::OnObjectRemove in cm_RemoveObject (0x00411c15).
	// clientmgr.h's m_ClientFlags.
	uint32  m_ClientFlags180;                     // 0x188
};

// The elements of CClientMgr's two LTLists, as far as the walks below go.
// The engine's LTList keeps the payload in the link's m_pData, so the only
// thing these walks know about an element is the pointer they free or call.
class CListItemView
{
public:
	virtual void _p00()=0;
	virtual void _p04()=0;
	virtual void Release()=0;                     // 0x08 — slot 2
};
#endif  // __CLIENTSHELLVIEWS_H__
