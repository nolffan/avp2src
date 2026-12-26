// *********************************************************************** //
//
//  MODULE:   CLIENTMGR (.H)
//
//  PURPOSE:  CClientMgr — the client's counterpart to CServerMgr, and the
//            one global every ci_* interface function starts from.
//
//  Almost every function in the client interface table opens the same way:
//
//      mov  0x004b17e0,%ecx        ; g_pClientMgr
//      mov  0x150c(%ecx),%edx      ; its shell object
//      test %edx,%edx
//
//  so the global and the field at 0x150c are the first two things the
//  reconstruction needs. Both are named from what the functions do with
//  them, not from any header: the 0x150c object is what IsConnected() tests
//  for null, which makes it the connection to a server.
//
// *********************************************************************** //

#ifndef __CLIENTMGR_H__
#define __CLIENTMGR_H__

#include "ltbasedefs.h"
#include "iltclient.h"
#include "iclientshell.h"
#include "iltsoundmgr.h"

#include "servermgr.h"     // CNetMgr, ConsoleState — the engine core is shared


// The command table's row length. Proven by the stride ci_IsCommandOn walks
// with - the row index is multiplied by 255 - and by the bound it rejects at.
#define MAX_COMMANDS 255

// The field of view either angle is clamped to: a hundredth of pi, and a
// full turn less that much.
#define MIN_FOV (MATH_PI / 100.0f)
#define MAX_FOV ((MATH_PI * 2.0f) - MIN_FOV)

// The object at CClientMgr+0x161c. Only the fields the interface functions
// have needed so far are known.
class CClientConnection
{
public:
	// Slot zero is the disconnect, called with 1 and followed by the manager
	// dropping its pointer.
	virtual void Disconnect(int nReason)=0;  // vtable 0x00

	uint8  m_pad_04[0x18 - 0x04];
	float  m_fGameTime;                      // 0x018  GetGameTime
	float  m_fFrameTime;                     // 0x01c  GetGameFrameTime
	uint8  m_pad_20[0x38 - 0x20];
	uint16 m_nLocalID;                       // 0x038  GetLocalClientID
	uint8  m_pad_3a[0x40 - 0x3a];
	// The local server, null on a remote connection: SetGameInfo refuses
	// with LT_CANTCREATESERVER without one (PH 0x00409827).
	class CServerMgr* m_pServerMgr;          // 0x040
	uint8  m_pad_44[0x84 - 0x44];
	int    m_nGameMode;                      // 0x084  GetGameMode
};


// The input object at CClientMgr+0x1508 is a *table of plain function
// pointers*, not a class with a vtable: every call goes through
// `call *0x34(%eax)` with no vtable load, and the caller cleans the stack, so
// the entries are cdecl. They are not uniform about the receiver either —
// EnableDevice and StartDeviceTrack are handed the table itself as their
// first argument and the rest are not, which is why each field carries the
// signature its call site implies rather than a shared one.
#include "clientinputview.h"


// The music manager at CClientMgr+0xf84 is a function-pointer table too —
// `jmp *0x40(%eax)` off the object with no vtable load. The field at 0x5c is
// the loaded music DLL: every entry point in the interface refuses when it is
// null, which is what named it. The slot names come from the interface
// function that reaches each one, since NOLF1's music interface does not
// share the NOLF2-era iltdirectmusic.h vtable order.
class CClientMusicMgr
{
public:
	uint8 m_pad_00[0x8];
	LTBOOL (*SetDirectory)(char* szDirectory);                             // 0x08
	LTBOOL (*InitInstruments)(char* szDLSFile, char* szStyleFile);         // 0x0c
	// Both take a song name and both return the song, not a flag: PlayBreak
	// keeps what comes back and hands it to the entry at 0x1c. Which of the
	// two is the loader and which the lookup is not decidable from the call
	// sites, so they keep their offsets for names.
	void*  (*Fn_10)(char* szSong);                                         // 0x10
	void*  (*Fn_14)(char* szSong);                                         // 0x14
	uint8 m_pad_18[0x1c - 0x18];
	LTBOOL (*Fn_1c)(void* pSong, uint32 dwBoundaryFlags);                  // 0x1c
	// The play lists have the same pair-of-lookups shape the songs do, at
	// 0x20 and 0x24, and every caller tries 0x24 first.
	void*  (*Fn_20)(char* szPlayList);                                     // 0x20
	void*  (*Fn_24)(char* szPlayList);                                     // 0x24
	LTBOOL (*Fn_28)(void* pPlayList, void* pSong);                         // 0x28
	uint8 m_pad_2c[0x30 - 0x2c];
	void   (*Fn_30)(void* pPlayList);                                      // 0x30
	LTBOOL (*Fn_34)(void* pPlayList, void* pTransition, LTBOOL bLoop,
	                uint32 dwBoundaryFlags);                               // 0x34
	LTBOOL (*PlayMotif)(char* szMotif, LTBOOL bLoop);                      // 0x38
	void   (*StopMotif)(char* szMotif);                                    // 0x3c
	void   (*DestroyAllSongs)();                                           // 0x40
	void   (*Stop)(uint32 dwBoundaryFlags);                                // 0x44
	LTBOOL (*Pause)(uint32 dwBoundaryFlags);                               // 0x48
	LTBOOL (*UnPause)();                                                   // 0x4c
	// Bit 1 of the flags gates the volume pair.
	short  (*GetVolume)();                                                 // 0x50
	void   (*SetVolume)(short wVolume);                                    // 0x54
	uint8 m_pad_58[0x5c - 0x58];
	void*  m_pMusicDLL;                                                    // 0x5c
	uint8 m_pad_60[0x6c - 0x60];
	// Bit 2 gates the instrument calls and bit 4 the motif calls.
	uint32 m_nFlags;                                                       // 0x6c
};


#include "clientmgrlayout.h"



// The shutdown reason the parameterless Shutdown() hands on: a mutable
// .data buffer, not a literal, so something else fills it in.
// The screen size and render-up flag (0x004b4394 / 0x004b4398 / 0x004b439c)
// are not globals of their own: they are g_RenderStruct's m_Width / m_Height
// / m_bInited (+0x3c / +0x40 / +0x44) -- see the RenderStruct view below.
// The renderer entry points the interface calls (0x004b43dc ClearScreen ..
// 0x004b4400 SetOptimized2DColor, 0x004b4444 BlitToScreen) and the pan info
// (0x004b4460) are not globals of their own: they are members of
// clientrender.cpp's g_RenderStruct (0x004b4358), +0x8c.. -- see the
// RenderStruct view below, which carries them at those offsets.

// Set by a console variable; forces the visual clear on every ClearScreen.
extern int g_CV_ForceClear;                                     // 0x004b328c  "ForceClear" (server/dsi.cpp)

extern char g_ShutdownMessage[];             // 0x004b0ab4

void dsi_OnClientShutdown(char* pMsg);                 // 0x0042e6a0
HLOCALOBJ GetClientObject();                      // 0x0047bcd0
void ci_GetObjectColor(HLOCALOBJ hObj, float* r, float* g, float* b, int nUnused);  // 0x0040ad40
LTBOOL w_IntersectSegment(ClientIntersectQuery* pQuery, ClientIntersectInfo* pInfo,
                  void* pWorld, int nUnused);                                // 0x004305f0
void cm_SetObjectPosAndRotation(CClientMgr* pMgr, HLOCALOBJ hObj, LTVector* pPos,
                LTRotation* pRotation);                                      // 0x00420930
void cm_SetObjectRotation(CClientMgr* pMgr, HLOCALOBJ hObj, LTRotation* pRotation);    // 0x00420880
LTBOOL pg_SetupGrid(HLOCALOBJ hObj, uint32 width, uint32 height,
                  LTBOOL bHalfTriangles);                                    // 0x00460bf0

// The current render mode, handed out whole by GetRenderMode.
extern RMode g_CurRenderMode;                // 0x004b4140

// The client's own console state. The server has one too; the config-file
// calls are con_RunFile / con_SaveFile against this one.
extern ConsoleState g_ClientConsoleState;    // 0x004b2f00

// The screen surface and the flag that says whether it is valid. The getter
// hands back one or null with `neg`/`sbb`/`and`, which is a ternary and not
// a branch.
class RenderStruct;
// cissurf.cpp owns the pointer and spells it with its own class name; the
// same name here, derived from this header's view below, so the references
// link to that definition and still read the view's members.
#include "renderstruct.h"
// NOT an int, despite the type here: every use is `cmp $0x4b1620,%reg` on a
// POINTER, so 0x004b1620 is the screen's CSurface OBJECT, and that one
// comparison is what selects the accelerated path in all three blit workers.
// CSurface+0x18 is the pitch, which this header's padding currently covers.
// Declared with cissurf.cpp's type (that file owns the definition); only
// its address is taken here.
class CSurfaceQ40C;
extern CSurfaceQ40C g_ScreenSurface;         // 0x004b1620


// A client-side object, as far as the flag accessor needs it. The client's
// object layout is not the server's LTObject — the flags are a uint16 here.
class CClientObject
{
public:
	uint8    m_pad_00[0x90];
	uint32   m_UserFlags;                    // 0x090
	uint8    m_ColorR;                       // 0x094  the four colour bytes,
	uint8    m_ColorG;                       // 0x095  each a 0-255 scaling of
	uint8    m_ColorB;                       // 0x096  the float the interface
	uint8    m_ColorA;                       // 0x097  takes
	uint8    m_pad_98[0x9c - 0x98];
	LTRotation m_Rotation;                   // 0x09c  four words, copied out whole
	LTVector m_Scale;                        // 0x0ac
	// The server object this one mirrors, or 0xffff for a client-side object.
	// Only a client-side one may have its user flags set.
	uint16   m_nServerID;                    // 0x0b8
	uint8    m_pad_ba[0xbc - 0xba];
	char     m_ObjectType;                   // 0x0bc  OT_*, as on the server
	uint8    m_pad_bd[0xc0 - 0xbd];
	void*    m_pUserData;                    // 0x0c0  the game's, untouched
	LTVector m_Velocity;                     // 0x0c4
	LTVector m_Acceleration;                 // 0x0d0
	// Starts where the acceleration ends: CPhysicsLT::SetVelocity sets the
	// change flags at +0x124 (PH 0x0040542d), and m_ClientFlags is +0x188.
	uint8    m_pad_dc[0x124 - 0xdc];
	uint32   m_ChangeFlags;                  // 0x124  same bits the server uses
	uint8    m_pad_128[0x188 - 0x128];
	uint16   m_ClientFlags;                  // 0x188
	uint8    m_pad_18a[0x194 - 0x18a];
	LTVector m_Pos;                          // 0x194
	uint8    m_pad_1a0[0x1c4 - 0x1a0];
	HPOLY    m_hClipPoly;                    // 0x1c4  ClipSprite's only effect
};

// The camera's own fields start where the sprite's clip poly sits, so they
// only make sense once the object type byte has been checked.
// AVP2: every object type's own fields start at 0x1b0, eight bytes later
// than NOLF's 0x1a8 (both retail exes: the camera rect, light radius, line
// and particle banks and poly-grid bytes are all read from +0x1b0).
class CClientCamera
{
public:
	uint8    m_pad_00[0x1b0];
	LTRect   m_Rect;                         // 0x1b0
	LTFLOAT  m_fFovX;                        // 0x1c0
	LTFLOAT  m_fFovY;                        // 0x1c4
	LTBOOL   m_bFullScreen;                  // 0x1c8
	LTVector m_LightAdd;                     // 0x1cc
};


// The engine's particle is the SDK's LTParticle with its position on the end:
// GetParticlePos reads +0x24, which is one dword past m_pNext.
// LTParticle ends at 0x24 with the m_pNext the game walks; the engine keeps
// the matching back pointer, the position and the two lifetimes past it.
#include "particles.h"

// Each object type lays its own fields out from 0x1b0; a light keeps one
// float there, a camera a rect, a particle system its list.
class CClientLight
{
public:
	uint8   m_pad_00[0x1b0];
	LTFLOAT m_fLightRadius;                  // 0x1b0
};

// A line in a line system, linked into the live list through the pair at 0x3c.
// A removed one goes back to the system's StructBank, which chains free
// records through their first word.
class CClientLine
{
public:
	uint8        m_pad_00[0x3c];
	CClientLine* m_pPrev;                    // 0x03c
	CClientLine* m_pNext;                    // 0x040
};

class CClientLineSystem
{
public:
	uint8        m_pad_00[0x1b0];
	StructBank*  m_pLineBank;                // 0x1b0
	uint8        m_pad_1b4[0x1b8 - 0x1b4];
	// The end marker is a node inside the system, so a walk stops when the
	// next pointer reaches this address rather than when it reaches null -
	// and the list's head is this node's own m_pNext, at 0x1f8.
	CClientLine  m_LineTail;                 // 0x1b8
};

// The client's model object keeps the loaded Model behind a pointer at 0x1dc,
// where the server's ModelInstance is the LTObject itself.
class CClientModel
{
public:
	uint8  m_pad_00[0x1dc];
	Model* m_pModel;                         // 0x1dc
};

#include "clientcreate.h"

class CClientPolyGrid
{
public:
	uint8   m_pad_00[0x1b0];
	char*   m_pBytes;                        // 0x1b0
	uint8   m_pad_1b4[0x1b8 - 0x1b4];
	void*   m_pTexture;                      // 0x1b8
	uint32  m_Unknown1bc;                    // 0x1bc  address taken, contents
	                                         //        not reached from here
	uint8   m_pad_1c0[0x1d0 - 0x1c0];
	void*   m_pEnvMap;                       // 0x1d0  a texture, from a file reference
	LTFLOAT m_fXPan;                         // 0x1d4
	LTFLOAT m_fYPan;                         // 0x1d8
	LTFLOAT m_fXScale;                       // 0x1dc
	LTFLOAT m_fYScale;                       // 0x1e0
	uint8   m_pad_1e4[0x1f8 - 0x1e4];
	uint32  m_nWidth;                        // 0x1f8
	uint32  m_nHeight;                       // 0x1fc
	// Embedded in the grid, not allocated: GetPolyGridInfo hands out this
	// address. How many entries there are is not visible from here.
	PGColor m_ColorTable[1];                 // 0x200
};

class CClientParticleSystem
{
public:
	uint8       m_pad_00[0x1b0];
	// A node embedded in the system itself, handed out as the list's end
	// marker rather than as a particle of its own. Its own m_pNext, at
	// 0x1d0, is the head of the list - and the bank pointer that follows it
	// lands at 0x1ec exactly, which is what fixes CClientParticle at 0x3c
	// bytes.
	CClientParticle m_ParticleTail;             // 0x1b0
	StructBank* m_pParticleBank;                // 0x1ec
	uint8       m_pad_1f0[0x1f4 - 0x1f0];
	// The colour the software renderer draws the system with, three bytes
	// where the interface takes three floats.
	uint8       m_SoftwareR;                    // 0x1f4
	uint8       m_SoftwareG;                    // 0x1f5
	uint8       m_SoftwareB;                    // 0x1f6
	uint8       m_pad_1f7[0x230 - 0x1f7];
	uint32      m_nParticles;                   // 0x230
	uint32      m_nChangedParticles;         // 0x234  bumped on every move
	LTVector    m_MinPos;                    // 0x238  SetParticlePos keeps the
	LTVector    m_MaxPos;                    // 0x244  box up to date
	LTFLOAT     m_fGravityAccel;                // 0x250
	LTFLOAT     m_fParticleRadius;              // 0x254
	uint8       m_pad_258[0x260 - 0x258];
	uint32      m_nPSFlags;                     // 0x260
};


// A surface, as far as the two user-data accessors need it. The engine's own
// surface class is not in the SDK; all these two functions know is that the
// game's pointer sits at +0x24 and that a null handle is tolerated.
#include "renderstruct.h"
#include "pixelformat.h"

class CSurface
{
public:
	uint8  m_pad_00[0xc];
	void*  m_pRenderData;                    // 0x00c  the renderer's, opaque
	uint32 m_nWidth;                         // 0x010
	uint32 m_nHeight;                        // 0x014
	uint8  m_pad_18[0x1c - 0x18];
	uint32 m_nFlags;                         // 0x01c  bit 1 optimized,
	                                         //        bit 2 cleared once the
	                                         //        renderer has taken it
	// The colour the renderer treats as see-through, or 0xffffffff for none.
	HLTCOLOR m_hTransColor;                  // 0x020
	void*  m_pUserData;                      // 0x024  the game's, untouched
	float  m_fAlpha;                         // 0x028
};

ILTClientSoundMgr* ci_GetSoundMgr();         // 0x0040f7f0
CClientMusicMgr*   ci_GetMusicMgr();         // 0x0040f800


// The window the engine drew into (0x004b0b04) and the flag ShutdownRender
// leaves set (0x004b0b30) are fields of clientwin.cpp's g_CluClientGlob:
// cluglob.h's m_hMainWnd and m_bRenderShutdown.


// The console's command lookup, in the shared console TU (name ours); only
// the client's address is known, because the server never calls it.
ConsoleCommand* con_FindCommand(ConsoleState* pState, char* pName);          // 0x0041b370

// The transparent blits all open the same way: an object with a vtable at
// 0x004a1ab4 and a type code at +4, constructed by 0x0040c0f0, is handed to a
// method of the client manager's sub-object at 0x1618 along with the colour
// and a second global. That method dispatches on the type code through a
// four-entry table of handlers nothing else references, which reads as a
// per-pixel-format conversion of the transparent colour - but the module it
// belongs to has not been reconstructed, so all three keep their addresses
// for names.
//
// Since placed: the sub-object is fmconvert.cpp's FMConvertMgr, the method
// is FMConvertMgrAPI::PValueToFormatColor (0x0045f5e0; its reading twin
// FormatColorToPValue is 0x0045f620), the getter is cissurf.cpp's
// cis_GetBlitterQ40C, and the three globals are cissurf.cpp's screen format
// (0x004b1758) and transparent / fill colours (0x004b161c / 0x004b1750).
// Declared with those files' names and types so the calls link to them.
class FMFormat;
class FMConvertMgrAPI
{
public:
	LTRESULT PValueToFormatColor(FMFormat* pFormat, uint32 nValue, uint32* pOut); // 0x0045f5e0
	LTRESULT FormatColorToPValue(FMFormat* pFormat, uint32 nColor, uint32* pOut); // 0x0045f620
};

class CBlitterQ40C;
CBlitterQ40C* cis_GetBlitterQ40C();                                          // 0x0040c120
extern uint32      g_TransColorQ40C;                                         // 0x004b161c
extern uint32      g_FillColorQ40C;                                          // 0x004b1750

// The three surface workers every blit entry forwards to. The scale worker
// takes a mode - 0 keys on a transparent colour, 1 copies, 2 fills with a
// solid one - and the two colours that go with it; the other two take the
// per-pixel routine to use as an argument.
LTRESULT cis_DoDrawSurfaceToSurface(HSURFACE hDest, HSURFACE hSrc, LTRect* pSrcRect, int destX,
                    int destY, void* pBlitFn);                               // 0x0040d290
LTRESULT InternalScaleSurfaceToSurface(HSURFACE hDest, HSURFACE hSrc, LTRect* pDestRect,
                    LTRect* pSrcRect, int nMode, HLTCOLOR hTransColor,
                    HLTCOLOR hFillColor);                                    // 0x0040dcc0
LTRESULT InternalWarpSurfaceToSurface(HSURFACE hDest, HSURFACE hSrc, LTWarpPt* pCoords,
                    int nCoords, void* pWarpFn);                             // 0x0040e120
LTRESULT InternalTransformSurfaceToSurface(HSURFACE hDest, HSURFACE hSrc, LTFloatPt* pOrigin, int destX,
                    int destY, float angle, float scaleX, float scaleY,
                    int nMode, HLTCOLOR hTransColor);                        // 0x0040e4d0
void     cis_CopyDraw();                                                       // 0x0040d660
void     cis_TransparentDraw();                                                       // 0x0040d710
void     cis_WarpSurfaceToSurface();                                                       // 0x0043aa20
void     cis_WarpSurfaceToSurfaceSolidColor();                                                       // 0x0043aff0
void     cis_WarpSurfaceToSurfaceTransparent();                                                       // 0x0043ad40

LTRESULT cm_CreateObject(CClientMgr* pClientMgr, uint32 nServerID,
                    CClientCreateRequest* pRequest, HLOCALOBJ* phObject,
                    int nUnknown1, int nUnknown2);                           // 0x00411a70
LTBOOL   cm_RenderCamera(CClientMgr* pClientMgr, HLOCALOBJ hCamera, int nMode,
                    HLOCALOBJ* pObjects, int nObjects);                      // 0x00411700
void     dsi_AddRenderModes(char* pFilename, RMode** ppModeList);                    // 0x0042de60
LTRESULT cm_LoadSprite(CClientMgr* pClientMgr, CClientFileRef* pRef, void** ppTexture); // 0x00476e80
void     spr_InitTracker(void* pUnknown, void* pTexture);                         // 0x00483cc0
LTRESULT ps_SetTexture(HLOCALOBJ hObj, CClientMgr* pClientMgr, char* pTextureName); // 0x0045c680
void     ps_RecalcBounds(HLOCALOBJ hSystem);                                      // 0x0045cfb0
void     cm_SetObjectPos(CClientMgr* pClientMgr, HLOCALOBJ hObj, LTVector* pPos,
                    int nUnknown);                                           // 0x004207a0
void     cm_SetObjectScale(CClientMgr* pClientMgr, HLOCALOBJ hObj, LTVector* pScale); // 0x00420580
void     r_TermRender(CClientMgr* pClientMgr, int nUnknown);                   // 0x004627d0
void     cm_ResetObjectPos(CClientMgr* pClientMgr, CClientLight* pLight);           // 0x00420670
void     ps_AddParticles(HLOCALOBJ hObj, uint32 nParticles, LTVector* pMinOffset,
                    LTVector* pMaxOffset, LTVector* pMinVelocity,
                    LTVector* pMaxVelocity, LTVector* pMinColor,
                    LTVector* pMaxColor, float minLifetime, float maxLifetime); // 0x0045c780

#endif  // __CLIENTMGR_H__
