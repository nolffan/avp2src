// The client manager: the one object the client side of the engine hangs on.
// clientmgr3.cpp constructs it (its CCmgClientMgr, with the members' own
// classes); every other unit reads it through this definition.
//
// AvP2's and Primal Hunt's manager is longer than NOLF's: four bytes in the
// world, 0xc for the vertex tint and 0x100 in the sound manager.  The offsets
// here are theirs; a comment that names NOLF's says so.
//
// Members that are whole objects of the engine are kept as bytes, because
// their classes are private to the units that work on them.

#ifndef __CLIENTMGRLAYOUT_H__
#define __CLIENTMGRLAYOUT_H__

#include "ltbasedefs.h"
#include "ltlink.h"

class CBaseDriver;
class CClientConnection;
class CClientInput;
class CClientMsgObjectHelper;
class CClientMsgQ411;
class CClientShell;
class CClientSlot;
class CCmgMusicMgrQ404;
class CMessageView;
class CPacketHelperView;
class CRecF4;
class CSpriteInstQ414;
class CThreadMessageView;
class CObjectMoverSlot;
class CluFileMgr;
class IClientShell;
class ILTClient;
class ILTCursor;
class ILTStream;
class LightAnim;
class Model;
struct CollisionInfo;

class CClientMgr
{
public:
	// The client's world.
	uint8             m_pad_0000[0x08];
	LightAnim*        m_pLightAnims;              // 0x0008
	uint32            m_nLightAnims;              // 0x000c
	uint8             m_pad_0010[0x6c - 0x10];
	uint8             m_WorldTree[0xf4 - 0x6c];   // 0x006c  passed whole to the intersector
	                                              //         and to the physics mover
	CRecF4*           m_pChainF4;                 // 0x00f4  a list
	uint8             m_pad_00f8[0xfc - 0xf8];
	uint8             m_ShadeState[0x184 - 0xfc];  // 0x00fc  what the light queries work on
	ILTStream*        m_pWorldStream;             // 0x0184
	void*             m_pWorldModelsVtbl;         // 0x0188  the next two are a CMoArray of
	void**            m_pWorldModels;             // 0x018c  the world's models
	uint32            m_nWorldModels;             // 0x0190
	uint8             m_pad_0194[0x1c8 - 0x194];
	void*             m_pRenderWorld;             // 0x01c8  the renderer's side of the world
	void*             m_pUnknown01cc;             // 0x01cc
	uint8             m_pad_01d0[0x1f0 - 0x1d0];

	// The objects.
	uint8             m_ObjectMgr[0x410 - 0x1f0];  // 0x01f0
	LTList            m_ObjectLists[11];          // 0x0410  one for each type of object
	CClientMsgObjectHelper* m_pObjectHelper;      // 0x04c0
	ILTClient*        m_pClientDE;                // 0x04c4
	uint8             m_MoveAbstract[0x4dc - 0x4c8];  // 0x04c8
	LTVector          m_vGlobalForce;             // 0x04dc
	uint8             m_pad_04e8[0x508 - 0x4e8];
	CollisionInfo*    m_pCollisionInfo;           // 0x0508  the server manager's 0x6ac
	CObjectMoverSlot*   m_pCSBase;                // 0x050c  the server manager's 0x6a8, which the
	                                              //         physics mover wants beside the world

	// The network, and the DLLs.
	uint8             m_NetMgr[0x610 - 0x510];    // 0x0510  the server's CNetMgr
	CBaseDriver*      m_pMainDriver;              // 0x0610  the CNetMgr's last member
	void*             m_hResModule;               // 0x0614  FormatString tries the next one first
	void*             m_hLocResModule;            // 0x0618
	void*             m_hShellModule;             // 0x061c
	IClientShell*     m_pClientShell;             // 0x0620  the game DLL's
	char              m_ErrorString[0x12c];       // 0x0624  SetupError's
	uint8             m_pad_0750[0x754 - 0x750];
	LTVector          m_vGlobalLightColor;        // 0x0754
	LTVector          m_vGlobalLightDir;          // 0x0760
	LTVector          m_vGlobalLightScale;        // 0x076c
	LTVector          m_vGlobalVertexTint;        // 0x0778  not in NOLF; clamped to [0, 1]

	// Sound and music.
	uint8             m_SoundMgr[0x1094 - 0x784];  // 0x0784  an ILTClientSoundMgr
	uint8             m_MusicMgr[0x1104 - 0x1094];  // 0x1094  the music DLL's interface
	char              m_szMusicDLL[0x100];        // 0x1104

	// The loaded models, sprites and textures.
	LTLink            m_Models;                   // 0x1204
	LTList            m_Sprites;                  // 0x1210
	LTList            m_Textures;                 // 0x1220
	uint8             m_ObjectRecBank[0x1c];      // 0x1230
	uint8             m_TextureBank[0x1270 - 0x124c];  // 0x124c
	uint16            m_SkyObjects[30];           // 0x1270  0xffff is none
	uint8             m_pad_12ac[0x12b0 - 0x12ac];
	SkyDef            m_SkyDef;                   // 0x12b0
	uint8             m_Version[0x08];            // 0x12e0
	void*             m_pSurfaceEffects;          // 0x12e8  a list
	CClientSlot*      m_pSlots;                   // 0x12ec  the server's object numbers
	uint32            m_nSlots;                   // 0x12f0

	// Time.
	uint8             m_RateTracker[0x0c];        // 0x12f4
	uint8             m_GraphDisplay[0x1364 - 0x1300]; // 0x1300
	float             m_fPrevTime;                // 0x1364
	float             m_fFrameTime;               // 0x1368  in seconds
	float             m_fTime;                    // 0x136c  the game's clock
	uint32            m_Unknown1370;              // 0x1370
	CSpriteInstQ414*  m_pSpriteInsts;             // 0x1374  a list

	// The server's console variables, and the input.
	uint8             m_ServerConsoleState[0x13bc - 0x1378];  // 0x1378
	char              m_CommandOn[2][255];        // 0x13bc  MAX_COMMANDS; the live row is
	uint8             m_pad_15ba[0x15bc - 0x15ba];
	int               m_nCurCommandSet;           // 0x15bc  this one
	uint8             m_LastChanges[0x1600 - 0x15c0];  // 0x15c0
	uint32            m_Unknown1600;              // 0x1600
	uint32            m_Unknown1604;              // 0x1604
	uint8             m_nLastRate;                // 0x1608
	uint8             m_pad_1609[0x160c - 0x1609];
	LTFLOAT           m_fAxisOffsets[3];          // 0x160c
	CClientInput*     m_pInput;                   // 0x1618
	CClientConnection* m_pConnection;             // 0x161c  the current CClientShell
	uint8             m_pad_1620[0x1628 - 0x1620];
	LTBOOL            m_bConsoleReady;            // 0x1628  the console file may be run
	LTBOOL            m_bInputEnabled;            // 0x162c
	LTBOOL            m_bTrackingDevices;         // 0x1630
	ModelHookFn       m_ModelHookFn;              // 0x1634
	void*             m_pModelHookUser;           // 0x1638
	LTBOOL            m_bRendering;               // 0x163c
	uint8             m_pad_1640[0x1644 - 0x1640];

	// Files, demos, the loader thread, video, the cursor, the blitter.
	CluFileMgr*       m_pFileMgr;                 // 0x1644
	char*             m_ResTrees[20];             // 0x1648
	uint32            m_nResTrees;                // 0x1698
	uint8             m_DemoMgr[0x16b4 - 0x169c];  // 0x169c
	uint32            m_nDemoMode;                // 0x16b4
	uint8             m_LoadThread[0x171c - 0x16b8];  // 0x16b8
	Model*            m_pPlaceholderModel;        // 0x171c
	void*             m_pVideoMgr;                // 0x1720
	ILTCursor*        m_pCursor;                  // 0x1724
	uint8             m_ConvertMgr[0x22bc - 0x1728];  // 0x1728
	uint16            m_nFrameCode;               // 0x22bc  never 0xffff
	CCmgMusicMgrQ404* m_pMusicMgr;                // 0x22c0
	uint32            m_Unknown22c4;              // 0x22c4

	LTRESULT Init(char** pRezFiles, uint32 nRezFiles, char* pConfigFile,
	              struct CluCommandLineArgs* pArgs);
	void     Term();                                  // 0x00410ec0
	LTRESULT Update();                                // 0x004106c0
	void     UpdateCounters(LTBOOL bForce);           // 0x00410860
	void     CountFrame();                            // 0x0041fe30
	LTRESULT ClearInput();                            // 0x00410900
	void     FlipScreen(uint32 dwFlags);              // 0x00410930
	void     RunFrameUpdates();                       // 0x00415bb0
	uint16   NextFrameCode();                         // 0x00411450
	// Varargs, so __cdecl: it formats into m_ErrorString.
	LTRESULT SetupError(LTRESULT dResult, ...);       // 0x0041fc60

	LTRESULT StartGame(struct StartGameRequest* pRequest);  // 0x0040fd90
	void     Disconnect();                            // 0x00410350
	void     OnEnterWorld(CClientShell* pShell);      // 0x0040fd50
	void     OnExitWorld(CClientShell* pShell);       // 0x0040fd70
	LTRESULT LoadWorldQ2B(struct CWorldLoadRequestQ2B* pRequest);  // 0x004224d0
	LTBOOL   InheritWorld(class CServerWorldQ2B* pWorld);  // 0x004248d0
	void     LoadObjectsQ2B(ILTStream* pStream);        // 0x004250e0
	void     StartPeerAuthQ556();                         // PH 0x00410e40
	void     RestartConsole();                             // 0x004105c0
	LTBOOL   AttachWorldModel(class CClientModelInstQ474* pObject, char* pName);
	inline class WorldPolyQ4055* FindPoly(uint32 hPoly);
	void     LightAnimChanged(LightAnim* pAnim);      // 0x00425580

	CClientMsgQ411* StartMessage();                   // 0x004113e0
	void     SetPacketHelper(CPacketHelperView* pPacket);  // 0x00411440
	void     OnPeerAuthPacketQ517(class CPacketQ478* pPacket);  // 0x00411000
	inline void SendToServerQ2B(class CPacket* pMsg);
	void     HandleThreadMessage(CThreadMessageView* pMsg);  // 0x00410640
	LTRESULT GetMiscCRCQ556(const char* pFiles, uint32& nCRC);  // PH 0x004133c0
	LTRESULT CreateStringCRC(char* pFiles, uint32* pCRC);

	LTBOOL   CreateRenderWorld();                     // 0x00410510
	void     DestroyRenderWorld();                    // 0x00410530
	void     BindAllTextures();                       // 0x00410540
	void     FreeAllTextureData();                    // 0x00410590
	void     TermConsole();                             // 0x00410610
	void     SetGlobals();                            // 0x00410620
	LTRESULT FreeUnusedModels();                      // 0x004114a0

	LTRESULT InitMusic(char* szMusicDLL);             // 0x00410380
	LTRESULT PlaySound(struct PlaySoundInfo* pInfo, class CClientFileRef* pFile, float fTime);
};

extern CClientMgr* g_pClientMgr;                  // demodtx.cpp

#endif  // __CLIENTMGRLAYOUT_H__
