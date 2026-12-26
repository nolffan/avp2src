// World loading on the client.

#ifndef __WORLDLOAD_H__
#define __WORLDLOAD_H__

class CClientMgr;
class CClientShellQ2B;


// ======================================================================= //
//  1.  THE VIEWS
// ======================================================================= //

// clientmgr.h's CClientFileRef, restated so this file does not have to pull
// that whole header in.  Twelve bytes and the constructor zeroes three
// fields -- dword, dword, WORD -- which is exactly the shape of DoLoadWorld's
// first three prologue stores (0x00413d3c dword, 0x00413d40 dword,
// 0x00413d44 `mov WORD PTR [esp+0x24],bx`).
#include "clientfileref.h"

// The opaque file-manager record 0x00404680 hands back.  DoLoadWorld only
// ever compares it with CClientShell+0x70 and stores it there, so nothing
// about its contents is known.  clientwin.cpp calls the type CluFileRec.
class CluFileRecQ2B;
// The stream 0x004048c0 hands back (clientworldinfo.cpp: "open one
// CClientFileRef and hand back a stream, or LTNULL").  iltstream.h's
// ILTStream, with the slot DoLoadWorld calls: SeekTo, slot 5 (PH
// 0x00417e14 `call *0x14(%edx)` with one zero argument, after the virtual
// destructor, Release, Read, ReadString and ErrorStatus).
class ILTStreamQ2B
{
public:
	virtual void     _p00()=0; virtual void _p04()=0; virtual void _p08()=0;
	virtual void     _p0c()=0; virtual void _p10()=0;
	virtual LTRESULT SeekTo(uint32 nOffset)=0;                           // 0x14
};
// AVP2: iltcommon.h's ILTCommon, as far as GetCRC, slot 15 (0x3c): the
// virtual destructor, then SetObjectFilenames .. CreateMessage.  PH
// 0x00417cd0 `call *0x3c(%edx)` with (stream, &result).
class ILTCommonQ556
{
public:
	virtual void _p00()=0; virtual void _p04()=0; virtual void _p08()=0;
	virtual void _p0c()=0; virtual void _p10()=0; virtual void _p14()=0;
	virtual void _p18()=0; virtual void _p1c()=0; virtual void _p20()=0;
	virtual void _p24()=0; virtual void _p28()=0; virtual void _p2c()=0;
	virtual void _p30()=0; virtual void _p34()=0; virtual void _p38()=0;
	virtual LTRESULT GetCRC(ILTStreamQ2B* pStream, uint32& dwResult)=0; // 0x3c
};
// The client interface CClientMgr+0x4c4 points to: iltcsbase.h's
// ILTCSBase puts the embedded ILTMath (one vptr) at +0x04 and m_pCommonLT
// after it, at +0x08 (PH 0x00417ccb `mov 0x8(%ecx),%ecx`).
class ILTClientQ556
{
public:
	void*          m_pVtbl;                                              // 0x00
	void*          m_MathLT;                                             // 0x04
	ILTCommonQ556* m_pCommonLT;                                          // 0x08
};

// The file manager at CClientMgr+0x1534 (clientmgr2.cpp / clientwin.cpp).
class CluFileMgr;
// The server's world object.  The global at 0x004b17e8 is written at
// 0x0046440f as `lea ecx,[ebx+0x1a4] ; mov ds:0x4b17e8,ecx` -- CServerMgr's
// m_World (servermgr.h puts it at 0x1a4), published only when bit 1 of
// CClient+0x3c0 is set.  DoLoadWorld is its only reader.  (name ours)
class CServerWorldQ2B;
// CServerMgr, as far as StartGame reaches it: two methods and nothing else.
// clientshell.cpp already declares both on its own CServerMgrView.
class CServerMgrQ2B
{
public:
	// The decoded symbol is
	// ?DoStartWorld@CServerMgr@@QAEKPADKM@Z, so LTRESULT (char*, uint32,
	// float).  The float is what makes CClientMgr+0x125c a float here.
	LTRESULT DoStartWorld(char* pWorldName, uint32 nFlags, float fTime); // 0x004750f0
	void     GetErrorString(char* pBuf, int nMaxLen);                    // 0x00474580
};


// servermgr.h's CBaseDriver, restated with the five slots StartGame reaches.
// Slot 0x30 (HostSession) and the two field-free lobby entries are that
// header's numbering; the three unnamed ones get the names their call sites
// imply and keep their displacements in the comment.
class CBaseDriverQ2B
{
public:
	virtual ~CBaseDriverQ2B()=0;                             // 0x00
	virtual LTBOOL Init()=0;                                 // 0x04
	virtual void _p08()=0;                                   // 0x08
	virtual void _p0c()=0;                                   // 0x0c
	virtual void _p10()=0;                                   // 0x10
	virtual void _p14()=0;                                   // 0x14
	virtual void _p18()=0;                                   // 0x18
	virtual void _p1c()=0;                                   // 0x1c
	virtual void _p20()=0;                                   // 0x20
	virtual void _p24()=0;                                   // 0x24
	virtual void _p28()=0;                                   // 0x28
	virtual void _p2c()=0;                                   // 0x2c
	// servermgr.h: HostSession.  0x0040feb4 -- LTRESULT, and StartGame
	// RETURNS what it answers.
	virtual LTRESULT HostSession(NetHost* pHostInfo)=0;      // 0x30
	// 0x004102bb -- one argument, the request's m_pNetSession, LTRESULT.
	// (name ours)
	virtual LTRESULT JoinSession(NetSession* pSession)=0;    // 0x34
	virtual void _p38()=0;                                   // 0x38
	virtual void _p3c()=0;                                   // 0x3c
	virtual void _p40()=0;                                   // 0x40
	virtual void _p44()=0;                                   // 0x44
	// 0x0040fe69 -- the SG_LOBBY arm of the host path, same argument as
	// HostSession.  LTRESULT: StartGame tests it against zero and reports
	// LT_ERROR rather than passing it on.  (name ours)
	virtual LTRESULT HostLobbySession(NetHost* pHostInfo)=0; // 0x48
	// 0x00410215 -- the SG_LOBBY arm of the join path, NO arguments, and
	// the sense is INVERTED against the two above: `test eax,eax ; jne
	// <continue>`, so nonzero is success.  An LTBOOL, not an LTRESULT.
	// (name ours)
	virtual LTBOOL JoinLobbySession()=0;                     // 0x4c
	virtual void _p50()=0;                                   // 0x50
	// 0x0041018d -- one argument, the request's m_TCPAddress, LTRESULT.
	// (name ours)
	virtual LTRESULT JoinTCPSession(char* sAddress)=0;       // 0x54

	// servermgr.h's CBaseDriver: the name is INLINE at +0x04 (its
	// m_pad_04 run, which netmgr.cpp's AddDriver fills in place).
	// FindDriver (0x00459b1d) hands `lea 0x4(%esi)` to stricmp.
	char m_Name[0x44 - 0x04];                                // 0x04
};


// servermgr.h's CDriverList as far as FindDriver reaches it (name ours).
class CDriverListQ11
{
public:
	uint32 GetSize() const { return m_nElements; }

	void*            m_pVtbl;                                // +0x00
	CBaseDriverQ2B** m_pArray;                               // +0x04
	uint32           m_nElements;                            // +0x08
};


// The client's CNetMgr sub-object (CClientMgr+0x50c, 0x104 bytes).  Both
// entries are __thiscall on the sub-object, which is why every call site
// loads its ADDRESS into ecx and pushes nothing for `this`.  m_pMainDriver
// is servermgr.h's name for CNetMgr+0x100 -- 0x60c absolute, which is the
// field StartGame reads in both its STARTGAME_HOST and STARTGAME_CLIENT
// arms.
class CNetMgrQ2B
{
public:
	CBaseDriverQ2B* FindDriver(char* pDriverName);           // 0x00459b00
	// 0x00456360.  __thiscall with THREE arguments: CClientShell::
	// SendToServer (0x00413cd0) is `add ecx,0x50c ; push 0x80 ; push
	// <connid> ; push <msg> ; call` with no cleanup after, so the callee
	// cleans and `this` is the sub-object.
	void SendPacket(CPacket* pMsg, uint32 nConnID, uint32 nFlags);

	uint8           m_pad_000[0x3c];
	// servermgr.h's m_Drivers (CDriverList, a CMoArray<CBaseDriver*>) at
	// +0x3c: vptr, then m_pArray at +0x40 and m_nElements at +0x44 --
	// FindDriver's two reads (0x00459b13, 0x00459b05).  Spelled as the
	// three words rather than the template so this TU does not
	// instantiate a second CMoArray.
	CDriverListQ11  m_Drivers;                               // +0x03c
	uint8           m_pad_048[0x100 - 0x48];
	CBaseDriverQ2B* m_pMainDriver;                           // +0x100 (0x60c)
};


// The demo manager at CClientMgr+0x158c.  demodtx.cpp's CDemoMgrQ42C, with
// only the three entries this file reaches; the trailing pad is what
// clientmgr2.cpp's `m_Sub158c[0x1610 - 0x158c]` covers.
class CDemoMgrQ2B
{
public:
	LTRESULT StartRecording(char* pShellName, char* pFilename);          // 0x0042c050
	LTRESULT StartPlayback(char* pFilename, char* pShellName,
	                       uint32 nMaxBytes);                            // 0x0042c130
	void     Stop();                                                     // 0x0042c2a0

	uint8 m_pad_00[0x1610 - 0x158c];
};


// The game DLL's shell.  src/LT2/sdk/inc/iclientshell.h's declaration order with
// ~IClientShell at slot 0.  (NOLF's header, which this view was first read
// against at NOLF 0x00413fd5, had PreLoadWorld at 0x1c and a three-argument
// SetDisconnectCode at 0x60.)
class IClientShellQ2B
{
public:
	// AVP2: the AvP2 SDK's iclientshell.h order, not NOLF's: GetAuthContext
	// at slot 1 and OnPeerToPeerAuthPacket at slot 6 push PreLoadWorld to
	// slot 9 (0x24, PH 0x00417c2c) and SetDisconnectCode to slot 26 (0x68,
	// PH 0x00417c7b), where it has two arguments and no default -- the
	// shipped sites push two dwords.
	virtual void _p00()=0; virtual void _p04()=0; virtual void _p08()=0;
	virtual void _p0c()=0; virtual void _p10()=0; virtual void _p14()=0;
	virtual void _p18()=0; virtual void _p1c()=0; virtual void _p20()=0;
	virtual void PreLoadWorld(char* pWorldName)=0;                       // 0x24
	virtual void OnEnterWorld()=0;                                       // 0x28
	virtual void OnExitWorld()=0;                                        // 0x2c
	virtual void _p30()=0; virtual void _p34()=0; virtual void _p38()=0;
	virtual void _p3c()=0; virtual void _p40()=0; virtual void _p44()=0;
	virtual void _p48()=0; virtual void _p4c()=0; virtual void _p50()=0;
	virtual void _p54()=0; virtual void _p58()=0; virtual void _p5c()=0;
	virtual void _p60()=0; virtual void _p64()=0;
	virtual void SetDisconnectCode(uint32 nCode, const char* pMsg)=0;   // 0x68
};


// The refcounting half of the write message.  The object StartGame drives is
// a CPacket -- packet.h's, field for field: WriteType's expansion at
// 0x004100a3 reads m_Pos at +0x38, m_MaxDataLen at +0x36, m_DataLen at +0x34,
// m_Data.m_AllocSize at +0x58, m_Data.m_pData at +0x54 and m_Flags at +0x40,
// and its overrun arm pushes "CPacket::WriteType".  It ALSO has a vtable at
// +0x00 whose slots 1 and 2 are AddRef and Release (0x00410093 / 0x004100a0 /
// 0x0041033c), which is the first dword of packet.h's `m_pad_00[0x34]`.
//
// The two are spelled as two classes over one address rather than as a
// derivation, because deriving would put the vptr BEFORE CPacket's members
// and move every displacement four bytes.  clientshell.cpp's ILTMessageView
// takes the other route and re-spells the layout; this file keeps packet.h's
// templates instead, which is what makes the two inlined WriteTypes
// reproducible.
class IPacketRefQ2B
{
public:
	virtual void _p00()=0;
	virtual void AddRef()=0;                                             // 0x04
	virtual void Release()=0;                                            // 0x08

	// 0x0045c390, __thiscall, callee-cleaned.  The decoded symbol map
	// carries it as ?WriteData@ServerMessage@@QAEXPAXK@Z, whose K would be a
	// uint32 -- but that symbol is a bridged-callsite inference, and
	// StartGame's site loads the length with `mov ax,WORD PTR [edi+0x11f4]`
	// and pushes eax with the top half dirty, which only a uint16 parameter
	// explains ("uint16 parameters load as mov ax").  The callee
	// masks with `and eax,0xffff` at 0x0045c3af, which is the other half of
	// the same fact.
	void WriteData(void* pData, uint16 nLen);
};

// clientshell.cpp's CMsgRef: the four-byte by-value holder 0x0045c080 hands
// back through a hidden pointer argument (pushed LAST, which is why the
// shipped `push eax` at 0x00410080 sits AFTER the two 0x1000s).  The copy
// AddRefs and the destructor Releases; StartGame's
//   call 0x45c080 ; esi = [eax] ; if (esi) esi->AddRef()
//   ecx = [slot]  ; if (ecx) ecx->Release()
// is the copy into the named holder followed by the temporary going away.
class CMsgRefQ2B
{
public:
	CMsgRefQ2B(const CMsgRefQ2B& other)
	{
		m_pMsg = other.m_pMsg;

		if (m_pMsg)
			((IPacketRefQ2B*)m_pMsg)->AddRef();
	}

	~CMsgRefQ2B()
	{
		if (m_pMsg)
			((IPacketRefQ2B*)m_pMsg)->Release();
	}

	CPacket* operator->() const { return m_pMsg; }
	operator CPacket*() const   { return m_pMsg; }

	CPacket* m_pMsg;                                                     // 0x00
};

// clientshell.cpp's CMsgHold: the NAMED holder is built from the returned
// temporary's pointer (`CMsgHold cMsg(msg_StartWrite(...).m_pMsg)`), which
// is what gives the shipped AddRef-then-Release-the-temporary pair at
// 0x00410093 / 0x004100a0.  Initialising a CMsgRef from the call directly
// elides the copy and loses both.
class CMsgHoldQ2B
{
public:
	CMsgHoldQ2B(CPacket* pMsg)
	{
		m_pMsg = pMsg;

		if (m_pMsg)
			((IPacketRefQ2B*)m_pMsg)->AddRef();
	}

	~CMsgHoldQ2B()
	{
		if (m_pMsg)
			((IPacketRefQ2B*)m_pMsg)->Release();
	}

	CPacket* m_pMsg;                                                     // 0x00
};

// AVP2: Primal Hunt's StartGame (0x004114a0) declares its holder EMPTY at
// the top -- `mov %edi,0x1c(%esp)` and EH state 0 before Disconnect
// (0x004114c9) -- and assigns the returned temporary to it at the send
// (0x004118c4..0x004118ef): the pointer copied and AddRef'd, nothing
// released first, then the temporary's Release under EH state 2.  The
// release at the end tests the copy kept in %edi (0x004119f8).  (name ours)
class CMsgSlotQ556
{
public:
	CMsgSlotQ556() { m_pMsg = LTNULL; }

	~CMsgSlotQ556()
	{
		if (m_pMsg)
			((IPacketRefQ2B*)m_pMsg)->Release();
	}

	void operator=(const CMsgRefQ2B& other)
	{
		m_pMsg = other.m_pMsg;

		if (m_pMsg)
			((IPacketRefQ2B*)m_pMsg)->AddRef();
	}

	// servermsg.h's CMessageRef::Init: drop the old reference, take one on
	// the other's.
	CPacket* Init(const CMsgRefQ2B& other)
	{
		if (m_pMsg)
			((IPacketRefQ2B*)m_pMsg)->Release();

		m_pMsg = other.m_pMsg;

		if (m_pMsg)
			((IPacketRefQ2B*)m_pMsg)->AddRef();

		return m_pMsg;
	}

	CPacket* m_pMsg;                                                     // 0x00
};

// 0x0045c080 -- a fresh write message of the given size.  __cdecl, returns
// the holder by value (clientshell.cpp names it).
CMsgRefQ2B msg_StartWriteQ2B(uint32 nMaxSize, uint32 nSize);


// The sixteen-byte block CClientMgr's world loader is handed.  Every field
// is a shipped store: +0x00 the stream just opened (0x00414048), +0x04 the
// manager's dword at 0x11d8 (0x00414065), +0x08 the address of the twelve-
// byte forwarder at 0x00413d20 (0x0041406c) and +0x0c the manager itself
// (0x00414074), which is that forwarder's own argument -- so the pair is a
// callback and its user pointer.  The constructor zeroes all four: the
// shipped code stores zero to each of them before storing the real value
// (0x00414044 / 0x0041404c / 0x00414053 / 0x00414057).  (names ours)
class CWorldLoadRequestQ2B
{
public:
	CWorldLoadRequestQ2B()
	{
		m_pStream      = LTNULL;
		m_nUnknown04   = 0;
		m_pfnCallback  = LTNULL;
		m_pCallbackUser = LTNULL;
	}

	ILTStreamQ2B* m_pStream;                                   // 0x00
	uint32        m_nUnknown04;                                // 0x04
	void        (*m_pfnCallback)(CClientMgr* pClientMgr);   // 0x08
	CClientMgr* m_pCallbackUser;                            // 0x0c
};


#include "clientmgrlayout.h"



// The engine's own client shell (clientmgr2.cpp names the class off
// DoLoadWorld's own literal; clientshell.cpp fixes sizeof at 0x90 and
// refutes the second vptr).  ONE virtual is declared so that the vptr lands
// at +0x00 and StartGame's `mov eax,[esi] ; push 1 ; mov ecx,esi ;
// call [eax]` comes out as a __thiscall through slot 0.
class CClientShellQ2B
{
public:
	CClientShellQ2B();                                         // 0x00413210

	// Slot 0 of 0x004a1d18.  clientmgr.h reads it as Disconnect(int) from
	// the `1` CClientMgr::Disconnect passes; the identical bytes would come
	// out of `delete pShell` on a class with a virtual destructor, and
	// nothing in either function separates the two.  Declared, not defined,
	// so no vtable is emitted in this object.
	virtual void Disconnect(int nReason);                      // vtable 0x00

	uint8            m_pad_0004[0x14 - 0x04];
	// clientshell.cpp's m_Unknown14 / m_Unknown18 / m_Unknown1c, and
	// clientmgr.h's CClientConnection names the middle two: +0x18 is what
	// GetGameTime hands out and +0x1c what GetGameFrameTime hands out.
	float            m_fPrevGameTime;                          // 0x014
	float            m_fGameTime;                              // 0x018
	float            m_fFrameTime;                             // 0x01c
	// Copied from CClientMgr+0x125c with an INTEGER move
	// (0x00413ddd/0x00413dea), which is why it is spelled uint32 here --
	// see lt2new3.cpp's coin-flip note on exactly this pair.  (name ours)
	uint32           m_Unknown20;                              // 0x020
	// 0x3d088889 stored as an immediate, which is 1.0f/30.0f correctly
	// rounded -- a float assigned a constant, so no FPU.
	float            m_fUnknown24;                             // 0x024
	uint8            m_pad_0028[0x34 - 0x28];
	// clientmgr2.cpp: the third argument of every send through the
	// manager's CNetMgr.  StartGame reads it at 0x00410324.
	uint32           m_nConnID;                                // 0x034
	uint8            m_pad_0038[0x3c - 0x38];
	// clientshell.cpp: "1 in StartupLocal".  DoLoadWorld branches on it to
	// choose inheriting the server's world over loading the file.
	LTBOOL           m_bLocal;                                 // 0x03c
	CServerMgrQ2B*   m_pServerMgr;                             // 0x040
	uint8            m_pad_0044[0x70 - 0x44];
	// The world file record currently loaded.  DoLoadWorld compares the
	// lookup against it to decide whether the world CHANGED, and stores the
	// new one as its last act but one.  (name ours)
	CluFileRecQ2B*   m_pWorldFileRec;                          // 0x070
	uint8            m_pad_0074[0x78 - 0x74];
	CClientMgr*   m_pClientMgr;                             // 0x078
	LTBOOL           m_bWorldLoaded;                           // 0x07c
	uint8            m_pad_0080[0x84 - 0x80];
	// clientmgr.h's CClientConnection::m_nGameMode, which GetGameMode hands
	// out; StartGame seeds it from StartGameRequest::m_Type.
	int              m_nGameMode;                              // 0x084
	uint8            m_pad_0088[0x90 - 0x88];

	// ---- the entry point this file defines ------------------------------
	LTRESULT DoLoadWorld(CPacket* pMsg, int nUnused);          // 0x00413d30

	// ---- reached, not defined -------------------------------------------
	LTBOOL   Init(CClientMgr* pClientMgr);                  // 0x00413310 (clientmgr2.cpp)
	// clientmgr2.cpp types the argument uint32; StartGame hands it a
	// CBaseDriver*, so it is spelled void* here to avoid a cast that would
	// be free anyway.
	LTRESULT SetUnknown30(void* pValue);                       // 0x00413430 (clientmgr2.cpp)
	LTRESULT StartupLocal(StartGameRequest* pRequest, LTBOOL bHost,
	                      uint32 nGameType);                   // 0x00413440 (clientshell.cpp)
	void     Sub4143f0Q2B();                                   // 0x004143f0 (clientmgr2.cpp)
	LTBOOL   CreateRenderWorld();                              // 0x00414860 (clientmgr2.cpp)
	LTBOOL   CreateVisContainerObjects();                      // 0x004144e0 (csvis.cpp)
};

#endif  // __WORLDLOAD_H__
