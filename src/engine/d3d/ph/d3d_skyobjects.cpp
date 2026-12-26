// *********************************************************************** //
//  ph/d3d_skyobjects.cpp -- Primal Hunt's d3d.ren, TU16
//  (0x10019f60..0x1001a71a), /O1.
//
//  The sky's objects: the world models, polygrids and sprites the scene
//  lists as sky objects, drawn with the sky's view (TU33's g_SkyContext)
//  before the world.  A sky world model is drawn by walking its BSP back
//  to front and drawing each visible polygon through the clip vertex
//  pipeline, lit by the dynamic lights touching it.
//
//  The object's .bss (0x1005fe68..) is the sky world model's colour and
//  the static vertex array of the polygon draw (0x10060278, 128 vertices,
//  guard 0x10060274).  The render-state list's destructor and its two
//  vectors' destructors are instantiated here first (0x1001a4cc..
//  0x1001a532); the rest of its members are TU21's (d3d_statelist.cpp).
//
//  Built with STLport 4.0 (src/LT2/lithshared/stl), as TU21 is, /O1 /Ob2:
//  the initialiser is one body (a lone `ret`, 0x10019f60) and the 32-byte
//  helpers stay calls.
//
//  Near:
//    * 0x10019f61: retail's three vertex loops count down a copy of the
//      vertex count (VC6's loop reversal); ours keep the index, because the
//      count's address goes to the clipper and VC6 reloads it.  /Oa
//      reverses the light loop below but not these, and costs 0x1001a16e.
//    * 0x1001a2a1: retail expands CRenderStateList's constructor and calls
//      the two vectors' constructors (0x100195c0); ours calls the class's
//      constructor (the /Ob1 one-level constructor gate, guide 09).
//  0x1001a533 (d3d_LightSkyPoly) is identical: its vertex loop counts
//  down (`i > 0`, the unsigned `jbe`) and the distance goes through a
//  VEC_SUB temporary, which AvP2's cl 8168 needs to call MagSqr as retail.
// *********************************************************************** //

#include <d3d.h>
#include <vector>

#include <math.h>

#include "ltbasedefs.h"
#include "ltobject.h"
#include "scenedesc.h"
#include "sharedtexture.h"
#include "texpair.h"
#include "tlvertex.h"
#include "viewparams.h"
#include "worldpoly.h"
#include "worldbsp.h"


// Round to nearest in the current FPU mode (LithTech's RoundFloatToInt).
inline int32 RoundFloatToInt(float f)
{
	int32 n;
	__asm fld f
	__asm fistp n
	return n;
}


// ---------------------------------------------------------------------- //
//  The render-state list (TU21's members).
// ---------------------------------------------------------------------- //
struct RenderState
{
	D3DRENDERSTATETYPE			m_State;                // +0x00
	uint32						m_Value;                // +0x04
};

struct StageState
{
	uint32						m_Stage;                // +0x00
	D3DTEXTURESTAGESTATETYPE	m_State;                // +0x04
	uint32						m_Value;                // +0x08
};

class CRenderStateList
{
public:
						~CRenderStateList() { Restore(); }  // 0x1001a4cc

	void				Restore();                      // 0x10022a86
	void				Apply(CRenderStateList *pList, uint32 iStage);  // 0x10022a97
	void				SetStageState(StageState *pState, uint32 iStage);  // 0x10022add
	void				SetState(RenderState *pState);  // 0x10022b08

	std::vector<RenderState>	m_States;               // +0x00
	std::vector<StageState>		m_StageStates;          // +0x0c
};

extern CRenderStateList		g_SavedStates;              // 0x10069728


// ---------------------------------------------------------------------- //
//  The structures, as this file reads them.
// ---------------------------------------------------------------------- //

// The polygon draw's vertices: their destructor does nothing.
#define MAX_SKYPOLY_VERTS	128

struct SkyPolyVerts
{
	~SkyPolyVerts() {}

	TLVertex	m_Verts[MAX_SKYPOLY_VERTS];
};

class CRenderStateList;

#define SURF_TRANSLUCENT	0x8    // Primal Hunt's


#define NFI_NODE_IN		1
#define NFI_NODE_OUT	2

#define SURF_ADDITIVE_SHIFT	19

extern LPDIRECT3DDEVICE7	g_pD3DDevice;               // 0x100638c8
extern uint32		g_iCurTextureStage;                 // 0x100638c0

extern TexPair		g_TexelSize[];                      // 0x100672a8 (d3d_texture.cpp)
extern uint8		g_VertexAlpha;                      // 0x1005d20c
extern int32		g_CV_FixTJunc;                      // 0x1005dbb4
extern int32		g_CV_ShowSkySplits;                 // 0x1005dad0
extern int32		g_CV_Saturate;                      // 0x1005d384
extern float		g_CV_SkyFogNearZ;                   // 0x1005d8b8
extern float		g_CV_SkyFogFarZ;                    // 0x1005d7d8
extern uint32		g_nSkyLightsApplied;                // 0x1005c164
extern LTVector		g_vGlobalLightColor;                // 0x1005b780
extern SceneDesc*	g_pSceneDesc;                   // 0x1005c14c (common_draw.cpp)
extern ViewParams	g_SkyContext;                       // 0x10079450
extern void			(__fastcall *g_pfnCalcSkyFog)(const LTVector* pPos, uint32* pSpecular);  // 0x1005e6d8 (d3d_draw.cpp)

extern void		dd_ConsolePrint(const char* pMsg, ...);  // 0x10013ade
extern void		d3d_TransformToCamera(TLVertex* pVert, LTMatrix* pMat);  // 0x10008719
struct ClipVert;
extern LTBOOL	ClipPoly(uint32 nClipFlags, ClipVert** ppVerts, int32* pnVerts);  // 0x1000af61 (drawworld.cpp; d3d_clip.h's)
extern void		d3d_ProjectTLVert(TLVertex* pVert, ViewParams* pContext);  // 0x1002739d
extern int		d3d_SetTexture(SharedTexture* pTexture, uint32 iStage, uint32 flags);  // 0x100079e4
extern void		d3d_DisableTexture(uint32 iStage);      // 0x1000a22b
extern void		d3d_SetTranslucentObjectStates(LTBOOL bAdditive);  // 0x10014620
extern void		d3d_UnsetTranslucentObjectStates(LTBOOL bChangeZ);  // 0x10014870
extern void		d3d_DrawPolyGrid(ViewParams* pContext, LTObject* pObject);  // 0x1002be60
extern void		d3d_DrawSprite(ViewParams* pContext, LTObject* pObject);  // 0x1002e420

void		d3d_LightSkyPoly(WorldPoly* pPoly, TLVertex* pVerts, uint32 nVerts);


// ---------------------------------------------------------------------- //
//  Globals.
// ---------------------------------------------------------------------- //
LTVector	g_vSkyModelColor;                           // 0x1005fe68  $E 0x10019f60


// ---------------------------------------------------------------------- //
//  The sky world models.
// ---------------------------------------------------------------------- //

// Room for the polygon's vertices?
inline LTBOOL d3d_CheckVertexCount(int nVerts)
{
	if (nVerts > MAX_SKYPOLY_VERTS)
	{
		dd_ConsolePrint("Error: vertex buffer overflow");
		return FALSE;
	}

	return TRUE;
}

// 0x10019f61 -- draw one of a sky world model's polygons.
void d3d_DrawSkyPoly(WorldPoly* pPoly)
{
	static SkyPolyVerts verts;
	TLVertex *pVerts, *pVert;
	SPolyVertex* pSrc;
	uint32 nVerts, i;
	SharedTexture* pTexture;

	if (g_CV_FixTJunc)
	{
		pSrc = pPoly->m_pTJuncVerts;
		nVerts = pPoly->m_nTJuncVerts;
	}
	else
	{
		nVerts = pPoly->m_nVerts;
		pSrc = pPoly->m_Verts;
	}

	if (!d3d_CheckVertexCount(nVerts))
		return;

	for (i = 0; i < nVerts; i++)
	{
		pVert = &verts.m_Verts[i];
		pVert->m_Vec = ((RenderVertex *)pSrc->m_pVec)->m_Vec;
		pVert->rgb.r = (uint8)RoundFloatToInt((float)pSrc->m_Color[2] * g_vSkyModelColor.x);
		pVert->rgb.g = (uint8)RoundFloatToInt((float)pSrc->m_Color[1] * g_vSkyModelColor.y);
		pVert->rgb.b = (uint8)RoundFloatToInt((float)pSrc->m_Color[0] * g_vSkyModelColor.z);
		pVert->rgb.a = g_VertexAlpha;
		pVert->SetTCoords(pSrc->m_U, pSrc->m_V);
		pSrc++;
	}

	pVerts = verts.m_Verts;
	d3d_LightSkyPoly(pPoly, pVerts, nVerts);

	for (i = 0; i < nVerts; i++)
		d3d_TransformToCamera(&pVerts[i], &g_SkyContext.m_mWorldToCamera);

	if (!ClipPoly(0x3F, (ClipVert**)&pVerts, (int32*)&nVerts))
		return;

	if (g_CV_ShowSkySplits || !pPoly->m_pSurface->m_pTexture ||
		!d3d_SetTexture(pPoly->m_pSurface->m_pTexture, g_iCurTextureStage, 0))
	{
		d3d_DisableTexture(g_iCurTextureStage);
	}

	for (i = 0; i < nVerts; i++)
	{
		pVert = &pVerts[i];
		g_pfnCalcSkyFog(&pVert->m_Vec, &pVert->specular);
		d3d_ProjectTLVert(pVert, &g_SkyContext);
		pVert->tu *= g_TexelSize[0].u;
		pVert->tv *= g_TexelSize[0].v;
	}

	g_SavedStates.Restore();

	pTexture = pPoly->m_pSurface->m_pTexture;
	if (pTexture && pTexture->m_pStateList)
		g_SavedStates.Apply(pTexture->m_pStateList, 1);

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, D3DFVF_TLVERTEX, pVerts, nVerts, 0);

	g_SavedStates.Restore();
}


// 0x1001a16e -- draw a sky world model: its BSP back to front, each
// polygon facing the sky's viewer.
void d3d_DrawSkyWorldModel(LTObject* pObject)
{
	Node* stack[512];
	Node **pStack, *pNode;
	WorldPoly* pPoly;
	RenderPlane* pPlane;
	WorldBsp* pBsp;
	float fColorScale;
	int iSide;

	if (!((WorldModelInstance*)pObject)->IsMainWorldModel())
		return;

	fColorScale = 1.0f / 255.0f;
	g_vSkyModelColor.x = g_vGlobalLightColor.x * ((float)pObject->m_ColorR * fColorScale);
	g_vSkyModelColor.y = g_vGlobalLightColor.y * ((float)pObject->m_ColorG * fColorScale);
	g_vSkyModelColor.z = g_vGlobalLightColor.z * ((float)pObject->m_ColorB * fColorScale);

	pBsp = ((WorldModelInstance*)pObject)->m_pWorldBsp;
	if (!pBsp->m_nPolies)
		return;

	pNode = pBsp->m_pRootNode;
	pStack = stack;
	for (;;)
	{
		while (pNode->m_Flags & (NFI_NODE_IN | NFI_NODE_OUT))
		{
			if (pStack == stack)
				return;

			pNode = *--pStack;
		}

		pPoly = pNode->m_pPoly;
		pPlane = (pPoly && pPoly->m_pSurface) ? ((RenderPlane *)pPoly->m_pPlane) : LTNULL;

		iSide = (pPlane->m_Normal.Dot(g_SkyContext.m_Pos) - pPlane->m_Dist > 0.0f);
		if (iSide && !(pPoly->m_pSurface->m_Flags & SURF_INVISIBLE))
			d3d_DrawSkyPoly(pPoly);

		*pStack++ = pNode->m_Sides[iSide];
		pNode = pNode->m_Sides[!iSide];
	}
}


// A world model's first surface's flags.
inline uint32 d3d_GetWorldModelSurfaceFlags(LTObject* pObject)
{
	if (((WorldModelInstance*)pObject)->m_pWorldBsp && ((WorldModelInstance*)pObject)->IsMainWorldModel() && ((WorldModelInstance*)pObject)->m_pWorldBsp->m_nPolies > 0)
		return ((WorldModelInstance*)pObject)->m_pWorldBsp->m_Polies[0]->m_pSurface->m_Flags;

	return 0;
}


// 0x1001a2a1 -- draw the sky objects (TU33's sky draw).
void d3d_DrawSkyObjects()
{
	CRenderStateList states;
	RenderState rs;
	uint32 oldFogEnable, oldColorOp;
	int i;
	LTObject* pObject;
	uint32 surfFlags;

	rs.m_State = D3DRENDERSTATE_ZWRITEENABLE;
	rs.m_Value = FALSE;
	states.SetState(&rs);

	rs.m_State = D3DRENDERSTATE_ZENABLE;
	rs.m_Value = FALSE;
	states.SetState(&rs);

	rs.m_State = D3DRENDERSTATE_FOGSTART;
	rs.m_Value = *((uint32*)&g_CV_SkyFogNearZ);
	states.SetState(&rs);

	rs.m_State = D3DRENDERSTATE_FOGEND;
	rs.m_Value = *((uint32*)&g_CV_SkyFogFarZ);
	states.SetState(&rs);

	{
		StageState ss;

		ss.m_Stage = 1;
		ss.m_State = D3DTSS_COLOROP;
		ss.m_Value = D3DTOP_DISABLE;
		states.SetStageState(&ss, 1);
	}

	g_pD3DDevice->GetRenderState(D3DRENDERSTATE_FOGENABLE, (unsigned long*)&oldFogEnable);
	g_pD3DDevice->GetTextureStageState(1, D3DTSS_COLOROP, (unsigned long*)&oldColorOp);

	for (i = 0; i < g_pSceneDesc->m_nSkyObjects; i++)
	{
		pObject = g_pSceneDesc->m_SkyObjects[i];
		if (!(pObject->m_Flags & FLAG_VISIBLE))
			continue;

		if (pObject->m_ObjectType == OT_WORLDMODEL)
		{
			if (pObject->m_Flags & FLAG_FOGDISABLE)
			{
				RenderState rsFog;

				rsFog.m_State = D3DRENDERSTATE_FOGENABLE;
				rsFog.m_Value = FALSE;
				states.SetState(&rsFog);
			}

			surfFlags = d3d_GetWorldModelSurfaceFlags(pObject);
			if (surfFlags & SURF_TRANSLUCENT)
			{
				d3d_SetTranslucentObjectStates((surfFlags >> SURF_ADDITIVE_SHIFT) & 1);
			}
			else
			{
				RenderState rsSrc, rsDest;

				rsSrc.m_State = D3DRENDERSTATE_SRCBLEND;
				rsSrc.m_Value = D3DBLEND_SRCALPHA;
				states.SetState(&rsSrc);

				rsDest.m_State = D3DRENDERSTATE_DESTBLEND;
				rsDest.m_Value = D3DBLEND_ONE;
				states.SetState(&rsDest);

				d3d_UnsetTranslucentObjectStates(FALSE);
			}

			g_VertexAlpha = pObject->m_ColorA;
			d3d_DrawSkyWorldModel(pObject);
		}
		else if (pObject->m_ObjectType == OT_POLYGRID)
		{
			if (pObject->m_ColorA != 0xFF)
				d3d_SetTranslucentObjectStates(FALSE);
			else
				d3d_UnsetTranslucentObjectStates(FALSE);

			d3d_DrawPolyGrid(&g_SkyContext, pObject);
		}
		else if (pObject->m_ObjectType == OT_SPRITE)
		{
			d3d_SetTranslucentObjectStates(FALSE);
			d3d_DrawSprite(&g_SkyContext, pObject);
		}
	}

	d3d_UnsetTranslucentObjectStates(FALSE);
}


// 0x1001a533 -- add the dynamic lights touching a sky polygon to its
// vertices' colours.
//
// RETAIL BUG: it lights pPoly->m_nVerts vertices and ignores nVerts, the
// count the caller filled (the T-junction vertex count when FixTJunc is
// set), so with FixTJunc some of the drawn vertices go unlit. The modern
// build lights nVerts vertices (MODERN.md M-B28).
void d3d_LightSkyPoly(WorldPoly* pPoly, TLVertex* pVerts, uint32 nVerts)
{
	LightLink* pLink;
	LTObject* pLight;
	LTVector vLightPos, vDelta;
	RenderPlane* pPlane;
	float r, g, b, fDist, fRadiusSqr, fInvRadius, fDistSqr, fScale;
	int32 newR, newG, newB;
	uint32 i;
	TLVertex* pVert;

	for (pLink = pPoly->m_pLights; pLink; pLink = pLink->m_pNext)
	{
		pLight = ((LTObject *)pLink->m_pLight);
		vLightPos = pLink->m_vPos;

		r = (float)pLight->m_ColorR;
		g = (float)pLight->m_ColorG;
		b = (float)pLight->m_ColorB;
		r -= 255.0f - r;
		g -= 255.0f - g;
		b -= 255.0f - b;

		g_nSkyLightsApplied++;
		pPlane = ((RenderPlane *)pPoly->m_pPlane);
		fDist = pPlane->DistTo(vLightPos);
		if (fDist < 0.0f)
			fDist = -fDist;

		if (fDist >= ((DynamicLight*)pLight)->m_LightRadius)
			continue;

		fRadiusSqr = ((DynamicLight*)pLight)->m_LightRadius * ((DynamicLight*)pLight)->m_LightRadius;
		fInvRadius = 1.0f / ((DynamicLight*)pLight)->m_LightRadius;

		pVert = pVerts;
#ifdef AVP2SRC_MODERN
		// Light all the vertices that the caller filled (MODERN.md M-B28).
		for (i = nVerts; i > 0; i--)
#else
		for (i = pPoly->m_nVerts; i > 0; i--)
#endif
		{
			VEC_SUB(vDelta, pVert->m_Vec, vLightPos);
			fDistSqr = vDelta.MagSqr();
			if (fDistSqr < fRadiusSqr)
			{
				fDist = (float)sqrt(fDistSqr);
				fScale = 1.0f - fDist * fInvRadius;

				newR = (int32)(fScale * r) + pVert->rgb.r;
				newG = (int32)(fScale * g) + pVert->rgb.g;
				newB = (int32)(fScale * b) + pVert->rgb.b;

				if (g_CV_Saturate)
				{
					newR += newR;
					newG += newG;
					newB += newB;
				}

				if (newR > 255)
					newR = 255;
				else if (newR < 0)
					newR = 0;

				if (newG > 255)
					newG = 255;
				else if (newG < 0)
					newG = 0;

				if (newB > 255)
					newB = 255;
				else if (newB < 0)
					newB = 0;

				pVert->rgb.r = (uint8)newR;
				pVert->rgb.g = (uint8)newG;
				pVert->rgb.b = (uint8)newB;
			}

			pVert++;
		}
	}
}
