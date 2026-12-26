// *********************************************************************** //
//
//  MODULE:   Q414000 (.CPP)   (file name ours)
//
//  PURPOSE:  lithtech.exe 0x004144e0 .. 0x00415ec0 -- the parts of the
//            CLIENT SHELL's world-load run that nothing under src/engine/
//            has reached yet: the vis-container world models DoLoadWorld
//            builds, the two object-create constructors that run emits, the
//            server-inherited-model check, and the loader thread's model
//            entry point, plus the client message helper's
//            WriteFormattedString, five per-frame update walks and the
//            sprite tracker update 0x00483d00 they call.
//
//  WHICH MODULE THIS IS, AND WHERE THE SEAM FALLS
//  ----------------------------------------------
//  The .data literal pool read in ADDRESS ORDER splits the cluster
//  (0x00414000..0x00418000) in exactly one place:
//
//      0x004a85b0 "LT_INVALIDWORLDFILE"                  0x004141d1
//      0x004a85c4 "CreateVisContainerObjects failed"     0x0041413c
//      0x004a85ec "Entering world %s"                    0x0041402e
//      0x004a8600 "CClientShell::DoLoadWorld"            0x004140cb
//      0x004a867c "textures\default_texture.dtx"         0x00414358
//      0x004a869c "Unable to find world texture %s"      0x00414338
//      0x004a86bc "Client inherited model %s from server!" 0x004149ce
//      0x004a86fc "CLoaderThread::LoadModel(%s)"         0x004156f8
//      0x004a871c "CLIENT-OBJECT"                        0x00415800  <-- last
//      ---------------------------------------------------------------------
//      0x004a8750 "Error: (point) physics recursed infinitely on a %s"
//                                                        0x00417d83  <-- first
//      0x004a8784 "Error: physics recursed infinitely on a %s"  0x0041810b
//      0x004a87b0 "World %s doesn't have PBlocks!"       0x00417eee
//
//  Everything above the rule is the client shell -- the same run
//  src/engine/lithtech/clientmgr2.cpp already documents from 0x0040e9d0.
//  Everything below it is src/engine/server/worldsim.cpp, which the lithtech
//  build ALREADY COMPILES (build/engine.sh's lithtech line ends with
//  ..\server\worldsim.cpp).  The seam is therefore between 0x00415800 and
//  0x00417d83, and matching the built worldsim.obj against the image puts it
//  exactly: that object's matched functions in the cluster run
//  0x004162e0 / 0x00416380 / 0x004163e0 / 0x00416440 / 0x004164a0 /
//  0x00416500 / 0x00416560 / 0x00416060 / 0x00416ba0 / 0x00416da0 /
//  0x00417c10 / 0x00417ce0 / 0x00418410, and the client shell's own matched
//  and near functions run 0x00414370 / 0x004144b0 / 0x004148d0 / 0x004157c0.
//  The two objects are INTERLEAVED in the image, so the seam is not a single
//  address -- which is why the enumerated rows below had to be attributed one
//  at a time.
//
//  ENUMERATED ROWS ALREADY WRITTEN ELSEWHERE  (evidence, not opinion)
//  ------------------------------------------------------------------
//  Five of the seven rows handed to this file belong to worldsim.cpp and are
//  already written there, as NEARS rather than matches; a scan that
//  drops a row only when its ADDRESS is mentioned under src/engine/
//  could not see them.  worldsim.cpp carries server.dll addresses
//  (0x1000xxxx) in its comments, never lithtech.exe's.  Sizes below are
//  from matching src/engine/lithtech/Release/worldsim.obj against the
//  retail lithtech.exe:
//
//    0x004152f0  621 bytes   ?w_IsPolyBlocking@@YAHPAVWorldPolyOwner@@@Z,
//                621 bytes in worldsim.obj -- EXACT size agreement, and the
//                shape agrees too: one cdecl argument, `pOwner->+0x28`'s
//                +0x38 bit 0 as the entry gate, a sphere-sphere rejection
//                against g_fBoxRadius, then a clip of the owner's vertex run
//                (+0x50 count, +0x54 stride-0x18 run) against the six
//                16-byte box planes at 0x004b27d4..0x004b2834.  The decoded
//                map's `bridged-callsite` row for this address is RIGHT.
//    0x004165c0  the row's 430 bytes CUT AN INSTRUCTION IN HALF
//                (0x0041676d ends at 0x00416770).  The real
//                extent is 0x004165c0..0x004169d9, 1,049 bytes with seven
//                bytes of lea-nop padding after it -- and worldsim.obj's
//                ?ws_ShiftBox@@YAHXZ is 1,055 bytes.
//    0x004169e0  436 bytes = ?Setup@CSimContext@@QAEXXZ, 435 bytes in
//                worldsim.obj; already a documented near.
//    0x00417da0  994 bytes = ?ws_MoveObject@@YAXPAVCMoveState@@PAVCBounceState@@@Z,
//                1,025 bytes in worldsim.obj.  It is the only function in
//                the image that raises BOTH "World %s doesn't have PBlocks!"
//                (0x00417eee) and "Error: physics recursed infinitely on a
//                %s" (0x0041810b), and worldsim.cpp's ws_MoveObject is the
//                only function in our source that raises both.
//
//  And two rows ARE NOT FUNCTIONS AT ALL.  Both were enumerated as `ptr`
//  rows -- an address found as a dword somewhere in the image -- and both
//  dwords are ACCIDENTS OF ASCII in the PE import name table:
//
//    0x00416f66  the dword at .rdata 0x004a5e7c.  The bytes around it are
//                "\x50\x01GetStartupInfoA\0\xca\0GetCom", so the dword read
//                at 0x004a5e7c is 'f','o','A',0 -- the tail of
//                "GetStartupInfoA" -- which is 0x00416f66 little-endian.
//    0x0041726f  the dword at .rdata 0x004a5190.  "\x9a\x01LoadCursorA\0
//                \x9e\x01LoadIc" -- 'o','r','A',0 = 0x0041726f.
//
//  Neither address is the target of any call in the image, and there are
//  branches LEAVING both rows (0x00417008 -> 0x00417437 and
//  0x0041708b -> 0x004172a7 out of the first; 0x00417428 -> 0x00417018 back
//  into it from the second).  Both are interior blocks of the function that
//  starts at the call target 0x00416de0 and runs to 0x004176bf -- 2,272
//  bytes against the 2,175 of worldsim.obj's
//  ?TestPoly@CSimContext@@QAEHPAVWorldPolyOwner@@PAVWorldPoly@@@Z.
//
//  So ONE of the seven rows was new work, and this file takes it plus the
//  four neighbouring client-shell rows still uncovered in the same run
//  (0x004147f0, 0x00414930, 0x00414a00, 0x004156d0).
//
//  EVERY symbol defined here carries a Q414 suffix so this TU cannot collide
//  with src/engine/lithtech/clientmgr2.cpp or clientmgr.h at link time.
//  ObjectCreateStruct and LTRotation are the SDK's own
//  (src/LT2/sdk/inc/ltbasedefs.h, ltrotation.h) and are NOT renamed: this file
//  cannot reproduce 0x004147f0 or the two inlined Clear() blocks in
//  0x004144e0 with a stand-in view, because it is the header's own field
//  order and its inline LTRotation::Init that the shipped bytes lay out.
//
//  Build /O2 /Gy (build/engine.sh's lithtech line, cl 8447).
//
// *********************************************************************** //

#if defined(PRIMAL_HUNT) && !defined(LT_SERVER_BUILD)
// PH: Primal Hunt's engine saw the STL's <string> here, through a header
// not yet identified (AvP2 1.0.9.6's did not): its translation unit ends
// in <string>'s guarded initializer of std::ctype<unsigned short>::id
// (guard 0x004f8014, atexit of the empty 0x00401790; 0x419420).
#include <string>
#endif
#include <string.h>
#include <stdarg.h>

#include "ltbasedefs.h"
#include "ltlink.h"
#ifdef AVP2SRC_MODERN
#include "..\..\modern\engine\p1_frametime.h"   // M-11
#endif


// ======================================================================= //
//  WHAT THIS TU BORROWS
//
//  Stand-in declarations only.  Every offset is the displacement the shipped
//  code actually uses and the address it was read from is in the comment.
// ======================================================================= //

#define CLIENTCREATE_CONSTRUCTOR
#include "worldupdates.h"


// ----------------------------------------------------------------------- //
//  Helpers this run calls but does not define
// ----------------------------------------------------------------------- //

// 0x004221f0 -- build the engine's internal name for one of a world's
// vis-container blockers.  `sprintf(pOut, "%s%d %s", "#$#", nIndex,
// pszWorldName)` behind two guards: it refuses a buffer under 8 bytes and
// refuses a world name longer than nMaxLen-8.  Returns non-zero on success.
// What names it is its inverse at 0x00424f52, which takes a name apart with
// the same "#$#" prefix and a "%d %s" tail.  (name ours)
int fs_GetTableName(const char* pszWorldName, uint32 nIndex,
               char* pOut, uint32 nMaxLen);                    // 0x004221f0

// src/engine/lithtech/clientmgr.h declares this one already, at this
// address and with this signature; it is restated because that header is
// shared with work in flight.  The last two arguments are the two integers
// the two branches below disagree about (0 and 0 from the per-blocker
// branch, 1 and 0 from the whole-world branch).
LTRESULT cm_CreateObject(CClientMgr* pClientMgr, uint32 nServerID,
                    CClientCreateRequest* pRequest, HLOCALOBJ* phObject,
                    int nUnknown1, int nUnknown2);             // 0x00411a70


// ======================================================================= //
//  CClientShell::CreateVisContainerObjects -- 0x004144e0
//
//  WHAT NAMES IT.  DoLoadWorld calls this at 0x00414112 and reports
//  "CreateVisContainerObjects failed" (0x004a85c4, pushed at 0x0041413c)
//  when it comes back zero.  That is the whole of the naming evidence and it
//  is enough: the string is the function's own name plus " failed".
//
//  WHAT IT DOES.  Every world the client has loaded gets client-side
//  WorldModel objects made for the parts of it the server treats as
//  geometry: either one object per blocker in the world's +0x140 run, named
//  through 0x004221f0, or -- if the world carries bits 4 or 5 instead -- one
//  object for the whole world, named after the world file and placed at the
//  world's own +0xe8 point.
//
//  THE INLINE BUDGET IS THE SOURCE (measured; this used to say "nothing in
//  the source can ask for either").  Shipped CALLS ObjectCreateStruct::
//  Clear() inside the inlined constructor (0x004144f2 -> 0x004147f0), CALLS
//  CClientFileRef's constructor in the skin-array loop (0x00414513 ->
//  0x004147e0), expands the first Clear() whole, and expands the second
//  with LTRotation::Init left as the call (0x004146e7 -> 0x00402ea0).  That
//  is /O2's per-function inline budget running out, and three inline
//  expansions the old source did not have spend exactly enough of it:
//    * the world list at CClientMgr+0x188 as a CMoArray-shaped view with
//      in-class GetSize() and operator[] -> Get() (the CArray32c/CArray188
//      pairing in clientmgr3.cpp's header: vptr, m_pArray +0x18c,
//      m_nElements +0x190);
//    * the blocker run at world+0x138 the same way (GetSize() on +0x140);
//    * SAFE_STRCPY (ltbasedefs.h) for the file name -- LTStrCpy's
//      `strncpy(dest, src, 127); dest[127] = 0` at 0x00414744 / 0x00414754.
//  With the first alone the function is 765 bytes, with the first two 762;
//  all three give 758, identical, and emit 0x004147e0 / 0x004147f0 too.

//  ALLOCATION, NOT SOURCE.  %ebp holds the constant 2 from 0x004144f9 to the
//  end and serves as the skin-array count, the Clear() skin-loop count AND
//  the OT_WORLDMODEL stored at 0x00414615 / 0x00414731.
// ======================================================================= //

LTBOOL CClientShellQ414::CreateVisContainerObjects()
{
	// Declaration order is fixed by construction order: the shipped code
	// runs ObjectCreateStruct's constructor (0x004144f2) BEFORE the request's
	// three-store-plus-loop one (0x004144fe..0x0041451c).
	ObjectCreateStruct       ocs;
	CClientCreateRequest request;
	CClientMgr*          pClientMgr;
	CClientWorldRecQ414*     pRec;
	HLOCALOBJ                hObject;
	uint32                   i, j;

	request.m_pStruct = &ocs;

	pClientMgr = GetClientMgr();

	// The bound is re-read every iteration (0x004147a6 reloads it after the
	// body), so it is written out here rather than cached.
	for (i = 0; i < ((CWorldRecArrayQ414*)&pClientMgr->m_pWorldModelsVtbl)->GetSize(); i++)
	{
		pRec = (*(CWorldRecArrayQ414*)&pClientMgr->m_pWorldModelsVtbl)[i];

		if (pRec->m_pWorld->m_Flags & 0x8)
		{
			// Same rule for the inner bound: 0x00414674 re-reads
			// pRec->m_pWorld->m_nBlockers through a fresh load of
			// pRec->m_pWorld.
			for (j = 0; j < pRec->m_pWorld->m_Blockers.GetSize(); j++)
			{
				ocs.Clear();
				ocs.m_ObjectType = OT_WORLDMODEL;
				ocs.m_Flags      = FLAG_RAYHIT | FLAG_SOLID;

				// 0x0041462c pushes 0x80 -- the whole buffer, not
				// MAX_CS_FILENAME_LEN.
				if (!fs_GetTableName(pRec->m_pWorld->m_Name, j,
				                ocs.m_Filename, MAX_CS_FILENAME_LEN + 1))
				{
					return LTFALSE;
				}

				if (cm_CreateObject(m_pClientMgr, 0xffff, &request, &hObject,
				               0, 0))
				{
					return LTFALSE;
				}
			}
		}
		else if (pRec->m_pWorld->m_Flags & 0x30)
		{
			ocs.Clear();
			ocs.m_ObjectType = OT_WORLDMODEL;
			ocs.m_Flags      = FLAG_VISIBLE | FLAG_RAYHIT | FLAG_SOLID;

			// 0x00414744 pushes 0x7f and 0x00414754 writes the terminator
			// at ocs.m_Filename[127] -- strncpy with the length one short of
			// the buffer, then a hand-written NUL.
			SAFE_STRCPY(ocs.m_Filename, pRec->m_pFile->m_Name)

			ocs.m_Pos = pRec->m_pWorld->m_vPos;

			if (cm_CreateObject(m_pClientMgr, 0xffff, &request, &hObject, 1, 0))
				return LTFALSE;
		}
	}

	return LTTRUE;
}


// ======================================================================= //
//  CClientShell::GetClientMgr -- 0x00414b10
//
//  Not new work -- src/engine/lithtech/clientmgr2.cpp already declares it at
//  this address ("four bytes: the back pointer, straight out").  It is
//  defined here only because CreateVisContainerObjects CALLS it
//  (0x0041452a) rather than reading the member, while the two object-create
//  sites inside the loop read `m_pClientMgr` straight (0x00414656,
//  0x0041478e).  That split is in the source, not in the optimiser: an
//  out-of-line accessor cannot be inlined at one site and called at another
//  in the same function.
//
//  IF clientmgr2.cpp DEFINES THIS TOO, DELETE ONE OF THEM.  Two definitions
//  of the same three bytes are two COMDATs; /Gy folds them, but only one TU
//  should own it.
// ======================================================================= //

CClientMgr* CClientShellQ414::GetClientMgr()
{
	return m_pClientMgr;
}


// ======================================================================= //
//  MORE OF THE SAME RUN
//
//  The three functions below are the client-shell rows still uncovered
//  beside 0x004144e0 in 0x414000..0x418200.
//
//  0x004147e0 and 0x004147f0 are not written as functions at all: they are
//  the two CONSTRUCTOR COMDATs 0x004144e0 above forces this TU to emit.
//      0x004147e0  CClientFileRef::CClientFileRef(), 14 bytes, the
//                  out-of-line copy the array-of-two loop at 0x00414511
//                  calls.
//      0x004147f0  ObjectCreateStruct::Clear(), 109 bytes, out of line
//                  (no `mov eax,ecx` this-return, so NOT the constructor;
//                  cmgsurf.cpp's note agrees), LTRotation::Init expanded in
//                  it (0x00414814..0x00414827).  This TU now emits and
//                  matches both.
// ======================================================================= //

// ltnew1.cpp's spelling: one object, one name.
class CDepRecord;                                          // ltnew1.cpp's
extern CDepRecord         g_SoloModelDepRecord;                // 0x004a8380
extern int                g_DebugLevelQ414;                    // 0x004b0ab0

// The .bss flag the inherit check opens with.  Not in any initialised
// section, read once
// and tested against zero -- nothing here says what it holds.  (name ours)
extern uint32             g_LocalNoFlagQ414;                   // 0x004b329c

// cmodelload.cpp's cm_GetFileNameQ474 / cm_FindFileQ474, restated so this TU
// stands alone.  m_nFileType == 2 is the lookup-by-local-id form: 0x004046a9
// compares the identity's +0x00 against 2 and only then reads its +0x08 word
// and hands it to 0x00404410.
char* cm_GetFileNameQ414(CluFileMgr* pFileMgr,
                         CClientFileRef* pIdent);          // 0x004045d0
class CFileRecQ414* cm_FindFileQ414(CluFileMgr* pFileMgr,
                                    CClientFileRef* pIdent,
                                    uint8 nType);              // 0x00404680

#include "modelfile.h"

// ltnew1.cpp's CKeyedListView / cmodelload.cpp's list, shared.
#include "keyednode.h"


CKeyedNodeView* cb_MakeNodeQ414(void* pKey, void* pData);      // 0x0043c500
LTRESULT        cb_AddNodeQ414(CKeyedListView* pList,
                               CKeyedNodeView* pNode);         // 0x0043c580

void con_ConsolePrintQ414(char* pFormat, ...);                 // 0x0042e6f0


// ======================================================================= //
//  cs_InheritFileFromServer -- 0x00414930
//
//  WHAT NAMES IT.  The one string it raises, "Client inherited model %s from
//  server!" (0x004a86bc, pushed at 0x004149ce).  The name is ours; the word
//  "inherited" is the shipped string's.
//
//  WHAT THE ARGUMENT IS.  Not settled, and this file does not pretend it is.
//  What the bytes give: a uint16 at +0x1c that is the file manager's LOCAL
//  ID (0x0041496e loads a word and 0x00414974 stores it into the identity's
//  +0x08), and a four-byte keyed-list head at +0x14 (0x0041499f computes
//  +0x14 and hands it to cb_AddNode, whose only field is the head pointer at
//  +0x00).  cmodelload.cpp's ModelQ474 has a keyed list at exactly +0x14 --
//  its own note says so in as many words -- and the string says "model", so
//  a Model is the likely class; but ModelQ474 also spells +0x14..+0x1f as
//  one LTLink, which would put this uint16 inside that link's m_pData, and
//  nothing here settles which spelling is right.  So the view below claims
//  only the two offsets it reads.
//
//  TWO CALL SITES, both outside this run: 0x00463c89 and 0x0046add3.
// ======================================================================= //

class CInheritOwnerQ414
{
public:
	uint8          m_pad_00[0x14];
	CKeyedListView m_CleanupList;                              // 0x14
	uint8          m_pad_18[0x1c - 0x18];
	uint16         m_nLocalID;                                 // 0x1c
};

void cs_InheritFileFromServerQ414(CInheritOwnerQ414* pOwner)
{
	// Declared before the guard, and it shows: the constructor's three
	// stores are emitted at 0x0041493b..0x0041494b, ABOVE the branch at
	// 0x00414952, so the m_nFileType = 0 the constructor writes cannot be
	// folded into the 2 written below it -- the two stores are in different
	// blocks.
	CClientFileRef ident;
	CFileRecQ414*      pRec;

	if (!g_LocalNoFlagQ414)
	{
		ident.m_nFileType = 2;
		ident.m_nLocalID  = pOwner->m_nLocalID;

		pRec = cm_FindFileQ414(g_pClientMgr->m_pFileMgr, &ident, 1);

		if (pRec && !pRec->m_pData)
		{
			pRec->m_pData = pOwner;

			cb_AddNodeQ414(&pOwner->m_CleanupList,
			               cb_MakeNodeQ414(&g_SoloModelDepRecord, pRec));

			if (g_DebugLevelQ414 >= 1)
			{
				con_ConsolePrintQ414(
				    "Client inherited model %s from server!",
				    cm_GetFileNameQ414(g_pClientMgr->m_pFileMgr,
				                       &ident));
			}
		}
	}
}


// ======================================================================= //
//  cs_DirtyAllModels -- 0x00414a00
//
//  WHAT NAMES IT.  Its only call site, 0x0047558d, is the tail of the
//  SERVER's copy of the same walk: 0x00475560 runs the identical loop over
//  the server manager's own list at +0x5c4, sets the same bit on the same
//  +0x1dc model, and then calls this to do the client's half.  So this is
//  the client side of one operation that touches both managers' object
//  lists.  Both names below are ours.
//
//  WHAT THE TWO SIDES DO NOT SHARE, and it is in the source, not the
//  optimiser: the server's loop tests ONLY `pObj->m_pModel` (0x0047557e),
//  while the client's tests `!pObj->m_Unknown188 && pObj->m_pModel`
//  (0x00414a2a / 0x00414a2e).  Two copies of one walk that were edited
//  apart, the way clientmgr2.cpp's note on the two LTList constructors
//  describes.
//
//  The list is an LTLink used as its own end marker -- 0x00414a10 takes the
//  ADDRESS of +0x420 and compares every m_pNext against it -- so the walk
//  stops on the head and not on null, which is ltlink.h's LTList exactly.
//  The head's address is held in %esi for the whole walk (never re-read
//  from g_pClientMgr), which is the named pListHead local: without it the
//  store through the model may alias the global and VC6 reloads it every
//  iteration (80 bytes against 68).
// ======================================================================= //

// The model's flag word, at the offset the read-modify-write at
// 0x00414a32..0x00414a37 uses.  Bit 0 is all this run sets.  cmodelload.cpp's
// ModelQ474 leaves +0x20 inside m_pad_20 and names nothing there, so the
// name is ours.  (The server's copy of this same statement compiles to
// `orl $0x1,0x20(%ecx)` at 0x00475582 and the client's to a load, `or
// $0x1,%al`, and a store.  That is SOURCE, not allocation: the client reads
// +0x188 and +0x1dc into two locals before testing either -- both loads
// sit above both tests at 0x00414a1e / 0x00414a24 -- and the store through
// the model local takes the load/or/store form.  Written as one `&&` over
// the members it came out `orl` with the loads interleaved.)
class ModelQ414
{
public:
	uint8  m_pad_00[0x20];
	uint32 m_Flags20;                                          // 0x20
};

// The client object, as far as this walk reaches it.  +0x1dc is
// clientmgr.h's CClientModel::m_pModel and cmodelload.cpp's
// CClientObjectQ474::m_pModel, at the same offset in both.
//
// AVP2: (those are NOLF's) AvP2's object has them at +0x190 and +0x1f8
// (0x00416844).
//
// PH: Primal Hunt's model is four bytes further on, +0x1fc (0x004188a4),
// behind the extra texture at +0x1d0 (cmodelload.cpp).
class CClientObjectQ414
{
public:
	uint8      m_pad_000[0x190];
	uint32     m_Unknown188;                                   // 0x190
#ifdef PRIMAL_HUNT
	uint8      m_pad_194[0x1fc - 0x194];
#else
	uint8      m_pad_194[0x1f8 - 0x194];
#endif
	ModelQ414* m_pModel;                                       // 0x1f8 (PH 0x1fc)
};

void cs_DirtyAllModelsQ414()
{
	LTLink*            pCur;
	LTLink*            pListHead;
	CClientObjectQ414* pObj;
	uint32             bSkip;
	ModelQ414*         pModel;

	if (g_pClientMgr)
	{
		pListHead = &g_pClientMgr->m_ObjectLists[1].m_Head;
		for (pCur = pListHead->m_pNext; pCur != pListHead; pCur = pCur->m_pNext)
		{
			pObj   = (CClientObjectQ414*)pCur->m_pData;
			bSkip  = pObj->m_Unknown188;
			pModel = pObj->m_pModel;

			if (!bSkip && pModel)
				pModel->m_Flags20 |= 1;
		}
	}
}


// The client's message-object helper's WriteFormattedString (0x004155f0;
// Primal Hunt 0x004193b0): clientmsghelper.cpp.


// ======================================================================= //
//  CLoaderThread's constructor (0x00415660) and LoadModel (0x004156d0;
//  Primal Hunt 0x00419450, 0x004195f0): loaderthread.cpp, the loader
//  thread's own translation unit.
// ======================================================================= //


// ======================================================================= //
//  THE PER-FRAME OBJECT UPDATES (0x00415b50 .. 0x00415f9e; Primal Hunt
//  0x00419f40 .. 0x0041a49e): clientupdate.cpp, their own translation
//  unit (in Primal Hunt it ends in its own <string> guard pair, 0x0041a4a0).
// ======================================================================= //


// *********************************************************************** //
//  NOT WRITTEN HERE, AND WHY
//  -------------------------
//  Still untouched in this cluster and still CLIENT-SHELL work, i.e. the
//  right next targets for a file like this one:
//
//    (0x00414a50 is now written at the foot of this file.)
//    0x004155c0 / 0x00415580 -- the client message helper's WriteObjectID
//                and ReadObjectID (vtable 0x004a1dcc; see the helper above).
//    0x00415660 / 0x00415680 / 0x004156a0 -- CLoaderThread's constructor,
//                scalar-deleting destructor and ProcessMessage.
//    0x00415bb0 / 0x00415d00 -- the per-frame update driver and its
//                second walk (the object list's model trackers at +0x1f8
//                with callback 0x00415da0, then the list at +0x43c through
//                0x00483d00 at +0x1a8).
//
//  And NOT client-shell work at all, so not here and not anyone's new work:
//  0x004152f0, 0x004165c0, 0x004169e0, 0x00416210, 0x00416de0, 0x004176c0,
//  0x00417da0 and 0x00418190 are src/engine/server/worldsim.cpp functions --
//  w_IsPolyBlocking, ws_ShiftBox, CSimContext::Setup, ws_ProjectBox,
//  CSimContext::TestPoly, CSimContext::DeflectOffHit, ws_MoveObject and
//  ws_SetupSweptBox -- all already written there and all NEAR rather than
//  matched in this image.  An address scan cannot find them because worldsim.cpp
//  carries server.dll's addresses in its comments and never lithtech.exe's;
//  the header of this file sets out the evidence for each.  0x00416f66 and
//  0x0041726f are not functions.
// *********************************************************************** //


// ======================================================================= //
//  0x0046a280 (146 bytes) -- sm_RemoveObject, lithtech.exe's copy.
//
//  HOME: src/engine/server/smgr.cpp's sm_RemoveObject (server 0x1002ac20),
//  which is written and IDENTICAL in server.dll but near here (110 vs 146):
//  smgr.cpp declares the queued-object bank's Allocate (server 0x1000ed6f)
//  without a body, so it stays a call, while this image expands it two
//  levels -- the free-list head 0x004b17c4, the grow 0x00490c20 with the
//  bank 0x004b17ac and its cache size 0x004b17b4, and the unlink.  /Os
//  declines the same inline body, which is why server.dll calls it.  When
//  smgr.cpp's CObjQueueBank::Allocate gets the inline body below, this
//  stand-in can go.  (Q414 stand-ins, as elsewhere in this file.)
//
//  That expansion is AvP2 1.0.9.6's (0x0046a280). Primal Hunt's copy,
//  0x0047e6d0 (110 bytes, just after sm_LoadWorldObjects), CALLS the bank's
//  Allocate as server.dll does, and is IDENTICAL with the PH declaration
//  below.
// ======================================================================= //

// stdlith's StructBank: the cache size +0x08, the free list +0x18.
class StructBankQ414
{
public:
	uint32 m_StructSize;                     // +0x00
	uint32 m_AlignedStructSize;              // +0x04
	uint32 m_CacheSize;                      // +0x08
	uint32 m_nPages;                         // +0x0c
	uint32 m_nTotalObjects;                  // +0x10
	void*  m_pPageHead;                      // +0x14
	void*  m_pFreeList;                      // +0x18
};

// 0x00490c20 -- sb_AllocateNewStructPage.
void sb_GrowQ414(StructBankQ414* pBank, uint32 nCount);

#if 0
// RETIRED: smgr.cpp's CObjQueueBank declares Allocate without a body for
// Primal Hunt's engine too, so smgr.cpp's sm_RemoveObject is the function at
// 0x0047e6d0 (and AvP2's, expanded, at 0x00477ce0); this copy duplicated it.

// servermgr.h's sb_Allocate.
inline void* sb_AllocateQ414(StructBankQ414* pBank)
{
	void* pStruct = pBank->m_pFreeList;

	if (!pStruct)
	{
		sb_GrowQ414(pBank, pBank->m_CacheSize);

		pStruct = pBank->m_pFreeList;
		if (!pStruct)
			return LTNULL;
	}

	pBank->m_pFreeList = *(void**)pStruct;
	return pStruct;
}

class CObjQueueBankQ414
{
public:
#ifdef PRIMAL_HUNT
	// PH: called, not expanded (0x0047e6f3 `mov $0x4f0120,%ecx; call
	// 0x00404fb0`, the shared CObjectBank<T>::Allocate body), as in
	// sm_CreateNewID (smgrnew.cpp's CObjQueueBank). AvP2 1.0.9.6 expands it.
	LTLink* Allocate();
#else
	LTLink* Allocate() { return (LTLink*)sb_AllocateQ414(&m_Bank); }
#endif

	uint8          m_vptr[4];                // 0x004b17a8
	StructBankQ414 m_Bank;                   // 0x004b17ac
};

extern CObjQueueBankQ414 g_ObjQueueBankQ414;                   // 0x004b17a8

// servermgr.h's CServerMgr / LTObject, cut to the fields read here.
class CServerMgrQ46A
{
public:
	uint8  m_pad_00[0x1a0];
	uint32 m_Unknown1a0;                     // 0x1a0  bit 0: sweeping objects
	uint8  m_pad_1a4[0xc4c - 0x1a4];
	LTLink m_Link83c;                        // 0xc4c  the queued-object list
};

class LTObjectQ46A
{
public:
	uint8  m_pad_00[0x124];
	uint32 m_ChangeFlags;                    // 0x124
};

// 0x00429740 -- obj_FreeData (server 0x1000d8a8).
void obj_FreeDataQ414(LTObjectQ46A* hObj);

void sm_RemoveObjectQ414(CServerMgrQ46A* pServerMgr, LTObjectQ46A* hObj)
{
	if (~pServerMgr->m_Unknown1a0 & 1)
	{
		if (~hObj->m_ChangeFlags & 1)
		{
			LTLink* pLink = g_ObjQueueBankQ414.Allocate();

			pLink->m_pData = hObj;
			dl_Insert(&pServerMgr->m_Link83c, pLink);

			hObj->m_ChangeFlags |= 1;

			obj_FreeDataQ414(hObj);

			hObj->m_ChangeFlags &= ~4;
		}
	}
}
#endif // retired stand-in


// ======================================================================= //
//  0x00414a50 (187 bytes) -- the client shell's record for one server
//  object id, or a new, zeroed one.
//
//  The same body as ccobj.cpp's snd_FindSentStateQ464 (0x00466550) without
//  its flag store: the key is the uint16 PARAMETER's own address (`lea
//  0x10(%esp)`, length 2) in the hash at CClientShell+0x8c, the record comes
//  from the struct bank at CClientMgr+0x1120 -- sb_AllocateCleared expanded
//  with the memset intrinsic (0x00414ab1..0x00414ac3) -- and the failure
//  path gives it back with dfree (0x00429080), not sb_Free, as the sound
//  table does.  clientshell.cpp's Term walks this same +0x8c hash and frees
//  its records onto +0x1120.  Callers 0x004798e9 / 0x00479d84.  (Q414
//  stand-ins, names ours.)
// ======================================================================= //

#include "clientmgrlayout.h"

class CClientShellObjMapQ414
{
public:
	uint8  m_pad_00[0x8c];
	void*  m_hObjHash;                                       // 0x08c

	void*  GetObjRecord(uint16 nID);                         // 0x00414a50
};

void* dhash_FindElementQ414(void* hTable, void* pKey, uint32 nLen);   // 0x0042cf70
void* dhash_AddElementQ414(void* hTable, void* pKey, uint32 nLen);    // 0x0042ce30
void* dhash_GetDataQ414(void* hElement);                              // 0x0042d080
void  dhash_SetDataQ414(void* hElement, void* pData);                 // 0x0042d090
void  dfreeQ414(void* p);                                             // 0x00429080

inline void* sb_AllocateClearedQ414(StructBankQ414* pBank)
{
	void* pStruct = pBank->m_pFreeList;

	if (!pStruct)
	{
		sb_GrowQ414(pBank, pBank->m_CacheSize);

		pStruct = pBank->m_pFreeList;
		if (!pStruct)
			return LTNULL;
	}

	pBank->m_pFreeList = *(void**)pStruct;

	memset(pStruct, 0, pBank->m_StructSize);

	return pStruct;
}

void* CClientShellObjMapQ414::GetObjRecord(uint16 nID)
{
	void* hElement;
	void* pRec;

	hElement = dhash_FindElementQ414(m_hObjHash, &nID, sizeof(nID));

	if (hElement)
	{
		pRec = dhash_GetDataQ414(hElement);

		if (pRec)
			return pRec;
	}

	pRec = sb_AllocateClearedQ414((StructBankQ414*)g_pClientMgr->m_ObjectRecBank);

	if (!pRec)
		return LTNULL;

	hElement = dhash_AddElementQ414(m_hObjHash, &nID, sizeof(nID));

	if (!hElement)
	{
		dfreeQ414(pRec);
		return LTNULL;
	}

	dhash_SetDataQ414(hElement, pRec);

	return pRec;
}
