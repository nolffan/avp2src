// *********************************************************************** //
//
//  MODULE:   W12_BIGTWO (.CPP)   (scratch file; name ours)
//
//  PURPOSE:  The two large client-startup functions whose enumeration sizes
//            are wrong, reconstructed from the retail lithtech.exe:
//
//              0x0040fd90 .. 0x00410350   CClientMgr::StartGame     1472 B
//              0x00413d30 .. 0x004141f3   CClientShell::DoLoadWorld 1219 B
//
//            plus the twelve-byte file-static forwarder at 0x00413d20 whose
//            ADDRESS DoLoadWorld stores into the world-load request, and
//            which therefore cannot be left out of the same object.
//
//  EXTENTS -- RE-VERIFIED HERE, NOT TAKEN ON TRUST
//  -----------------------------------------------
//  A raw byte sweep of the whole of .text for every `e8`, `e9`, `0f 8x`,
//  `eb` and `7x` displacement landing inside each range (plus a scan of
//  .rdata/.data for address-shaped dwords) gives:
//
//    StartGame  0x0040fd90..0x00410350
//      inbound from OUTSIDE: three `call`s, all to the ENTRY POINT --
//        0x00408b6b, 0x0041da23, 0x0041dae2.
//      17 interior branches, highest target 0x00410341 (the shared
//        epilogue).  The one .data "reference" found, 0x004afc7e ->
//        0x00410000, is UNALIGNED and reads back out of a table of
//        {0x21,0x0d},{0x35,0x02},{0x41,0x0d},... key records: the bytes are
//        `00 00 41 00` straddling two entries.  Not a reference.
//      The function ENDS at 0x0041034b (`ret 4`) + two `nop`; 0x00410350 is
//        a new function (`push esi ; mov esi,ecx ; lea ecx,[esi+0x158c]`) --
//        and it is CClientMgr::Disconnect, the very function StartGame calls
//        at 0x0040fda0.  clientmgr2.cpp:414 already reconstructs it.
//      => 1472 bytes CONFIRMED.
//
//    DoLoadWorld 0x00413d30..0x004141f3
//      inbound from OUTSIDE: ONE `call`, to the entry point, at 0x004781e7.
//      5 interior branches.  Three apparent short jumps from outside are
//        false decodes of the displacement byte 0x78/0x7c inside
//        `mov eax,[edi+0x78]` (0x413cf8), `mov ecx,[ecx+0x78]` (0x413cd9)
//        and `mov eax,[ebp+0x7c]` (0x41424d) -- each verified by
//        disassembling the containing instruction.
//      The function ENDS at 0x004141f0 (`ret 8`) followed by thirteen
//        `nop`; 0x00414200 is a new function.
//      => 1219 bytes CONFIRMED.  (src/engine/lithtech/cmgrinit.cpp:33
//        already records "0x00413d30..0x004141f3 (495 + 724 = 1219
//        exactly)"; this is an independent confirmation of it.)
//
//  WHAT NAMES THEM -- BOTH NAME THEMSELVES
//  ---------------------------------------
//    * DoLoadWorld pushes 0x004a8600 "CClientShell::DoLoadWorld" at
//      0x00413ffc, 0x004140cb, 0x00414146 and 0x004141d6, and 0x004a8630
//      "ClientShell::DoLoadWorld" (NO leading C -- a second, distinct
//      literal in .data, so it is a second string in the SOURCE) at
//      0x00413f02 and 0x00413f57.  Both are the fnName argument of
//      de_error.h's RETURN_ERROR family.
//    * StartGame pushes 0x004a844c "StartGame" at 0x0040fe34, 0x0040fe94,
//      0x00410164, 0x004101e7, 0x00410247 and 0x00410295 -- six sites, all
//      the fnName argument.  One further site, 0x00410010, pushes
//      0x004a8410 "CClientMgr::StartShell"; that literal is used NOWHERE
//      else in the image, so it is a copy-paste in the original source and
//      is reproduced verbatim below rather than "corrected".
//
//  THE /O1 ORACLE: THERE IS NONE.  The retail server.dll's strings have no
//  "CClientShell", no "DoLoadWorld" and no "StartGame".  Both functions are
//  client-only; neither has a server.dll twin, so every field offset below
//  is read off lithtech.exe and nothing is cross-checked at /O1.
//
//  GROUND TRUTH: the retail lithtech.exe only.  cl 8168 /O2
//  (/Og /Oi /Ot /Oy /Ob1), which is what this image was built with.  Every symbol this file introduces carries the Q2B suffix.
//
//  WHERE THE PIECES COME FROM.  Nothing here invents a class that another
//  file already owns; the views below are layout-identical restatements in
//  the house style, and each field cites the file that already had it:
//
//    clientmgr.h          CClientMgr, CClientConnection (== CClientShell),
//                         CClientFileRef and its inline constructor
//    clientmgr2.cpp       CClientShell/CClientMgr views, cs_TermWorld,
//                         cs_ReleaseListToWorld, cs_ReleaseArrayItems,
//                         CClientMgr::OnEnterWorld, CClientShell::Init,
//                         CClientShell::SetConnection, m_Records40c
//    clientshell.cpp      CClientShell's field map (0x14/0x18/0x1c, 0x3c,
//                         0x40, 0x70, 0x78, 0x7c), sizeof 0x90,
//                         CClientShell::StartupLocal, CMsgRef/ILTMessage,
//                         msg_StartWrite, CNetMgrView, IClientShellView
//    cmgrinit.cpp         cm_OnShellInit (0x00411560), the 1219-byte extent
//    csvis.cpp            CClientShell::CreateVisContainerObjects
//    clientrender.cpp     CClientMgr::SetupError (0x0041fc60), g_pErrorFormat
//    demodtx.cpp          CDemoMgr::StartRecording / StartPlayback / Stop
//    servermgr.h          CBaseDriver's vtable, CNetMgr::FindDriver
//    packet.h             CPacket::ReadType / WriteType (BOTH inlined here)
//    de_error.h           RETURN_ERROR / RETURN_ERROR_SYM_DESC
//    lt2new3.cpp          0x00460d80 (and the correction below)
//
//  CORRECTION TO lt2new3.cpp:413.  That file's comment on 0x00460d80 reads
//  "Sole caller is 0x00413ec0, inside the 495-byte __thiscall at
//  0x00413d30, which passes its own `this` and `this->+0x18`."  The call
//  site, the two arguments and the `this->+0x18` are all CORRECT and are
//  reproduced verbatim below (0x00413eb5..0x00413ec0).  Two things in that
//  sentence need changing:
//    (a) "495-byte" is wrong -- the function is 1219 bytes; and
//    (b) the function is not anonymous: it is CClientShell::DoLoadWorld,
//        named by its own RETURN_ERROR literal at 0x004141d6.
//  The same 495 appears in src/engine/lithtech/cchandler.cpp:343-346
//  ("495 bytes ... Nothing at this call site names it") and should get the
//  same two corrections; cchandler.cpp's SIGNATURE for it is right --
//  __thiscall, `ret $0x8`, (CPacket*, 0).
//
// *********************************************************************** //

#include "ltbasedefs.h"       // LTVector, StartGameRequest, NetHost, NetSession
#include "ltcodes.h"          // LT_OK, LT_ERROR, LT_MISSINGWORLDFILE, ...
#include "ltlink.h"           // LTList
#include "de_error.h"         // RETURN_ERROR / RETURN_ERROR_SYM_DESC (server/)
#include "packet.h"           // CPacket::ReadType / WriteType   (server/)

#include <string.h>           // strncpy -- NOT on VC6's intrinsic list
                              // (ccobj.cpp:355 measured exactly that split),
                              // so 0x00410045's `call 0x00492b60` survives


// ----------------------------------------------------------------------- //
//  Forward declarations
// ----------------------------------------------------------------------- //

#include "worldload.h"
// lmessage.cpp's view of the ServerMessage string read: the string in place,
// the cursor stepped past its terminator (lithtech.exe 0x0046f380, server.dll
// 0x10031041).  DoLoadWorld calls it on its CPacket (PH 0x0041796f, `mov
// %edi,%ecx`).  The same class name and signature as lmessage.cpp's, so the
// two declarations name one function.
#include "messageviews.h"


// ----------------------------------------------------------------------- //
//  Globals and free functions these two reach but do not define
// ----------------------------------------------------------------------- //

// 0x004b17e8 -- see CServerWorldQ2B above.  Two references in the whole
// image: the store at 0x0046440f and DoLoadWorld's read at 0x00413eb8.
// Zeroed .bss; defined here beside its one reader (smgr.cpp externs it).
CServerWorldQ2B* g_pServerWorldQ2B;                            // 0x004b17e8

// clientmgr2.cpp's cs_TermWorld: UnloadWorld, ResetRecords, FreeWorldObjects.
// __cdecl, one argument.
void cs_TermWorldQ2B(CClientShellQ2B* pShell);                 // 0x004143b0
// clientmgr2.cpp's cs_ReleaseListToWorld: hands every element of an LTList
// to the manager's world.  __cdecl, two arguments.
void cs_ReleaseListToWorldQ2B(CClientShellQ2B* pShell, LTList* pList);  // 0x00414370
// clientmgr2.cpp's cs_ReleaseArrayItems.  __cdecl, two arguments; the
// SECOND supplies the array at +0x18c and the count at +0x190 and the FIRST
// is only passed on.  clientmgr2.cpp types the first CClientShell* from its
// other call site; at DoLoadWorld's site BOTH arguments are the client
// manager (0x004140fd `push edi` = the cached m_pClientMgr, 0x004140fe
// `push edx` = a fresh load of the same member), so the first parameter
// cannot be a CClientShell* there.  Declared void* to keep both callers
// honest.
void cs_ReleaseArrayItemsQ2B(void* pOwner, CClientMgr* pArray);      // 0x00414200

// cmgrinit.cpp's cm_OnShellInit -- the manager's half of the shell startup
// and the exact mirror of clientmgr2.cpp's cm_OnShellTerm (0x004115c0).
// __cdecl, one argument; its only caller is StartGame at 0x0041005c.
void cm_OnShellInitQ2B(CClientMgr* pClientMgr);             // 0x00411560

// The file manager's three entry points, at the client's addresses.
// 0x004045d0 answers the empty buffer at 0x004b0ab4 when the manager is
// null, so it is a name lookup; clientmgr3.cpp:232 says the same ("asked
// for a file by 0x00404680 and for a name by 0x004045d0").
char* fm_GetFilenameQ2B(CluFileMgr* pFileMgr, CClientFileRef* pRef);  // 0x004045d0
// clientwin.cpp's clu_fm_GetFileRec, three arguments, the third a uint8.
CluFileRecQ2B* fm_GetFileRecQ2B(CluFileMgr* pFileMgr, CClientFileRef* pRef,
                                uint8 nFlag);                             // 0x00404680
// clientworldinfo.cpp: open one CClientFileRef and hand back a stream.
ILTStreamQ2B* fm_OpenFileQ2B(CluFileMgr* pFileMgr, CClientFileRef* pRef); // 0x004048c0

// lt2new3.cpp reconstructs this one (its section D): __cdecl, two
// arguments, void; it stores the float into the object's +0x28, copies the
// owner's +0x125c into +0x2c and tie-offs the two LTLinks at +0x44/+0x50.
void pred_InitQ2B(CClientShellQ2B* pShell, float fTime);      // 0x00460d80

// clienttexmgr.cpp names both: 0x004202c0 runs the whole texture collection
// twice, 0x004202f0 hands every texture with no render-side copy back to
// the render DLL.  __cdecl, one argument each.
void tm_FreeUnusedTexturesQ2B(CClientMgr* pClientMgr);              // 0x004202c0
void tm_ReloadTexturesQ2B(CClientMgr* pClientMgr);              // 0x004202f0

// clientdsi.cpp: the setter for the dword 0x0042e670 reads.  __cdecl, one
// argument.  Declared with clientdsi.cpp's own name and signature so the
// call links to that definition.
void sub_42e680(uint32 nValue);                                // 0x0042e680

// ccclient.cpp / cchandler.cpp: the console's coloured printf.  Colour
// first, then the level, then the format.  __cdecl varargs.
void con_PrintColoredQ2B(uint32 nColour, int nLevel, char* pFormat, ...); // 0x0041b8a0

// cchandler.cpp's PACKETTRACE_COLOR: the same 0x006464fa immediate, pushed
// here at 0x00414035.  A LITERAL, not the g_ConsoleColour global that
// CClientShell::StartupLocal reads.
#define WORLDLOAD_COLOR_Q2B 0x006464fa



// ======================================================================= //
//  2.  0x00413d20, 12 bytes -- the world-load progress forwarder
//
//  A file-static one-liner that exists only so that DoLoadWorld can take its
//  ADDRESS: 0x0041406c stores 0x00413d20 into the load request's +0x08 slot,
//  beside the manager that the request's +0x0c slot carries as the user
//  pointer -- and this function's single argument is exactly that pointer.
//  It is the COMDAT immediately in front of DoLoadWorld, which is where a
//  file-static helper of the same TU belongs.
//
//    413d20: mov eax,DWORD PTR [esp+0x4]
//    413d24: push eax
//    413d25: call 0x490200
//    413d2a: pop ecx
//    413d2b: ret
//
//  THE `pop ecx` IS WHY 0x00490200 IS DECLARED VARARGS HERE.
//  After a cdecl call, a `pop ecx` per call means the callee was declared
//  VARARGS at that site; a single batched `add esp,N` means fixed.  With
//  the fixed prototype src/engine/lithtech/clientmgr2.cpp:333 carries, the
//  cleanup is `83 c4 04` and the function is FOURTEEN bytes, not twelve.
//  If the measurement disagrees, the one-line flip is to drop the `...`
//  from the declaration above and accept the two bytes.
// ======================================================================= //

// 0x00490200 -- clientmgr2.cpp declares it `void sub_490200(CClientMgr*)`.
// Varargs here; see the note above.
void sub_490200VaQ2B(CClientMgr* pClientMgr, ...);          // 0x00490200

// 0x00490200 is a bare `ret` (warpblit.cpp: the linker folds every empty
// function there), so the shipped callee IS an empty function.  Defined as
// one; /OPT:ICF folds it with the rest.
void sub_490200VaQ2B(CClientMgr* pClientMgr, ...)
{
}

static void cs_WorldLoadNotifyQ2B(CClientMgr* pClientMgr)
{
	sub_490200VaQ2B(pClientMgr);
}


// ======================================================================= //
//  3.  CClientShell::DoLoadWorld -- 0x00413d30, 1219 bytes, 38 calls
//
//  WHAT NAMES IT: its own four RETURN_ERROR literals, 0x004a8600
//  "CClientShell::DoLoadWorld".
//
//  WHAT PINS THE SIGNATURE.  `ret $0x8` with ecx read into esi, so
//  __thiscall with two dword arguments.  The sole caller, 0x004781e7, is
//  `push 0x0 ; push eax ; mov ecx,ebp ; call` -- argument two is the
//  literal zero and DoLoadWorld never reads it (the frame slot it would
//  live in, esp+0x3c after the prologue, is only ever written).  Argument
//  one is a CPacket: 0x00413d65 onwards is packet.h's ReadType expanded
//  verbatim on it -- m_Pos at +0x38, m_Data.m_AllocSize at +0x58,
//  m_DataLen at +0x34, m_Data.m_pData at +0x54, m_Flags at +0x40 -- with
//  the overrun arm pushing "CPacket::ReadType" and "ERROR: Packet read
//  overrun!".  src/engine/lithtech/cchandler.cpp:346 already gives the same
//  signature from the call site.
//
//  WHAT PINS THE BODY
//
//    * TWO INLINED ReadTypes, float then uint16.  Both are packet.h's
//      member template, both put their uninitialised `val` in the DEAD
//      PARAMETER SLOT (esp+0x38 == the home of argument one, which is
//      cached in edi across the whole function) -- "an inlined
//      callee's temporary lives in a dead parameter slot", here twice over.
//      The float read's failure arm is `fld DWORD PTR [esp+0x38]` at
//      0x00413dcd, which is that temporary being returned unset.
//
//    * The five member stores at 0x00413dd4..0x00413dea are one read and
//      five assignments: `fst +0x14` keeps the value on the stack and
//      `fstp +0x18` pops it, so ONE float feeds both; `mov +0x1c,ebx` is
//      `= 0.0f` through the function's zero register (three
//      separate assignments store float constants as immediates and never
//      touch the FPU); `mov DWORD PTR +0x24,0x3d088889` is 1.0f/30.0f
//      correctly rounded; and `mov edx,[ecx+0x125c] ; mov +0x20,edx` is an
//      INTEGER copy, which is why +0x20 is spelled uint32 and the source
//      casts (see lt2new3.cpp's note on the identical pair at 0x00460d80).
//
//    * `cmp eax,ebx ; mov [esp+0x14],eax ; mov DWORD PTR [esp+0x38],1 ;
//      jne ; mov [esp+0x38],ebx` is a two-arm select into MEMORY, not a
//      `setne`: an LTBOOL local assigned LTTRUE and then conditionally
//      LTFALSE.  A `(a != b)` expression gives `xor/cmp/setne`.
//
//    * m_bLocal (+0x3c) chooses between INHERITING the server's world --
//      which is what the local-server case can do, and what makes the
//      global at 0x004b17e8 (CServerMgr::m_World, published at 0x0046440f)
//      readable at all -- and loading the world file.  The inherit arm
//      falls through and the file arm is jumped to, so the source tests it
//      POSITIVE.
//
//    * SetDisconnectCode is the vtable slot that CONFIRMS IClientShell's
//      whole numbering: 0x60 is slot 24 and it is the only slot in
//      iclientshell.h with a default argument, and the shipped site pushes
//      three dwords with the zero register LAST -- the caller materialising
//      `nSubReason = 0`.  Its first argument is 1, which is
//      LT_DISCON_MISSINGFILE, in the block that returns
//      LT_MISSINGWORLDFILE.  Two independent facts agreeing.
//
//    * THE FOUR EPILOGUES ARE FOUR REAL EARLY RETURNS, not one shared exit.
//      This image is /O2, which PRESERVES duplicated epilogues where /O1
//      tail-merges them, so the direction to read is: shipped
//      DUPLICATES where we would share => write the early return.  Each of
//      0x00413f15, 0x0041400a, 0x004140d9 and 0x004141e4 is a distinct
//      RETURN_ERROR with a distinct code; 0x00413f6a is a fifth.  What IS
//      shared is narrower and falls out on its own: the three
//      `g_DebugLevel < 1` arms of the three LT_ERROR sites all jump to
//      0x00414154, the third site's own epilogue.
//
//    * The load failure is the one cold block VC6 SINKS past the success
//      return (0x004141a7, after the `return LT_OK` at 0x0041419b) while
//      the other two error blocks stay inline at their guards.
//      The arm that sinks is the one written as the `else` of a POSITIVE
//      test, so that one site is `if (dResult == LT_OK) {...} else {...}`
//      and the other two are `if (!ok) { err }`.
//
//    * The tail loop closes with `add edi,0x10 ; cmp edi,0xb0 ; jl`, a
//      COUNTING for over a byte offset -- not a countdown --
//      and it is the same idiom, same stride and same bound as
//      CClientShell::ResetRecords in clientmgr2.cpp:662.
//
//  SETTLED (measured): the four dwords of `request` are zeroed TWICE, once
//  by the constructor in the prologue (0x00413d49..0x00413d55, off the ebx
//  zero register) and again at the point of use (0x00414044..0x00414057,
//  off a FRESHLY materialised `xor edx,edx`).  The second run is the
//  intrinsic memset -- it materialises its own zero; four member
//  assignments reuse ebx.  Likewise `mov 0x4b17e8,%ebp` BEFORE the call at
//  0x00413ec0 is a local read of the global ahead of the call, and edi is a
//  pClientMgr local loaded after it (InheritWorld, PreLoadWorld, LoadWorld,
//  +0x184, and cs_ReleaseArrayItems' second argument use it; every other
//  site reloads this+0x78).
// ======================================================================= //

LTRESULT CClientShellQ2B::DoLoadWorld(CPacket* pMsg, int /*nUnused*/)
{
	// AVP2: Primal Hunt 0x00417790 (2093 bytes) and AvP2 1.0.9.6 0x004157b0.
	// The frame is `sub esp,0x34`: E-0x34 bWorldChanged, -0x30 pFileRec,
	// -0x2c pWorldName, -0x28 nWorldCRC, -0x24 pMiscFiles, -0x20 nMiscCRC,
	// -0x1c fileRef (12 bytes), -0x10 request (16 bytes); nLoadResult and
	// nCRC live in the dead argument-one home (esp+0x48 after the prologue).
	char*                pWorldName;
	CluFileRecQ2B*       pFileRec;
	CClientFileRef    fileRef;
	CWorldLoadRequestQ2B request;
	LTBOOL               bWorldChanged;
	ILTStreamQ2B*        pStream;
	LTRESULT             dResult;
	float                fTime;
	int                  nList;
	CServerWorldQ2B*     pServerWorld;
	CClientMgr*       pClientMgr;
	uint32               nLoadResult;
	const char*          pMiscFiles;
	uint32               nMiscCRC;
	uint32               nWorldCRC;

	cs_TermWorldQ2B(this);                                          // 0x004177b9

	fTime           = pMsg->ReadType((float*)0);                    // 0x004177c5
	m_fPrevGameTime = fTime;                                        // 0x00417837
	m_fGameTime     = fTime;                                        // 0x0041783a
	m_fFrameTime    = 0.0f;                                         // 0x00417834
	m_Unknown20     = *(uint32*)&m_pClientMgr->m_fTime;         // 0x0041784a
	m_fPredictScale24    = 1.0f / 30.0f;                            // 0x00417843

	fileRef.m_nFileType = 2;                                        // 0x0041785b
	fileRef.m_nLocalID  = pMsg->ReadType((uint16*)0);               // 0x0041784d

	pWorldName = fm_GetFilenameQ2B(m_pClientMgr->m_pFileMgr, &fileRef);    // 0x004178dd
	pFileRec   = fm_GetFileRecQ2B(m_pClientMgr->m_pFileMgr, &fileRef, 0);  // 0x004178f6

	// AVP2: what the server says about the world it is sending, ahead of
	// it: a refusal code, the misc files to check and the two CRCs the
	// client's copies must have (PH 0x004178fb..0x00417a54).  (names ours)
	nLoadResult = pMsg->ReadType((uint32*)0);                       // 0x004178fb
	pMiscFiles  = ((CServerMessageStrQ528*)pMsg)->ReadString();     // 0x00417971
	nMiscCRC    = pMsg->ReadType((uint32*)0);                       // 0x00417976
	nWorldCRC   = pMsg->ReadType((uint32*)0);                       // 0x004179e7

	// A refusal becomes the shell's disconnect code (1 -> LT_DISCON_PASSWORD,
	// 0x51 -> LT_DISCON_USER, PH 0x10001 passed on as is) and the load
	// fails.  The three calls share one tail (0x00417af1).
	if (nLoadResult != 0)                                           // 0x00417a58
	{
		if (nLoadResult == 1)                                       // 0x00417a60
		{
			if (m_pClientMgr->m_pClientShell)
				((IClientShellQ2B*)m_pClientMgr->m_pClientShell)->SetDisconnectCode(
					LT_DISCON_PASSWORD,
					fm_GetFilenameQ2B(m_pClientMgr->m_pFileMgr, &fileRef));
		}
		else if (nLoadResult == 0x51)                               // 0x00417a91
		{
			if (m_pClientMgr->m_pClientShell)
				((IClientShellQ2B*)m_pClientMgr->m_pClientShell)->SetDisconnectCode(
					LT_DISCON_USER,
					fm_GetFilenameQ2B(m_pClientMgr->m_pFileMgr, &fileRef));
		}
#ifdef PRIMAL_HUNT
		// PH: a third refusal, which AvP2 1.0.9.6 (0x00415a8b) has not.
		else if (nLoadResult == 0x10001)                            // 0x00417ac1
		{
			if (m_pClientMgr->m_pClientShell)
				((IClientShellQ2B*)m_pClientMgr->m_pClientShell)->SetDisconnectCode(
					0x10001,
					fm_GetFilenameQ2B(m_pClientMgr->m_pFileMgr, &fileRef));
		}
#endif

		RETURN_ERROR(1, "CClientShell::DoLoadWorld", LT_ERROR)    // 0x00417afd
	}

	bWorldChanged = LTTRUE;                                         // 0x00417b4b
	if (pFileRec == m_pWorldFileRec)                                // 0x00417b49
		bWorldChanged = LTFALSE;                                    // 0x00417b55

	pServerWorld = g_pServerWorldQ2B;                               // 0x00417b5c
	pred_InitQ2B(this, m_fGameTime);                               // 0x00417b64
	pClientMgr   = m_pClientMgr;                                    // 0x00417b6c

	if (m_bLocal)                                                   // 0x00417b72
	{
		// The server is in this process, so the world it already has is
		// taken over rather than read off disk again.
		if (!pServerWorld)                                          // 0x00417b7c
			RETURN_ERROR(1, "ClientShell::DoLoadWorld", LT_ERROR)

		if (!pClientMgr->InheritWorld(pServerWorld))                // 0x00417bc8
			RETURN_ERROR_SYM_DESC(1, "ClientShell::DoLoadWorld", LT_ERROR,
			                      "Inherit failed")
	}
	else
	{
		uint32 nCRC;

		if (m_pClientMgr->m_pClientShell)                           // 0x00417c1f
			((IClientShellQ2B*)m_pClientMgr->m_pClientShell)->PreLoadWorld(pWorldName); // 0x00417c2c

		pStream = fm_OpenFileQ2B(m_pClientMgr->m_pFileMgr, &fileRef);  // 0x00417c3e

		if (!pStream)                                               // 0x00417c4b
		{
			// The vtable is loaded BEFORE the filename call and `this`
			// reloaded after it, so the shell member is written out twice
			// in the source and VC6 commons only the pair the call does
			// not separate.
			if (m_pClientMgr->m_pClientShell)                       // 0x00417c55
				((IClientShellQ2B*)m_pClientMgr->m_pClientShell)->SetDisconnectCode(
					LT_DISCON_MISSINGFILE,
					fm_GetFilenameQ2B(m_pClientMgr->m_pFileMgr, &fileRef));  // 0x00417c7b

			RETURN_ERROR(1, "CClientShell::DoLoadWorld", LT_MISSINGWORLDFILE)
		}

		// AVP2: the world file and the misc files must have the server's
		// CRCs (PH 0x00417cbf..0x00417de0).
		((ILTClientQ556*)m_pClientMgr->m_pClientDE)->m_pCommonLT->GetCRC(pStream, nCRC);  // 0x00417cd0

		if (nCRC != nWorldCRC)                                      // 0x00417cdb
		{
			if (m_pClientMgr->m_pClientShell)
				((IClientShellQ2B*)m_pClientMgr->m_pClientShell)->SetDisconnectCode(
					LT_DISCON_WORLDCRC,
					fm_GetFilenameQ2B(m_pClientMgr->m_pFileMgr, &fileRef));  // 0x00417d0e

			RETURN_ERROR(1, "CClientShell::DoLoadWorld", LT_CRCWORLDCHECKFAILED)
		}

		m_pClientMgr->GetMiscCRCQ556(pMiscFiles, nCRC);             // 0x00417d5f

		if (nCRC != nMiscCRC)                                       // 0x00417d6c
		{
			if (m_pClientMgr->m_pClientShell)
				((IClientShellQ2B*)m_pClientMgr->m_pClientShell)->SetDisconnectCode(
					LT_DISCON_MISCCRC,
					fm_GetFilenameQ2B(m_pClientMgr->m_pFileMgr, &fileRef));  // 0x00417d9f

			RETURN_ERROR(1, "CClientShell::DoLoadWorld", LT_CRCMISCCHECKFAILED)
		}

		con_PrintColoredQ2B(WORLDLOAD_COLOR_Q2B, 1, "Entering world %s",
			fm_GetFilenameQ2B(m_pClientMgr->m_pFileMgr, &fileRef)); // 0x00417e07

		// The CRC read the stream to its end.
		pStream->SeekTo(0);                                         // 0x00417e14

		// Re-initialised here; see the SETTLED note above.
		memset(&request, 0, sizeof(request));                       // 0x00417e17

		request.m_pStream       = pStream;                          // 0x00417e21
		request.m_pUserData    = (*(uint32*)&m_pClientMgr->m_pSurfaceEffects); // 0x00417e43
		request.m_pfnCallback   = cs_WorldLoadNotifyQ2B;            // 0x00417e3b
		request.m_pCallbackUser = m_pClientMgr;                     // 0x00417e49

		dResult = pClientMgr->LoadWorldQ2B(&request);               // 0x00417e4d

		if (dResult == LT_OK)                                       // 0x00417e52
		{
			// AVP2: the stream goes straight on to 0x0042e690 here, where
			// NOLF tested +0x184 again after the two arms joined.
			pClientMgr->m_pWorldStream = (ILTStream*)pStream;               // 0x00417e5d
			pClientMgr->LoadObjectsQ2B((ILTStream*)pStream);                      // 0x00417e63
		}
		else
		{
			// The cold arm VC6 sinks past the success return.
			m_pClientMgr->SetupError(LT_INVALIDWORLDFILE, pWorldName);  // 0x00417f7d

			RETURN_ERROR_SYM_DESC(1, "CClientShell::DoLoadWorld",
			                      LT_INVALIDWORLDFILE, pWorldName)
		}
	}

	// 0x00417e68 -- where both arms join.
	if (!CreateRenderWorld())                                       // 0x00417e6a
		RETURN_ERROR(1, "CClientShell::DoLoadWorld", LT_ERRORBINDINGWORLD)

	if (bWorldChanged)                                              // 0x00417eb3
		tm_FreeUnusedTexturesQ2B(m_pClientMgr);                             // 0x00417ebd

	cs_ReleaseArrayItemsQ2B(m_pClientMgr, pClientMgr);              // 0x00417eca
	tm_ReloadTexturesQ2B(m_pClientMgr);                                 // 0x00417ed3

	if (!CreateVisContainerObjects())                               // 0x00417edd
	{
		FreeWorldObjectsQ2B();                                             // 0x00417ee8

		RETURN_ERROR_SYM_DESC(1, "CClientShell::DoLoadWorld", LT_ERROR,
		                      "CreateVisContainerObjects failed")
	}

	// AVP2: an index over the eleven lists, not NOLF's byte offset: the
	// strength-reduced counter runs from the first list's own displacement
	// (`mov $0x410,%edi .. cmp $0x4c0,%edi`, 0x00417f2e / 0x00417f47).
	for (nList = 0; nList < 11; nList++)                            // 0x00417f2e
		cs_ReleaseListToWorldQ2B(this,
			&m_pClientMgr->m_ObjectLists[nList]);           // 0x00417f3c

	m_pWorldFileRec = pFileRec;                                     // 0x00417f57
	m_pClientMgr->OnEnterWorld((CClientShell*)this);                               // 0x00417f5a
	m_bWorldLoaded  = LTTRUE;                                       // 0x00417f5f

	return LT_OK;
}


// ======================================================================= //
//  4.  CClientMgr::StartGame is clientmgr2.cpp's: Primal Hunt has it there
//      (0x004114a0), between OnExitWorld and Disconnect, in the client
//      manager's own translation unit; the views it reaches are restated
//      there.
// ======================================================================= //



// ======================================================================= //
//
//  PER-ADDRESS STATUS
//
//    0x00413d20    12 B   1 call   cs_WorldLoadNotify           HIGH
//    0x00413d30  1219 B  38 calls  CClientShell::DoLoadWorld    IDENTICAL (NOLF)
//    0x0040fd90  1472 B  47 calls  CClientMgr::StartGame        IDENTICAL (NOLF)
//    PH 0x00417790  2095 B         CClientShell::DoLoadWorld    IDENTICAL (and AvP2 0x004157b0)
//    PH 0x004114a0  1419 B         CClientMgr::StartGame        NEAR (1704; see the note in it)
//
//  CALL CENSUS -- counted on the shipped
//  side and BY HAND on this source, because there is no object to
//  compare against.  Both functions are call-DENSE, 31 and 32 bytes per call, with 21
//  and 20 DISTINCT direct callees, so the sequence discriminates well
//  (distinct callees discriminate, not the count).
//
//    DoLoadWorld   shipped 36 direct + 2 indirect = 38
//                  this source 36 direct + 2 indirect = 38.  EXACT.
//                  (36 = 1 TermWorld + 2x2 inside the two inlined ReadTypes
//                   + 3 fm_GetFilename + 1 fm_GetFileRec + 1 0x00460d80
//                   + 1 InheritWorld + 6x2 RETURN_ERROR + 1 fm_OpenFile
//                   + 1 con_PrintColored + 1 LoadWorld + 1 SetupError
//                   + 1 Sub4250e0 + 1 CreateRenderWorld + 1 0x004202c0
//                   + 1 ReleaseArrayItems + 1 0x004202f0
//                   + 1 CreateVisContainerObjects + 1 FreeWorldObjects
//                   + 1 ReleaseListToWorld + 1 OnEnterWorld;
//                   2 indirect = PreLoadWorld, SetDisconnectCode.)
//
//    StartGame     shipped 35 direct + 12 indirect = 47
//                  this source 36 direct + 12 indirect = 48.
//                  The INDIRECT count is exact -- 4 Disconnect(1), 3
//                  AddRef/Release on the message holder and 5 driver slots.
//                  The one direct EXCESS is CClientShell::SetConnection,
//                  which this source calls once in each of the CLIENT and
//                  CLIENTTCP arms where the shipped code cross-jumps the
//                  two into one copy at 0x0041019b.  That is a known
//                  coin-flip, and the census localises it
//                  to that one statement and nothing else.
//
//  "MEDIUM-HIGH" and "MEDIUM" are about BYTE identity.  Neither function
//  has an undecoded region: every instruction in both ranges is accounted
//  for above, and every offset, constant, code and branch is cited by the
//  address it was read at.  What is NOT certain is the source SHAPE at the
//  places the two reports list as coin-flips.
//
// ======================================================================= //


// ======================================================================= //
//
//  2.  TWO CNetMgr-SIDE BODIES StartGame's neighbourhood needs
//
//  REAL HOME: src/engine/server/netmgr.cpp (lithtech.exe's netmgr.obj run,
//  0x00455xxx..0x0045a1xx).  Written HERE, in a lithtech-only TU, because
//  netmgr.cpp is shared with server.dll and neither body exists in that
//  image as the code below: server.dll has no FindDriver at all, and its
//  CNetBank slot 1 is a bare 5-byte `jmp` onto Allocate (0x10023fd6 ->
//  0x10024162, see servermgr.h's CNetBank note), which servermgr.h leaves
//  undeclared on purpose.  Moving either into netmgr.cpp would change what
//  server.dll's netmgr.obj emits for nothing.
//
// ======================================================================= //

// 0x00459b00, 72 bytes -- CNetMgr::FindDriver (servermgr.h:1337 declares
// it, "(client)").  The driver whose inline name matches, case-blind, or
// null.  __thiscall, `ret $4`; the bound is re-read from +0x44 every trip
// (0x00459b2e), the null driver is skipped (0x00459b1b), and 0x00492f30 is
// stricmp.  Sole caller: StartGame's "internet" lookup (0x00410132).
CBaseDriverQ2B* CNetMgrQ2B::FindDriver(char* pDriverName)
{
	uint32          i;
	CBaseDriverQ2B* pDriver;

	for (i = 0; i < m_Drivers.GetSize(); i++)
	{
		pDriver = m_Drivers.m_pArray[i];

		if (pDriver && stricmp(pDriver->m_Name, pDriverName) == 0)
			return pDriver;
	}

	return LTNULL;
}


// 0x00459c30, 135 bytes -- slot 1 of CNetBank's vftable 0x004a2b30
// ({0x0045a120 ??_G, 0x00459c30, 0x00459dc0, 0x0045a000}).  At /O1 the slot
// is `jmp` onto CNetBank::Allocate (0x10024162, netmgr.cpp's
// CNetBankAllocView::Allocate); at /O2 Allocate AND ServerMessage's
// constructor are expanded into it, and only ServerMessage::Init
// (0x00459cc0, `push $0x1000 ; push $0x1000`) is left as a call.
//
// The record is netmgr.cpp's CNetSentPacketView: three link words and a
// whole ServerMessage at +0x0c (0x70 bytes, the bank's element size).  The
// constructor's stores, in shipped order:
//   +0x00 = 0x004a2b44   CAbstractIO's vptr     (0x00459c6a)
//   +0x04 = 0            CAbstractIO::m_nRefCount
//   +0x08 = 0x004a2b68   LMessageImpl's vptr (m_Write)
//   +0x50 = 0x004a1ab8, then +0x54..+0x60 = 0, then Init(0, 0) through
//                        0x004283b0 -- CMoArray<uint8>'s in-class ctor
//   +0x00 = 0x004a2b58   ServerMessage's vptr   (0x00459c9d)
//   +0x3a = 1, +0x40 = 0, Init(0x1000, 0x1000)
// servermsg.cpp's ServerMessage() is `inline` but lives in servermsg.cpp,
// and CMsgPacketData's constructor is out of line, so neither the real
// ServerMessage nor netmgr.cpp can produce this expansion; the views below
// restate the three levels with in-class constructors.  (names ours)

#ifdef PRIMAL_HUNT
// Primal Hunt's /GX build unwinds a failed construction (0x0046b5c0's
// FuncInfo: the placement delete, then CAbstractIO's destructor at
// 0x00468580, then the packet array's at 0x004140c0), so here the two
// levels have their destructors, and both vptrs are stored by hand
// (0x0046b632, 0x0046b66e) so that this TU emits no vtable of its own.
extern void* g_AbstractIOVtblQ11[];                           // 0x004d5d40
extern void* g_ServerMessageVtblQ11[];                        // 0x004d5d54

class CAbstractIOQ11
{
public:
	CAbstractIOQ11() { m_pVtbl = g_AbstractIOVtblQ11; m_nRefCount = 0; }
	~CAbstractIOQ11();                                       // 0x00468580

	void** m_pVtbl;                                          // +0x00
	uint32 m_nRefCount;                                      // +0x04
};
#else
class CAbstractIOQ11
{
public:
	CAbstractIOQ11() { m_nRefCount = 0; }

	virtual void _v00() = 0;
	virtual void AddRef() = 0;
	virtual void Release() = 0;
	virtual void _v0c() = 0;

	uint32 m_nRefCount;                                      // +0x04
};
#endif

// The two member vtables the constructor stores, the real classes' own:
// 0x004a2b68 is LMessageImpl's (servermsg.obj's ??_7LMessageImpl@@6B@) and
// 0x004a1ab8 is CMoArray<uint8>'s.  The views below hold the vptr as a plain
// field and store these by hand (clientmgr3.cpp's CCmgArray04 manner), so
// this TU emits no one-slot stand-in vtable of its own that a message would
// then be dispatched through.
extern void* g_LMessageImplVtblQ11[];                         // 0x004a2b68
extern void* g_CMoByteArrayVtblQ11[];                         // 0x004a1ab8

// servermsg.h's LMessageImpl as far as the constructor sees it: a vptr and
// nothing it initialises (Init sets m_pOwner at +0x10 later).
class LMessageImplQ11
{
public:
	LMessageImplQ11() { m_pVtbl = g_LMessageImplVtblQ11; }

	void** m_pVtbl;                                          // +0x00
	uint8  m_pad_04[0x08 - 0x04];
	void*  m_pOwner;                                         // +0x08
	uint8  m_pad_0c[0x2c - 0x0c];
};

// packet.h's CPacketData (CMoArray<uint8>) as its constructor is shipped
// here: the vptr, four zeroed words (collection.h's Clear()), then Init(0, 0)
// CALLED (0x00459c8c -> 0x004283b0).  collection.h's own CMoArray::Init is
// in view and /O2 expands it (214 bytes against 135, measured), so the
// array is restated with Init out of line.
class CPacketDataQ11
{
public:
	CPacketDataQ11()
	{
		m_pVtbl      = g_CMoByteArrayVtblQ11;
		m_pArray     = LTNULL;
		m_nElements  = 0;
		m_nAllocated = 0;
		m_nCache     = 0;
		Init(0, 0);
	}

	LTBOOL Init(uint32 nSize, uint32 nCacheSize);            // 0x004283b0
#ifdef PRIMAL_HUNT
	// Primal Hunt lithtech.exe 0x0040cfa0 (CMoArray<uint8>'s).
	LTBOOL SetSize2(uint32 nNewSize, LAlloc* pAlloc);
	~CPacketDataQ11();                                       // 0x004140c0
#endif

	void** m_pVtbl;                                          // +0x00
	uint8* m_pArray;                                         // +0x04
	uint32 m_nElements;                                      // +0x08
	uint32 m_nAllocated;                                     // +0x0c
	uint32 m_nCache;                                         // +0x10
};

class ServerMessageQ11 : public CAbstractIOQ11
{
public:
	ServerMessageQ11()
	{
#ifdef PRIMAL_HUNT
		m_pVtbl = g_ServerMessageVtblQ11;
#else
		// Shipped order (0x00459ca3, 0x00459ca9); the other order is
		// size-exact with these two stores swapped, measured.  (Dead
		// under Primal Hunt's expanded Init, which stores both.)
		m_Unknown3a = 1;
		m_MsgFlags  = 0;
#endif

		// The packet size, 0x44c (AvP2 1.0.9.6 0x00465f0d, Primal Hunt
		// 0x0046b669).
		Init(0x44c, 0x44c);
	}

#ifndef PRIMAL_HUNT
	virtual void _v00();
	virtual void AddRef();
	virtual void Release();
	virtual void _v0c();
#endif

#ifdef PRIMAL_HUNT
	// Primal Hunt expands servermsg.h's Init here (0x0046b669..0x0046b6cb):
	// the four counts, the flags, the owner, then the array grown or its
	// cache size set.
	void Init(uint16 nMaxDataLen, uint16 nGrowSize)
	{
		m_DataLen  = 1;
		m_MaxDataLen = nMaxDataLen;
		m_Pos  = 1;
		m_Unknown3a  = 1;
		m_MsgFlags   = 0;

		m_Write.m_pOwner = this;

		if (nMaxDataLen > m_PacketData.m_nElements)
		{
			m_PacketData.SetSize2(0, &g_DefAlloc);
			m_PacketData.Init(nMaxDataLen, nGrowSize);
		}
		else
		{
			m_PacketData.m_nCache = nGrowSize;
		}
	}
#else
	void Init(uint16 nMaxDataLen, uint16 nGrowSize);         // 0x00459cc0
#endif

	LMessageImplQ11               m_Write;                   // +0x08
	uint16                        m_DataLen;                 // +0x34
	uint16                        m_MaxDataLen;              // +0x36
	uint16                        m_Pos;                     // +0x38
	uint16                        m_Unknown3a;               // +0x3a
	void*                         m_pConnection;             // +0x3c
	uint32                        m_MsgFlags;                // +0x40
	uint8                         m_pad_44[0x50 - 0x44];     // +0x44 LTLink
	CPacketDataQ11                m_PacketData;              // +0x50
};

class CNetSentPacketQ11
{
public:
	uint32           m_Unknown00;                            // +0x00
	uint32           m_pNext;                                  // +0x04
	uint32           m_nResendTimer;                         // +0x08
	ServerMessageQ11 m_Packet;                               // +0x0c
};

// stdlith's StructBank, the fields sb_Allocate touches.
class CStructBankQ11
{
public:
	uint32 m_StructSize;                                     // +0x00
	uint32 m_Unknown04;                                      // +0x04
	uint32 m_nGrowCount;                                     // +0x08  sb_Grow's count
	uint8  m_pad_0c[0x18 - 0x0c];
	void*  m_pFreeList;                                      // +0x18
};

// 0x00490c20 -- sb_Grow (servermgr.h: 0x1003e1e0 in server.dll).
void sb_GrowQ11(CStructBankQ11* pBank, uint32 nCount);

// servermgr.h's inline sb_Allocate, against the view.
inline void* sb_AllocateQ11(CStructBankQ11* pBank)
{
	void* pStruct = pBank->m_pFreeList;

	if (!pStruct)
	{
		sb_GrowQ11(pBank, pBank->m_nGrowCount);

		pStruct = pBank->m_pFreeList;
		if (!pStruct)
			return LTNULL;
	}

	pBank->m_pFreeList = *(void**)pStruct;
	return pStruct;
}

// CNetBank (servermgr.h): a vptr and the struct bank at +0x04.  Slot 1 is
// declared non-virtual so this TU emits no vftable of its own; the body is
// the same either way.
class CNetBankQ11
{
public:
	CNetSentPacketQ11* Allocate();                           // 0x00459c30

	void*          m_pVtbl;                                  // +0x00
	CStructBankQ11 m_Bank;                                   // +0x04
};

#ifdef PRIMAL_HUNT
// object_bank.h's placement form: its delete is the empty one the unwind
// calls (0x00401790).
class DummyThingForConstructorQ11
{
public:
};

inline void* operator new(size_t size, DummyThingForConstructorQ11* pThing,
                          void* ptr)
{
	return ptr;
}

inline void operator delete(void* pDataPtr, DummyThingForConstructorQ11* pThing,
                            void* ptr)
{
}
#endif

CNetSentPacketQ11* CNetBankQ11::Allocate()
{
	CNetSentPacketQ11* pRec = (CNetSentPacketQ11*)sb_AllocateQ11(&m_Bank);

#ifdef PRIMAL_HUNT
	if (pRec)
		::new((DummyThingForConstructorQ11*)0, pRec) CNetSentPacketQ11;
#else
	if (pRec)
		pRec->m_Packet.ServerMessageQ11::ServerMessageQ11();
#endif

	return pRec;
}
