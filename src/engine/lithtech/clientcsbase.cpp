// *********************************************************************** //
//
//  MODULE:   CLIENTCSBASE (.CPP)   (file name ours) -- lithtech.exe only
//
//  The client side of the shared base, vtable 0x004a1b00: its slot bodies
//  (AvP2 1.0.9.6 from 0x004157f0; Primal Hunt 0x004196a0 .. 0x00419b40).
//  Its own translation unit: in Primal Hunt the run follows the loader
//  thread's <string> guard pair (0x00419670) and ends in its own
//  (0x00419b50, 0x00419b70).  Split out of clientmgr2.cpp, whose views are
//  repeated here.
//
// *********************************************************************** //

#if defined(PRIMAL_HUNT) && !defined(LT_SERVER_BUILD)
// PH: Primal Hunt's engine saw the STL's <string> here, through a header
// not yet identified (AvP2 1.0.9.6's did not): its translation unit ends
// in <string>'s guarded initializer of std::ctype<unsigned short>::id
// (guard 0x004f8014, atexit of the empty 0x00401790; 0x419b50).
#include <string>
#endif
#include <string.h>
#include <stdio.h>             // sprintf -- cs_ModelKeyCallback

#include "ltbasedefs.h"
#include "ltlink.h"
#include "iclientshell.h"
#include "de_error.h"          // RETURN_ERROR / RETURN_ERROR_SYM_DESC (server/)
#include "packet.h"            // CPacket::WriteType                   (server/)
#ifdef AVP2SRC_MODERN
#include "..\..\modern\engine\p1_frametime.h"   // M-11
#endif


#include "clientshellviews.h"


// ----------------------------------------------------------------------- //
//  Globals this run touches
// ----------------------------------------------------------------------- //

extern CClientMgr*  g_pClientMgr;             // 0x004b17e0  (clientmgr.h)

// The head of the client's surface list — a *circular* singly-linked list
// through CSurfaceView::m_pNext, which is why the walk stops when the next
// pointer comes back round to the head and not when it reaches null.  What
// makes it the surface list rather than any other list: 0x0040f150 reads
// +0x10 and +0x14 off each element as the width and height it multiplies
// into an allocation size, and hands +0x0c to the render DLL — clientmgr.h's
// CSurface, field for field.  (name ours)
//
// It is not a global of its own: 0x004b17a0 is the head field (+0x08) of the
// surface TU's list object at 0x004b1798, which cissurf.cpp defines as
// g_SurfaceListQ40C (a vptr, the count at +0x04, the head at +0x08).  The
// name below is that field, reached through the one definition.
#include "rendercalls.h"

// The engine's own client shell, published by its Init.  (name ours)
extern CClientShell*    g_pClientShell;           // 0x004b17ec  (clientshell.cpp)

// clientmgr.h: the flag the render DLL sets once it is up -- g_RenderStruct's
// +0x44, in the view below.

// Two more of the render-DLL function table clientmgr.h has the neighbours
// of (0x004b43dc onwards).  These two make and unmake the renderer's
// per-world object; the maker is handed the address of a one-field request
// struct, which is the only reason CClientShell::CreateRenderWorld has a
// local at all.  (names ours)
//
// Neither is a global of its own: 0x004b4358..0x004b44a7 is ONE object,
// clientrender.cpp's RenderStruct g_RenderStruct, and every render-DLL entry
// and render flag this file reaches is a field of it.  They are reached
// through that one definition, cast to the view below (the absolute
// address is the same `sym+disp` either way, so the code is unchanged).
#include "renderworld.h"

// clientmgr.h: the client's own console state.  The dword one past the last
// field that header models is written by two functions here, both times with
// the CClientMgr the console is to work through — the client's counterpart of
// ConsoleState::m_pServerMgr at +0x38.  It is declared on its own rather
// than added to ConsoleState, because that class lives in the shared
// src/engine/server headers.  (name ours)
extern CClientMgr*  g_pConsoleClientMgr;      // 0x004b2f44
// The object is src/engine/server's ConsoleState; this file only ever
// passes its address, so it is reached as the one definition and the
// address handed on under the view type the console calls here take.
class ConsoleStateRef;
class ConsoleState;
extern ConsoleState     g_ClientConsoleState;     // 0x004b2f00
#define g_ClientConsoleStateRef (*(ConsoleStateRef*)&g_ClientConsoleState)


// ----------------------------------------------------------------------- //
//  Helpers this run calls but does not define
// ----------------------------------------------------------------------- //

// The console entry points, in the shared console TU.  0x0041b420 takes the
// stage the command is allowed to run in plus a literal 1 that never varies;
// 0x0041b4c0 is the console's file runner (clientmgr.h names con_RunFile /
// con_SaveFile as the config-file pair, and 0x004116a0 hands it
// "autoexec.cfg").  (names ours where marked)
void con_ParseCommands(ConsoleStateRef* pState, char* pCommands, int nStage,
                       int nAlwaysOne);                             // 0x0041b420
void con_RunFile(ConsoleStateRef* pState, char* pFilename);         // 0x0041b4c0
void con_Sub41b820(int nWhich);                                     // 0x0041b820

// 0x00462900 is NOT dfree -- the shipped call below resolves here, while our `dfree` links to dalloc.cpp's real one somewhere else
// entirely.  This is the texture-data release: it hands the texture to the
// render DLL's own entry, then frees m_pEngineData unless it carries
// TDFLAG_TEXMOD.  See src/engine/lithtech/clienttexmgr.cpp, which decodes it.
void  tex_FreeTextureData(void* pTexture);                          // 0x00462900
void  sub_483c60(void* pItem);                                      // 0x00483c60
void  sub_429080(void* pItem);                                      // 0x00429080
// 0x00490200 is the image's one bare `ret`: /OPT:ICF folded every empty
// function onto it.  clienttexmgr.cpp defines it with one fixed argument,
// the manager, and both sites here are reached through that.  It has to be
// the fixed-argument spelling: with startload.cpp's varargs one VC6 cleans
// up after each call instead of sharing BindAllTextures' one `add $0xc`.
class CClientMgr;
void  sub_490200(CClientMgr* pClientMgr);             // 0x00490200
void  sub_404480(class CFileMgrView* pFileMgr);                     // 0x00404480
void  sub_41b200(void* pSub1268);                                   // 0x0041b200
void* sub_42cb20(int n1, int n2);                                   // 0x0042cb20
// The client message-dispatch table fill: zeroes 0x100 dwords at 0x004b48d0
// and stores nineteen handlers.  cdecl, no arguments -- reconstructed in
// src/engine/lithtech/cmodelload.cpp under this name.
void  cm_InitTable4b48d0Q474();                                     // 0x00477fe0
void  sub_411c80(CClientMgr* pClientMgr, void* pRecord, int nFlag); // 0x00411c80
LTBOOL surface_CopyOut(CSurfaceView* pSurface);                     // 0x0040f150
void  sub_414240(CClientMgr* pClientMgr, class CWtWorldView* pWorld); // 0x00414240


// ======================================================================= //
//  CClientMgr — the game DLL's two world notifications
// ======================================================================= //


// ======================================================================= //
//  The client side of the shared base — vtable 0x004a1b00
// ======================================================================= //

// 0x004157f0 — three bytes, `ret $0x8`.
//
// This one body fills FOUR slots of the table at 0x004a1b00: 0 (+0x000),
// 3 (+0x00c), 7 (+0x01c) and 8 (+0x020).  Four separate two-argument
// virtuals the client has nothing to do, compiled to identical code and
// folded into one by the linker — which is why the build needs /Gy, and why
// editing this one body moves four slots at once.  eax is not touched, so
// none of the four has a return value.
//
// Written out as four definitions because that is what the vtable says was
// declared; nothing distinguishes them but the slot they land in.
void CClientCSBase::_p00(void* /*p1*/, void* /*p2*/) {}
void CClientCSBase::_p0c(void* /*p1*/, void* /*p2*/) {}
void CClientCSBase::_p1c(void* /*p1*/, void* /*p2*/) {}
void CClientCSBase::_p20(void* /*p1*/, void* /*p2*/) {}

// 0x00415800 — slot 11 (+0x02c): the side's name.
//
// Eight bytes: load the literal, `ret $0x4`.  The argument is never read and
// neither is `this`, so both are dead and both are in the signature only
// because the shipped `ret $0x4` says a parameter was written.  This is the
// string that identifies the whole table: the server's counterpart at
// CServerMgr+0x6a8 is the other half of the same base.
const char* CClientCSBase::GetSideName(void* /*pUnused*/)
{
	return "CLIENT-OBJECT";
}

// 0x00415750 — slot 1 (+0x004): the address of the manager's 0x504 field.
//
// Nine bytes and no dereference of the result — `add $0x504,%eax` on the
// back pointer and out.  The field is real: CClientMgr::Init zeroes it at
// 0x0040fbd5.  What the caller does with the address is not visible from
// here, so the field keeps its offset for a name.
CollisionInfo** CClientCSBase::GetCollisionInfo()
{
	return &m_pClientMgr->m_pCollisionInfo;
}

// 0x00415760 — slot 2 (+0x008): the engine's touch notification.
//
// The client twin of server objmover.cpp's slot 2 (0x0047c120 /
// 0x10035269): record the collision in the manager's CollisionInfo, then
// tell the game.  Where the server hands MID_TOUCHNOTIFY to the object's
// class, the client calls IClientShell slot 22 (+0x58), OnTouchNotify
// (hMain, pInfo, forceMag) -- the shipped pushes are the float as an
// integer move, then the CollisionInfo pointer, then the first argument.
// The pointer is re-read off the manager at each use, as on the server.
//
// AVP2: AvP2's and Primal Hunt's (PH 0x004196b0, 141 bytes; AvP2
// 0x004175a0, the same bytes) also clear the polygon: unless the toucher is
// null, answers its slot 13 (+0x34) or is of type 2 (OT_WORLDMODEL) or 9
// (OT_CONTAINER) -- the byte at +0xbc -- m_hPoly becomes INVALID_HPOLY
// (0x004196f7..0x0041970e).  Slot 13's meaning is not established here.
class CTouchObjectViewQ526
{
public:
	virtual void   _v00()=0; virtual void _v04()=0; virtual void _v08()=0;
	virtual void   _v0c()=0; virtual void _v10()=0; virtual void _v14()=0;
	virtual void   _v18()=0; virtual void _v1c()=0; virtual void _v20()=0;
	virtual void   _v24()=0; virtual void _v28()=0; virtual void _v2c()=0;
	virtual void   _v30()=0;
	virtual LTBOOL Unknown34()=0;                 // slot 13

	uint8  m_pad_04[0xbc - 0x04];
	uint8  m_ObjectType;                          // 0xbc
};

void CClientCSBase::TouchNotify(HLOCALOBJ hObj, HOBJECT hToucher,
                                LTVector* pStopVel, float fForceMag)
{
	if (m_pClientMgr->m_pCollisionInfo)
	{
		m_pClientMgr->m_pCollisionInfo->m_vStopVel = *pStopVel;
		m_pClientMgr->m_pCollisionInfo->m_hObject  = hToucher;

		if (hToucher)
		{
			CTouchObjectViewQ526* pToucher = (CTouchObjectViewQ526*)hToucher;

			if (!pToucher->Unknown34() &&
			    pToucher->m_ObjectType != OT_WORLDMODEL &&
			    pToucher->m_ObjectType != OT_CONTAINER)
			{
				m_pClientMgr->m_pCollisionInfo->m_hPoly = INVALID_HPOLY;
			}
		}

		if (m_pClientMgr->m_pClientShell)
			m_pClientMgr->m_pClientShell->OnTouchNotify(
			    hObj, m_pClientMgr->m_pCollisionInfo, fForceMag);
	}
}

// AVP2: 0x00419740, slot 5 (+0x014) -- the client's twin of objmover.cpp's
// CObjectMoverQ47C::UpdateAttachments (server.dll 0x10045177): move every
// attached child to where its attachment puts it relative to the parent.
// The client differs from the server in three ways, each read off the
// bytes: a child with none of FLAG_SOLID | FLAG_TOUCH_NOTIFY |
// FLAG_CONTAINER (0x20012000) is skipped outright (0x004197a1); the place
// is computed in line -- quat_ConvertToMatrix (0x00451180), the
// one-argument Apply3x3 (0x00419a40 and its copy-back), the parent's
// position added -- where the server calls 0x1002a7ed; and every move goes
// with flags 5 (0x00419822).  The rotation is the parent's times the
// attachment's (LTRotation::operator*, quat_Mul 0x004199b0), compared with
// LTRotation::Equals at 0.00001f (the double at 0x004d4eb8); a world model
// or container is turned through wm_RotateWorldModel (0x00466a40) with the
// child's own priority, anything else takes the rotation.  The child comes
// from clienttexmgr.cpp's tbl_GetObject (0x00428dc0).  The frame is the
// matrix, then the move request, then the scalars (names ours).
//
// IDENTICAL (611 bytes).  Two spellings are load-bearing: the child tests
// nest the body (a `continue` puts the `this` spill four bytes high), and
// the world-model test repeats the child's null test, which VC6 folds but
// which is what lays the rotate arm out first (0x00419920..0x00419926: `je`
// then `jne` to the assignment); `==`/`||`, `!=`/`&&`, a switch and a
// `continue` out of the rotate arm all put the assignment first.
struct WMMoveState
{
	// servermgr.h's inline constructor (one zero to +0x00, +0x04, +0x08,
	// +0x64 and +0x68: 0x00419756..0x00419769).
	WMMoveState()
	{
		m_pContainer = LTNULL;
		m_pUnknown04 = LTNULL;
		m_pObj       = LTNULL;
		m_nUnknown64 = 0;
		m_fUnknown68 = 0.0f;
	}

	void*                    m_pContainer;  // +0x00
	void*                    m_pUnknown04;  // +0x04
	class CAttachObjectQ558* m_pObj;        // +0x08
	uint32                   m_nUnknown0C;  // +0x0c
	uint32                   m_pPushList;   // +0x10
	uint32                   m_nPushCount;  // +0x14
	uint8                    m_pad_18[0x64 - 0x18];
	uint32                   m_nUnknown64;  // +0x64
	float                    m_fUnknown68;  // +0x68
};

// ltobject_internal.h's Attachment.
#include "attachments.h"

// ltobject_internal.h's LTObject, at the fields the walk reaches.
class CAttachObjectQ558
{
public:
	uint8            m_pad_000[0x88];
	uint32           m_Flags;               // 0x088
	uint8            m_pad_08c[0x98 - 0x8c];
	Attachment* m_pAttachments;        // 0x098
	LTRotation       m_Rotation;            // 0x09c
	uint8            m_pad_0ac[0xbc - 0xac];
	char             m_ObjectType;          // 0x0bc
	uint8            m_BlockingPriority;    // 0x0bd
	uint8            m_pad_0be[0x194 - 0xbe];
	LTVector         m_Pos;                 // 0x194
};

void* tbl_GetObject(CClientMgr* pClientMgr, uint16 nID);  // 0x00428dc0
void  quat_ConvertToMatrix(LTRotation* pRot, LTMatrix* pMat);        // 0x00451180
void  wm_MoveObject(WMMoveState* pState, LTVector vPos, uint32 flags);   // 0x00462610
void  wm_RotateWorldModel(WMMoveState* pState, LTRotation* pRotation, int bUnknown); // 0x00466a40

// objmover.cpp's six-field move-request fill (om_InitMoveState).
static inline void cm_InitMoveStateQ558(WMMoveState* pState, void* pContainer,
                                        void* pUnknown04, CAttachObjectQ558* pObj,
                                        uint32 nPriority)
{
	pState->m_pContainer = pContainer;
	pState->m_pUnknown04 = pUnknown04;
	pState->m_pObj       = pObj;
	pState->m_nUnknown0C = nPriority;
	pState->m_pPushList  = 0;
	pState->m_nPushCount = 0;
}

void CClientCSBase::UpdateAttachments(WMMoveState* pState)
{
	LTMatrix           mRot;
	WMMoveState        state;
	Attachment*   pAttach;
	CAttachObjectQ558* pChild;
	LTVector           vOffset;

	for (pAttach = pState->m_pObj->m_pAttachments; pAttach; pAttach = pAttach->m_pNext)
	{
		pChild = (CAttachObjectQ558*)tbl_GetObject(
		    (CClientMgr*)m_pClientMgr, pAttach->m_nChildID);

		if (pChild && (pChild->m_Flags & 0x20012000))
		{
			vOffset = pAttach->m_Offset.m_Pos;

			quat_ConvertToMatrix(&pState->m_pObj->m_Rotation, &mRot);
			mRot.Apply3x3(vOffset);

			LTVector vNew = pState->m_pObj->m_Pos + vOffset;

			cm_InitMoveStateQ558(&state, pState->m_pContainer, pState->m_pUnknown04,
			                     pChild, pState->m_nUnknown0C);

			wm_MoveObject(&state, vNew, 5);

			LTRotation rRot = pState->m_pObj->m_Rotation * pAttach->m_Offset.m_Rot;

			if (!rRot.Equals(pChild->m_Rotation, 0.00001f))
			{
				if (pChild && (pChild->m_ObjectType == OT_WORLDMODEL ||
				               pChild->m_ObjectType == OT_CONTAINER))
				{
					cm_InitMoveStateQ558(&state, pState->m_pContainer,
					                     pState->m_pUnknown04, pChild,
					                     pChild->m_BlockingPriority);

					wm_RotateWorldModel(&state, &rRot, 1);
				}
				else
				{
					pChild->m_Rotation = rRot;
				}
			}
		}
	}
}

// 0x00410eb0 — slot 12 (+0x030): two dereferences off the back pointer.
// Thirteen bytes, no null checks, no work: the manager's 0x4c0 object and
// its dword at +0x0c.  Both keep their offsets — nothing in this run
// establishes what either is.
uint32 CClientCSBase::GetUnknown4c0_0c()
{
	return *(uint32*)((uint8*)((class CUnknown4C0*)m_pClientMgr->m_pClientDE) + 0x0c);
}

// 0x00419b00 — slot 13 (+0x034), PH (AvP2 0x00417a00, the same bytes):
// copy the manager's vector at +0x4dc out through the second argument when
// it is there, and say LT_OK either way.  The two copies are two arms on the
// first argument's null test (0x00419b0a), each with its own copy; only the
// null arm returns from inside (0x00419b2b).  What the first argument is is
// not visible here.
LTRESULT CClientCSBase::GetUnknown4dc(void* p1, LTVector* pVec)
{
	if (!p1)
	{
		if (pVec)
		{
			*pVec = m_pClientMgr->m_vUnknown04dc;
			return LT_OK;
		}
	}
	else
	{
		if (pVec)
			*pVec = m_pClientMgr->m_vUnknown04dc;
	}

	return LT_OK;
}

// 0x004157c0 — slot 6 (+0x018): does this record match?
//
// `this` is never read, which is what makes the body worth stating exactly.
// Three NESTED positive guards with one `return LTFALSE` after them: all
// three failures jump forward to the one shared `xor %eax,%eax; ret $0xc`
// at the end (0x004157eb), and the success tail `mov $0x1,%eax; ret $0xc`
// sits inside.  Three early refusals instead gave each its own inline
// epilogue and a `neg/sbb/neg` for the last test.  The last test is a
// virtual on the third argument, slot 12 (+0x30), asked for a truth value.
LTBOOL CClientCSBase::IsMatch(void* pRec, uint32 nKey, void* pTest)
{
	CSlot6Record*   pRecord = (CSlot6Record*)pRec;
	ISlot6TestView* pObj    = (ISlot6TestView*)pTest;

	// AVP2: PH 0x00419aa0 / AvP2 0x004179a0 (58 bytes): the key first, then
	// the record's +0x0c against the object's +0xbd, then the virtual.
	if (pRecord->m_nKey == nKey)
	{
		if (pRecord->m_Unknown0c > pObj->m_Unknown0bd)
		{
			if (pObj->Test())
				return LTTRUE;
		}
	}

	return LTFALSE;
}
