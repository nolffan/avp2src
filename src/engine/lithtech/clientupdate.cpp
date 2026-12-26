// *********************************************************************** //
//
//  MODULE:   CLIENTUPDATE (.CPP)   (file name ours) -- lithtech.exe only
//
//  The client's per-frame object updates: CClientMgr's RunFrameUpdates and
//  the walks it calls (AvP2 1.0.9.6 0x00415b50 .. 0x00415f9e; Primal Hunt
//  0x00419f40 .. 0x0041a49e).  Their own translation unit: in Primal Hunt
//  the run follows the CCmgClientMgr/CPacket unit's <string> guard pair
//  (0x00419f10) and ends in its own (0x0041a4a0, 0x0041a4c0).  Split out of
//  csvis.cpp, whose views of the client manager are repeated here; the
//  animation walk and its key callback (0x0041a150, 0x0041a1f0) are still
//  written in clientmgr2.cpp.
//
// *********************************************************************** //

#if defined(PRIMAL_HUNT) && !defined(LT_SERVER_BUILD)
// PH: Primal Hunt's engine saw the STL's <string> here, through a header
// not yet identified (AvP2 1.0.9.6's did not): its translation unit ends
// in <string>'s guarded initializer of std::ctype<unsigned short>::id
// (guard 0x004f8014, atexit of the empty 0x00401790; 0x41a4a0).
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


// ======================================================================= //
//  THE PER-FRAME OBJECT UPDATES -- 0x00415bb0's callees
//
//  0x00415bb0 (__thiscall on the manager, unwritten; clientmgr3.cpp calls
//  it as RunFrameUpdates between the client shell's Update and PostUpdate) zeroes
//  0x004b1800 and then passes the manager to six __cdecl walks in turn:
//  0x00415b50, 0x00415d00, 0x00415bf0, 0x00415e40, 0x00415ec0, 0x00415f10.
//  All but 0x00415d00 are written here, with the sprite tracker update
//  0x00483d00 they share; all names are ours.
// ======================================================================= //

class CClientConnectionQ414
{
public:
	uint8 m_pad_00[0x1c];
	float m_fFrameTime;                                        // 0x1c
};

// A sprite frame: the texture it shows first.
#include "spritetypes.h"

// What a sprite instance draws with; +0x30 takes the current frame's
// texture (0x00415b96).
//
// AVP2: (+0x30 is NOLF's) +0x2c in AvP2 and Primal Hunt (0x00419f86).
class CSpriteObjQ414
{
public:
	uint8  m_pad_00[0x2c];
	uint32 m_pCurTexture;                                      // 0x2c
};

// One animation of a loaded sprite, at the offsets 0x00483d00 reads:
// the frame array (+0x20, 4-byte entries: `lea (%eax,%edx,4)`), the frame
// count (+0x24), the animation's length in ms (+0x28, the wrap bound) and
// its frame rate (+0x2c, divided into 1000).  clientstreams.cpp's note on
// the loader 0x00483a60 records +0x28 = (1000 / msPerFrame) * nFrames.

// The sprite tracker, 20 bytes (cmodelload.cpp's 0x00477af4 indexes the
// model's pair of them by `iSkin * 20`): the sprite, the current
// animation, the frame it landed on, the time into the animation and the
// play/loop flags.  (names ours)

// One sprite instance: its object, the chain, and at +0x0c the tracker
// 0x00483d00 advances.

class CSpriteInstQ414
{
public:
	CSpriteObjQ414*    m_pObject;                              // 0x00
	CSpriteInstQ414*   m_pNext;                                // 0x04
	uint8              m_pad_08[0x0c - 0x08];
	CSpriteTrackerQ414 m_Tracker;                              // 0x0c
};

void spr_UpdateTrackerQ414(CSpriteTrackerQ414* pTracker,
                           uint32 msDelta);                    // 0x00483d00

// 0x00415b50 -- advance every sprite instance by this frame's time in
// milliseconds (`fmuls 1000.0f` at 0x00415b63, __ftol, unsigned `jbe`).
void cs_UpdateSpritesQ414(CClientMgr* pMgr)
{
	CSpriteInstQ414* pInst;
	uint32           msDelta;

	if (pMgr->m_pConnection)
	{
#ifdef AVP2SRC_MODERN
		// M-11: the fraction of a millisecond carried to the next frame
		static float s_fP1Carry;
		msDelta = (uint32)P1_FrameMs(((CClientConnectionQ414*)pMgr->m_pConnection)->m_fFrameTime, &s_fP1Carry);
#else
		msDelta = (uint32)(((CClientConnectionQ414*)pMgr->m_pConnection)->m_fFrameTime * 1000.0f);
#endif

		if (msDelta > 0)
		{
			for (pInst = pMgr->m_pSpriteInsts; pInst; pInst = pInst->m_pNext)
			{
				spr_UpdateTrackerQ414(&pInst->m_Tracker, msDelta);

				if (pInst->m_Tracker.m_pCurFrame)
					pInst->m_pObject->m_pCurTexture =
					    pInst->m_Tracker.m_pCurFrame->m_pTexture;
			}
		}
	}
}

// ======================================================================= //
//  Primal Hunt 0x00419fa0, 157 bytes -- the per-frame object updates.
//
//  A thiscall with no arguments (`mov %ecx,%esi`, then the manager pushed
//  to each walk), called between the client shell's Update and PostUpdate.
//  It is timed: the dword at 0x004f15f8 (clientmgr2.cpp's g_nFrameUpdateTicks)
//  is zeroed and then made the TOTAL of a scoped counter -- servermgr.h's
//  CountAdder, its destructor expanded (`push; call 0x00426160; add
//  %eax,(*m_pTotal)` at 0x0041a01b) -- so it ends up holding this frame's
//  update time.  The six walks run sprites (0x00419f40), animations
//  (0x0041a150, clientmgr2.cpp's), particle systems (0x0041a040), sprite
//  objects (0x0041a310), the pending moves (0x0041a390) and the model
//  skins (0x0041a3e0); one `add $0x20` pops the six arguments and the
//  counter's two.
// ======================================================================= //
#include "countadder.h"                // CBaseCounter, CountAdder

extern uint32 g_nFrameUpdateTicks;                             // 0x004f15f8

class CClientMgr;
void cs_UpdateAnimations(CClientMgr* pMgr);                // 0x0041a150
void cs_UpdateParticleSystemsQ414(CClientMgr* pMgr);       // 0x0041a040
void cs_UpdateSpriteObjectsQ414(CClientMgr* pMgr);         // 0x0041a310
void cs_ApplyPendingMovesQ414(CClientMgr* pMgr);           // 0x0041a390
void cs_UpdateModelSkinsQ414(CClientMgr* pMgr);            // 0x0041a3e0

void CClientMgr::RunFrameUpdates()
{
	g_nFrameUpdateTicks = 0;

	CountAdder cntAdder(&g_nFrameUpdateTicks);

	cs_UpdateSpritesQ414(this);
	cs_UpdateAnimations((CClientMgr*)this);
	cs_UpdateParticleSystemsQ414(this);
	cs_UpdateSpriteObjectsQ414(this);
	cs_ApplyPendingMovesQ414(this);
	cs_UpdateModelSkinsQ414(this);
}


// The client object's flag word at +0x88, as the two object walks below
// use it: bits 3 and 30 each make the object live this frame, and bits 4
// and 30 are cleared on every pass with bit 4 set again for a live one
// (`and $0xbfffffef` at 0x00415c36 / 0x00415e79, `or $0x10,%al` at
// 0x00415c5c / 0x00415e91).  The test reads the flags as they were BEFORE
// the clear -- bit 30 is one of the two cleared -- so the source holds
// them in a local.  (names ours)
#define CF_LIVE08Q414      0x00000008
#define CF_UPDATED10Q414   0x00000010
#define CF_LIVE40MQ414     0x40000000

// A client particle system, at src/engine/lithtech/partfm.cpp's offsets
// (its CClientParticleSystemQ45C view cites each): +0x18c m_Pos, +0x1e8
// m_pTexture, +0x1f0 m_pSprite, +0x1f4 m_SpriteTracker, +0x22c
// m_nDirtyCount (signed: `test %edi,%edi ; jg` at 0x00415cbe).
class CParticleObjQ414
{
public:
	uint8              m_pad_000[0x88];
	uint32             m_Flags;                                // 0x088
	uint8              m_pad_8c[0x194 - 0x8c];
	LTVector           m_Pos;                                  // 0x194
	uint8              m_pad_1a0[0x1b4 - 0x1a0];
	uint32   m_bPendingMove;                                   // 0x1b4
	uint8              m_pad_1b8[0x1f0 - 0x1b8];
	uint32             m_pTexture;                             // 0x1f0
	uint8              m_pad_1f4[0x1f8 - 0x1f4];
	void*              m_pSprite;                              // 0x1f8
	CSpriteTrackerQ414 m_SpriteTracker;                        // 0x1fc
	uint8              m_pad_210[0x234 - 0x210];
	int                m_nDirtyCount;                          // 0x234
};

// partfm.cpp's three particle entries: save the old bounding sphere
// (0x0045cf10), the per-frame update ps_UpdateParticles (0x0045ca70), and
// "recompute the sphere; has it moved?" (0x0045cf40).
void   ps_SavePrevBoundsQ414(CParticleObjQ414* pSys);          // 0x0045cf10
void   ps_UpdateParticlesQ414(CParticleObjQ414* pSys,
                              float fFrameTime);               // 0x0045ca70
LTBOOL ps_BoundsChangedQ414(CParticleObjQ414* pSys);           // 0x0045cf40

void cs_SetObjectPosQ414(CClientMgr* pMgr, CParticleObjQ414* pObj,
                         LTVector* pPos, int bForce);          // 0x004207a0

// 0x00415bf0 -- the third walk: update every particle system on the list
// at +0x46c.  The ms delta is SIGNED here (`test ; jle` at 0x00415c09),
// unlike the two sprite walks.
void cs_UpdateParticleSystemsQ414(CClientMgr* pMgr)
{
	LTLink*           pCur;
	CParticleObjQ414* pSys;
	uint32            nFlags;
	int               nDirty;
	LTBOOL            bMoved;
	int               msDelta;

#ifdef AVP2SRC_MODERN
	// M-11: the fraction of a millisecond carried to the next frame
	static float s_fP1Carry;
	msDelta = (int)P1_FrameMs(pMgr->m_fFrameTime, &s_fP1Carry);
#else
	msDelta = (int)(pMgr->m_fFrameTime * 1000.0f);
#endif

	if (msDelta > 0)
	{
		for (pCur = pMgr->m_ObjectLists[6].m_Head.m_pNext;
		     pCur != &pMgr->m_ObjectLists[6].m_Head;
		     pCur = pCur->m_pNext)
		{
			pSys   = (CParticleObjQ414*)pCur->m_pData;
			nFlags = pSys->m_Flags;
			pSys->m_Flags = nFlags & ~(CF_UPDATED10Q414 | CF_LIVE40MQ414);

			if ((nFlags & CF_LIVE08Q414) || (nFlags & CF_LIVE40MQ414) ||
			    pSys->m_nDirtyCount)
			{
				pSys->m_Flags |= CF_UPDATED10Q414;

				if (pSys->m_pSprite)
				{
					spr_UpdateTrackerQ414(&pSys->m_SpriteTracker, msDelta);

					if (pSys->m_SpriteTracker.m_pCurFrame)
						pSys->m_pTexture = pSys->m_SpriteTracker.m_pCurFrame->m_pTexture;
					else
						pSys->m_pTexture = 0;
				}

				nDirty = pSys->m_nDirtyCount;
				ps_SavePrevBoundsQ414(pSys);
				ps_UpdateParticlesQ414(pSys, pMgr->m_fFrameTime);

				bMoved = ps_BoundsChangedQ414(pSys);

				if (nDirty > 0 || bMoved)
					cs_SetObjectPosQ414(pMgr, (CParticleObjQ414*)pSys, &pSys->m_Pos, 1);

				pSys->m_nDirtyCount = 0;
			}
		}
	}
}

// A client sprite object: its sprite at +0x1b0 and tracker at +0x1b4
// (0x00415e99 / 0x00415ea3).
//
// AVP2: (those are NOLF's) +0x1b8 / +0x1bc in AvP2 and Primal Hunt
// (0x0041a369, 0x0041a373).

class CSpriteObjectQ414
{
public:
	uint8              m_pad_000[0x88];
	uint32             m_Flags;                                // 0x088
	uint8              m_pad_08c[0x1b8 - 0x8c];
	void*              m_pSprite;                              // 0x1b8
	CSpriteTrackerQ414 m_SpriteTracker;                        // 0x1bc
};

// 0x00415e40 -- the fourth walk: advance every sprite object on the list
// at +0x47c.
void cs_UpdateSpriteObjectsQ414(CClientMgr* pMgr)
{
	LTLink*            pCur;
	LTLink*            pListHead;
	CSpriteObjectQ414* pObj;
	uint32             nFlags;
	uint32             msDelta;

#ifdef AVP2SRC_MODERN
	// M-11: the fraction of a millisecond carried to the next frame
	static float s_fP1Carry;
	msDelta = (uint32)P1_FrameMs(pMgr->m_fFrameTime, &s_fP1Carry);
#else
	msDelta = (uint32)(pMgr->m_fFrameTime * 1000.0f);
#endif

	if (msDelta)
	{
		pListHead = &pMgr->m_ObjectLists[7].m_Head;
		for (pCur = pListHead->m_pNext; pCur != pListHead; pCur = pCur->m_pNext)
		{
			pObj   = (CSpriteObjectQ414*)pCur->m_pData;
			nFlags = pObj->m_Flags;
			pObj->m_Flags = nFlags & ~(CF_UPDATED10Q414 | CF_LIVE40MQ414);

			if ((nFlags & CF_LIVE08Q414) || (nFlags & CF_LIVE40MQ414))
			{
				pObj->m_Flags |= CF_UPDATED10Q414;

				if (pObj->m_pSprite)
					spr_UpdateTrackerQ414(&pObj->m_SpriteTracker, msDelta);
			}
		}
	}
}

// An object on the move list: a pending position at +0x18c and its flag
// at +0x1ac (0x00415edb / 0x00415ee5 / 0x00415ef8).
//
// AVP2: (NOLF had +0x18c / +0x1ac) +0x194 / +0x1b4 in AvP2 and Primal
// Hunt (0x0041a3b5, 0x0041a3ab).

// clientmgr.h's cm_SetObjectPos: set an object's position, the last argument
// the "force it however small" flag.
void cs_SetObjectPosQ414(CClientMgr* pMgr, CParticleObjQ414* pObj,
                         LTVector* pPos, int bForce);          // 0x004207a0

// 0x00415ec0 -- apply every pending move on the list at +0x48c and clear
// the flag, set or not (the store at 0x00415ef8 is below the join).
void cs_ApplyPendingMovesQ414(CClientMgr* pMgr)
{
	LTLink*       pCur;
	CParticleObjQ414* pObj;

	for (pCur = pMgr->m_ObjectLists[8].m_Head.m_pNext;
	     pCur != &pMgr->m_ObjectLists[8].m_Head;
	     pCur = pCur->m_pNext)
	{
		pObj = (CParticleObjQ414*)pCur->m_pData;

		if (pObj->m_bPendingMove)
			cs_SetObjectPosQ414(pMgr, pObj, &pObj->m_Pos, 1);

		pObj->m_bPendingMove = 0;
	}
}


// The client model instance, at cmodelload.cpp's CClientModelInstQ474
// offsets: the skin textures, the skin sprites and their trackers (20
// bytes each: esi steps by 0x14 at 0x0041a486).
//
// AVP2: (NOLF had skins at +0x1b8, sprites at +0x210, records at +0x220)
// AvP2's skins are at +0x1c0, its sprites at +0x250 and their records at
// +0x260 (AvP2 0x00418245..0x00418251).
// PH: the sprites are 0x14 further on, at +0x264 with records from +0x274
// (0x0041a435..0x0041a441): the extra texture at +0x1d0 and the +4 after it.
#include "texturetypes.h"


class CModelInstQ414
{
public:
	uint8              m_pad_000[0x1c0];
	void*              m_pSkins[MAX_MODEL_TEXTURES];           // 0x1c0
#ifdef PRIMAL_HUNT
	uint8              m_pad_1d0[0x264 - 0x1d0];
#else
	uint8              m_pad_1d0[0x250 - 0x1d0];
#endif
	void*              m_pSprites[MAX_MODEL_TEXTURES];         // 0x250 (PH 0x264)
	CSpriteTrackerQ414 m_SpriteRecs[MAX_MODEL_TEXTURES];       // 0x260 (PH 0x274)
};

// 0x0041ff50 -- lttexmod.cpp's texture resolver (cmodelload.cpp's
// cm_LoadTextureQ474).
LTRESULT cm_LoadTextureQ414(CClientMgr* pMgr, CClientFileRef* pRef,
                            void** ppTexture);                 // 0x0041ff50

// 0x00415f10 -- the sixth walk: for every object on the main list, advance
// each sprite skin and re-resolve its texture from the frame it landed on.
// The file reference is built once, at the top (its three zeroing stores
// sit between the fld and __ftol at 0x00415f28..0x00415f30), and the
// texture is resolved through g_pClientMgr, not the argument (0x00415f8e).
void cs_UpdateModelSkinsQ414(CClientMgr* pMgr)
{
	CClientFileRef ref;
	LTLink*            pCur;
	CModelInstQ414*    pObj;
	uint32             i;
	uint32             msDelta;

#ifdef AVP2SRC_MODERN
	// M-11: the fraction of a millisecond carried to the next frame
	static float s_fP1Carry;
	msDelta = (uint32)P1_FrameMs(pMgr->m_fFrameTime, &s_fP1Carry);
#else
	msDelta = (uint32)(pMgr->m_fFrameTime * 1000.0f);
#endif

	if (msDelta)
	{
		for (pCur = pMgr->m_ObjectLists[1].m_Head.m_pNext;
		     pCur != &pMgr->m_ObjectLists[1].m_Head;
		     pCur = pCur->m_pNext)
		{
			pObj = (CModelInstQ414*)pCur->m_pData;

			for (i = 0; i < MAX_MODEL_TEXTURES; i++)
			{
				if (pObj->m_pSprites[i])
				{
					spr_UpdateTrackerQ414(&pObj->m_SpriteRecs[i], msDelta);

					ref.m_pFilename = ((CTextureFileView*)pObj->m_SpriteRecs[i].m_pCurFrame->m_pTexture)->m_pTexRef->m_pName;
					ref.m_nFileType = 1;
					cm_LoadTextureQ414(g_pClientMgr, &ref, &pObj->m_pSkins[i]);
				}
			}
		}
	}
}


// 0x00483c60 spr_Destroy, 0x00483cc0 spr_InitTracker and 0x00483d00
// spr_UpdateTracker: sprite.cpp, the sprite module's own translation unit.
