// *********************************************************************** //
//  ph/drawgouraud.cpp -- Primal Hunt's d3d.ren, TU24
//  (0x100238a6..0x10024534), /O1.
//
//  Gouraud world polygons and the multipass gouraud path (the
//  MultipassGouraud console variable): queueing a polygon, filling the
//  TL vertices with the gamma-corrected vertex colours, and the blend
//  setup.
//
//  Still near: 0x10024079 (where the shared `pop ecx` tail lands).
// *********************************************************************** //

#include <windows.h>
#include <ddraw.h>
#include <d3d.h>
#include <string.h>
#include "ltbasedefs.h"
#include "../../LT2/lithshared/stdlith/struct_bank.h"
#include "colors.h"
#include "consolevar.h"
#include "countadder.h"
#include "lmdrawdesc.h"
#include "ltobject.h"
#include "rendertexture.h"
#include "scenedesc.h"
#include "sharedtexture.h"
#include "texpair.h"
#include "tlvertex.h"
#include "viewparams.h"
#include "worldpoly.h"
#include "renderstatelist.h"
#include "stateset.h"


extern LPDIRECT3DDEVICE7	g_pD3DDevice;               // 0x100638c8


extern uint8	g_GammaTableR[256];                     // 0x1005f79c
extern uint8	g_GammaTableG[256];                     // 0x1005f89c
extern uint8	g_GammaTableB[256];                     // 0x1005f99c
extern uint8	g_LightTableR[256];                     // 0x1005fa9c
extern uint8	g_LightTableG[256];                     // 0x1005fb9c
extern uint8	g_LightTableB[256];                     // 0x1005fc9c
extern uint8	g_VertexAlpha;                          // 0x1005d20c
extern void		(__fastcall *g_pfnCalcFog)(const LTVector* pPos, uint32* pSpecular);  // 0x1005e1c4 (d3d_draw.cpp)
extern uint32	g_ClipFlags;                            // 0x1005bd0c

extern TexPair	g_TexelSize[];                          // 0x100672a8 (d3d_texture.cpp)
extern TexQueue*	g_GouraudPolyList;              // 0x1005e728

extern QueuedPoly*	d3d_QueuePoly(void* pPoly, void* pList, uint32 nType);  // 0x10007ddb



#define MAX_GOURAUD_VERTS	128
#define FVF_TLVERTEX		(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1)

extern ViewParams		g_ViewParams;                   // 0x1005b790
extern CRenderStateList	g_SavedStates;                  // 0x10069728
extern StructBank		g_DeferredPolyBank;             // 0x1005e1f0
extern StructBank		g_ClipPointBank;                // 0x1005e730
extern TexQueue*		g_LightmapPolyList;             // 0x1005fda0 (drawlightmaps.cpp)
extern uint32			g_nTLVertsUsed;                 // 0x1005e27c
extern uint32			g_nDrawPrimCalls;               // 0x1005c144
extern LTBOOL			g_100638c4;                     // 0x100638c4 (d3d_init.cpp): env maps work
extern uint32			g_bDrawWorldFog;                // 0x1005e798
extern uint32			g_iCurTextureStage;             // 0x100638c0 (d3d_init.cpp)
extern RTexture*		g_pCurTextures[];               // 0x10067270
extern int32			g_CV_FixTJunc;                  // 0x1005dbb4
extern int32			g_CV_Saturate;                  // 0x1005d384
extern int32			g_CV_FogEnable;                 // 0x1005df34
extern CD3DConVar		g_CV_EnvMapWorld;               // 0x10055438
extern CD3DConVar		g_CV_FixSparkleys;              // 0x10055458
extern CD3DConVar		g_CV_LMFullBright;              // 0x100554b8
extern CD3DConVar		g_CV_LMDynamic;                 // 0x1007c220

extern FogColor			g_FogColor;                     // 0x1005dad8

extern void			dd_ConsolePrint(const char* pMsg, ...);                    // 0x10013ade
extern uint32		d3d_GammaRGB(uint8 r, uint8 g, uint8 b);                   // 0x10014340
extern LTBOOL		d3d_DrawPolyFlat(WorldPoly* pPoly);                       // 0x10014b80
extern uint32		d3d_GetWorldFlags();                                       // 0x10009963
extern TLVertex*	d3d_GetTLVerts(uint32 nVerts);                             // 0x1000a0e4
extern void			d3d_DisableTexture(uint32 iStage);                         // 0x1000a22b
extern void			d3d_FlushWorldPieces();                                    // 0x1000ac2b
extern void			d3d_DrawTLPolyTris(TLVertex* pVerts, int nVerts, ViewParams* pParams, uint32 fvf);  // 0x1000acf8
extern LTBOOL		d3d_ClipTLVerts(TLVertex** ppVerts, int* pnVerts, ViewParams* pParams, uint32 flags);  // 0x1000aec6
extern void			d3d_LightSkyPoly(WorldPoly* pPoly, TLVertex* pVerts, uint32 nVerts);  // 0x1001a533 (d3d_draw.cpp)
extern int			d3d_SetTexture(SharedTexture* pTexture, uint32 iStage, uint32 flags);  // 0x100079e4

void d3d_SetupGouraudVerts(TLVertex* pOut, SPolyVertex* pIn, int nVerts);
void d3d_SetupLightmapVerts(TLVertex* pOut, SPolyVertex* pIn, int nVerts);
void d3d_ScaleTexCoords(TLVertex* pVerts, uint32 nVerts);
void d3d_DrawPolyLights(WorldPoly* pPoly, TLVertex* pVerts, int nVerts);     // 0x10023c66

// A polygon's vertices: its T-junction-fixed set when FixTJunc is on (the
// shape of d3d_draw.cpp's 0x10015230).
inline void d3d_GetPolyVerts(WorldPoly* pPoly, SPolyVertex** ppVerts, int* pnVerts)
{
	if (g_CV_FixTJunc)
	{
		*ppVerts = pPoly->m_pTJuncVerts;
		*pnVerts = pPoly->m_nTJuncVerts;
	}
	else
	{
		*ppVerts = pPoly->m_Verts;
		*pnVerts = pPoly->m_nVerts;
	}
}


// ---------------------------------------------------------------------- //
//  Globals.
// ---------------------------------------------------------------------- //
CD3DConVar	g_CV_MultipassGouraud("MultipassGouraud", 1.0f, LTNULL, LTNULL);  // 0x1006b658  $E 0x100238a6/0x100238ab


// ---------------------------------------------------------------------- //
//  0x100238c5
// ---------------------------------------------------------------------- //
void d3d_QueueGouraudPoly(void* pPoly)
{
	d3d_QueuePoly(pPoly, &g_GouraudPolyList, 1)->m_ClipFlags = g_ClipFlags;
}


// ---------------------------------------------------------------------- //
//  0x100238e2 -- a gouraud polygon in passes: the vertex colours
//  modulated onto what the world pass drew (or queued for the world
//  pieces), then the fog colour over it, then the lights.
// ---------------------------------------------------------------------- //
// The pass's own vertex buffer (0x1006b678, 0x2000 bytes); its empty
// destructor is the atexit thunk 0x10024078.
struct GouraudVertBuffer
{
	~GouraudVertBuffer() {}

	TLVertex	m_Verts[MAX_GOURAUD_VERTS * 2];
};

void d3d_DrawMultipassGouraud(WorldPoly* pPoly, LTBOOL bLightmap)
{
	static GouraudVertBuffer s_Buffer;
	SPolyVertex* pPolyVerts;
	TLVertex* pVerts;
	TLVertex* pOut;
	int nVerts;
	LTBOOL bProject, bEnvMap;
	uint32 oldAlphaBlend, oldAlphaFunc, oldZFunc;
	QueuedPoly* pQueued;
	uint32 fogColor;

	bProject = TRUE;
	if (pPoly->m_pSurface->m_pTexture->m_LinkType && g_CV_EnvMapWorld.m_nValue && g_100638c4)
		bEnvMap = TRUE;
	else
		bEnvMap = FALSE;

	d3d_GetPolyVerts(pPoly, &pPolyVerts, &nVerts);

	if (nVerts > MAX_GOURAUD_VERTS)
	{
		dd_ConsolePrint("Error: vertex buffer overflow");
		return;
	}

	pVerts = s_Buffer.m_Verts;
	if (bLightmap)
		d3d_SetupLightmapVerts(pVerts, pPolyVerts, nVerts);
	else
		d3d_SetupGouraudVerts(pVerts, pPolyVerts, nVerts);

	if (g_ClipFlags && !bEnvMap)
	{
		if (!d3d_ClipTLVerts(&pVerts, &nVerts, &g_ViewParams, 0))
			return;

		bProject = FALSE;
	}

	if (!g_CV_LMDynamic.m_nValue)
		d3d_LightSkyPoly(pPoly, pVerts, nVerts);

	if (bProject && !bEnvMap)
	{
		if (!d3d_ClipTLVerts(&pVerts, &nVerts, &g_ViewParams, 0))
			return;
	}

	pOut = d3d_GetTLVerts(nVerts);
	if (!pOut)
		return;

	memcpy(pOut, pVerts, nVerts * sizeof(TLVertex));

	if (d3d_GetWorldFlags())
	{
		pQueued = d3d_QueuePoly(pPoly, (QueuedPoly**)&g_LightmapPolyList, 0);
		pQueued->m_iFirstVert = g_nTLVertsUsed;
		pQueued->m_nVerts = nVerts;
		pQueued->m_ClipFlags = g_ClipFlags;
		pQueued->m_Type = 3;

		d3d_FlushWorldPieces();

		g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, (unsigned long*)&oldAlphaBlend);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
		g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ALPHAFUNC, (unsigned long*)&oldAlphaFunc);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHAFUNC, D3DCMP_ALWAYS);

		if (g_CV_Saturate && bLightmap)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_DESTCOLOR);
		else
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ZERO);

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_SRCCOLOR);
		g_pD3DDevice->GetRenderState(D3DRENDERSTATE_ZFUNC, (unsigned long*)&oldZFunc);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, D3DCMP_EQUAL);
	}

	if (!g_CV_LMFullBright.m_nValue)
	{
		fogColor = d3d_GammaRGB(g_FogColor.m_Color[0], g_FogColor.m_Color[1], g_FogColor.m_Color[2]);
		StateSet fogState(D3DRENDERSTATE_FOGCOLOR, fogColor);

		d3d_DisableTexture(g_iCurTextureStage);
		g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);

		if (bEnvMap)
			d3d_DrawTLPolyTris(pOut, nVerts, &g_ViewParams, FVF_TLVERTEX);
		else
			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, FVF_TLVERTEX, pOut, nVerts, 0);

		if (pPoly->m_pLights)
			d3d_DrawPolyLights(pPoly, pVerts, nVerts);

		g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	}

	if (d3d_GetWorldFlags())
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, oldAlphaBlend);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHAFUNC, oldAlphaFunc);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ZFUNC, oldZFunc);
	}
	else
	{
		pQueued = d3d_QueuePoly(pPoly, (QueuedPoly**)&g_LightmapPolyList, 0);
		pQueued->m_iFirstVert = g_nTLVertsUsed;
		pQueued->m_nVerts = nVerts;
		pQueued->m_ClipFlags = g_ClipFlags;
		pQueued->m_Type = (bLightmap ? 2 : 0) | 1;

		if (g_CV_FixSparkleys.m_nValue)
			d3d_FlushWorldPieces();
	}

	g_nTLVertsUsed += nVerts;
	g_nDrawPrimCalls++;
}


// ---------------------------------------------------------------------- //
//  0x10023c66 -- the dynamic lights on a gouraud polygon: for each, a
//  lightmap drawn into a scratch texture (lmdynamic.cpp) and added over
//  the polygon, its texture coordinates the vertices' world positions
//  projected onto the polygon's lightmap axes.
// ---------------------------------------------------------------------- //

// The profiling counters (TU14: 0x10013fb7, 0x10013fd5, 0x10013fe0).


extern SceneDesc*	g_pSceneDesc;                   // 0x1005c14c (common_draw.cpp)

// lmsurfaces.cpp and lmdynamic.cpp's.
struct LMPoly;
struct LMTextureList;

extern CD3DConVar	g_CV_LMDynamicScale;                // 0x1007c200
extern CD3DConVar	g_CV_LMDynamicSize;                 // 0x1007c640

void	d3d_GetLMAxes(int iBasis, LTVector *pNormal, LTVector *pRight, LTVector *pUp);  // 0x10035860
LTBOOL	d3d_DrawDynamicLM(LMDrawDesc *pDesc, LMPoly *pPoly, LightLink *pLight, float fScale);  // 0x100333c0

void d3d_DrawPolyLights(WorldPoly* pPoly, TLVertex* pVerts, int nVerts)
{
	LightLink *pLight;
	TLVertex *pVert;
	LTVector right, up, vWorld, vDelta;
	float fInvSize;
	LTBOOL bDrawn;
	int i;

	if (!g_CV_LMDynamic.m_nValue)
		return;

	CountAdder cntLights(g_pSceneDesc->m_pLightTicks);

	pPoly->m_LMWidth = (uint8)g_CV_LMDynamicSize.m_nValue;
	pPoly->m_LMHeight = (uint8)g_CV_LMDynamicSize.m_nValue;

	d3d_GetLMAxes((pPoly->m_PageFlags >> 11) & 7, ((LTVector *)pPoly->m_pPlane), &right, &up);

	StateSet alphaBlendState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
	StateSet srcBlendState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE);
	StateSet destBlendState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
	StateSet fogColorState(D3DRENDERSTATE_FOGCOLOR, 0);
	StageStateSet addressState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
	StageStateSet colorOpState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);

	LTMatrix mInvTransform = g_ViewParams.m_mFullTransform.MakeInverse();

	for (pLight = pPoly->m_pLights; pLight; pLight = pLight->m_pNext)
	{
		LMDrawDesc desc;

		if (!desc.Begin((WorldPoly*)pPoly, LTTRUE, 0, 0))
			continue;

		bDrawn = d3d_DrawDynamicLM(&desc, (LMPoly*)pPoly, pLight, g_CV_MultipassGouraud.m_nValue ? 1.0f : 2.0f);
		if (!desc.End(bDrawn) || !bDrawn)
			continue;

		fInvSize = 1.0f / (pLight->m_pLight->GetRadius(pLight->m_pLight) * g_CV_LMDynamicScale.m_fValue);

		pVert = pVerts;
		for (i = nVerts; i; i--)
		{
			mInvTransform.Apply4x4(pVert->m_Vec, vWorld);
			vDelta = vWorld - pLight->m_vPos;

			pVert->tu = right.Dot(vDelta) * fInvSize + 0.5f;
			pVert->tv = up.Dot(vDelta) * fInvSize + 0.5f;
			pVert++;
		}

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, FVF_TLVERTEX, pVerts, nVerts, 0);
		if (g_CV_Saturate)
			g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, FVF_TLVERTEX, pVerts, nVerts, 0);
	}
}


// ---------------------------------------------------------------------- //
//  0x10023f80 / 0x10023ffc -- fill TL vertices from a polygon's. A
//  gouraud polygon takes its colours through the gamma ramps (doubled
//  when Saturate is on), a lightmapped one through the light ramps (its
//  lightmap pass doubles it). AvP2 0x1002329f / 0x1002331b.
// ---------------------------------------------------------------------- //
void d3d_SetupGouraudVerts(TLVertex* pOut, SPolyVertex* pIn, int nVerts)
{
	int i;

	for (i=0; i < nVerts; i++)
	{
		pOut->m_Vec.x = pIn->m_pVec->x;
		pOut->m_Vec.y = pIn->m_pVec->y;
		pOut->m_Vec.z = pIn->m_pVec->z;
		pOut->m_Color[2] = g_GammaTableR[pIn->m_Color[2]];
		pOut->m_Color[1] = g_GammaTableG[pIn->m_Color[1]];
		pOut->m_Color[0] = g_GammaTableB[pIn->m_Color[0]];
		pOut->m_Color[3] = g_VertexAlpha;
		g_pfnCalcFog(&pOut->m_Vec, &pOut->specular);
		pOut->SetTCoords(pIn->m_U, pIn->m_V);
		pIn++;
		pOut++;
	}
}

void d3d_SetupLightmapVerts(TLVertex* pOut, SPolyVertex* pIn, int nVerts)
{
	int i;

	for (i=0; i < nVerts; i++)
	{
		pOut->m_Vec.x = pIn->m_pVec->x;
		pOut->m_Vec.y = pIn->m_pVec->y;
		pOut->m_Vec.z = pIn->m_pVec->z;
		pOut->m_Color[2] = g_LightTableR[pIn->m_Color[2]];
		pOut->m_Color[1] = g_LightTableG[pIn->m_Color[1]];
		pOut->m_Color[0] = g_LightTableB[pIn->m_Color[0]];
		pOut->m_Color[3] = g_VertexAlpha;
		g_pfnCalcFog(&pOut->m_Vec, &pOut->specular);
		pOut->SetTCoords(pIn->m_U, pIn->m_V);
		pIn++;
		pOut++;
	}
}


// ---------------------------------------------------------------------- //
//  0x10024079 -- a gouraud polygon, drawn now: textured, or flat when the
//  texture will not bind; a translucent texture gets a second, additive
//  pass when the world is fogged.
// ---------------------------------------------------------------------- //
void d3d_DrawGouraudPoly(WorldPoly* pPoly)
{
	TLVertex verts[MAX_GOURAUD_VERTS];
	TLVertex* pVerts;
	TLVertex* pVert;
	SPolyVertex* pPolyVerts;
	int nVerts, i;
	CRenderStateList* pStateList;
	uint8 color[4];

	if (pPoly->m_pLights && g_CV_LMDynamic.m_nValue)
	{
		d3d_DrawMultipassGouraud(pPoly, FALSE);
		return;
	}

	d3d_GetPolyVerts(pPoly, &pPolyVerts, &nVerts);

	if (nVerts > MAX_GOURAUD_VERTS)
	{
		dd_ConsolePrint("Error: vertex buffer overflow");
		return;
	}

	pVerts = verts;
	d3d_SetupGouraudVerts(verts, pPolyVerts, nVerts);

	if (!g_CV_LMDynamic.m_nValue)
		d3d_LightSkyPoly(pPoly, pVerts, nVerts);

	if (!d3d_ClipTLVerts(&pVerts, &nVerts, &g_ViewParams, 0))
		return;

	if (!d3d_SetTexture(pPoly->m_pSurface->m_pTexture, g_iCurTextureStage, 0))
	{
		d3d_DrawPolyFlat(pPoly);
		return;
	}

	d3d_ScaleTexCoords(pVerts, nVerts);

	if (g_pCurTextures[g_iCurTextureStage]->IsTranslucent() && g_bDrawWorldFog)
	{
		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, FVF_TLVERTEX, pVerts, nVerts, 0);

		if (g_CV_FogEnable)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, FALSE);

		color[3] = 0xFF;
		color[2] = g_LightTableR[255];
		color[1] = g_LightTableG[255];
		color[0] = g_LightTableB[255];
		pVert = pVerts;
		for (i=nVerts; i; i--)
		{
			*(uint32*)pVert->m_Color = *(uint32*)color;
			pVert++;
		}

		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, FVF_TLVERTEX, pVerts, nVerts, 0);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);

		if (g_CV_FogEnable)
			g_pD3DDevice->SetRenderState(D3DRENDERSTATE_FOGENABLE, TRUE);
	}
	else
	{
		pStateList = pPoly->m_pSurface->m_pTexture->m_pStateList;
		if (pStateList)
			g_SavedStates.Apply(pStateList, 0);

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, FVF_TLVERTEX, pVerts, nVerts, 0);
		g_SavedStates.Restore();
	}

	g_nDrawPrimCalls++;
}


// ---------------------------------------------------------------------- //
//  0x1002426c -- scale texture coordinates to the bound texture's texels.
// ---------------------------------------------------------------------- //
void d3d_ScaleTexCoords(TLVertex* pVerts, uint32 nVerts)
{
	float tu, tv;

	while (nVerts--)
	{
		tu = pVerts->tu;
		tv = pVerts->tv;
		pVerts->SetTCoords(tu * g_TexelSize[0].u, tv * g_TexelSize[0].v);
		pVerts++;
	}
}


// ---------------------------------------------------------------------- //
//  0x1002429c
// ---------------------------------------------------------------------- //
void d3d_SetGouraudBlend(LTBOOL bAdditive)
{
	if (!bAdditive)
	{
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
	}
}


// ---------------------------------------------------------------------- //
//  0x100242c2 -- draw the gouraud queue, a texture at a time.
// ---------------------------------------------------------------------- //
static void d3d_DrawGouraudList(QueuedPoly* pList);

void d3d_FlushGouraudPolies()
{
	TexQueue *pCur, *pNext;

	for (pCur = g_GouraudPolyList; pCur; pCur = pNext)
	{
		pNext = pCur->m_pNext;
		d3d_DrawGouraudList(pCur->m_pPolys);
		pCur->m_pTexture->m_Queues[1] = LTNULL;
		sb_Free(&g_ClipPointBank, pCur);
	}

	g_GouraudPolyList = LTNULL;
}


// ---------------------------------------------------------------------- //
//  0x1002430a
// ---------------------------------------------------------------------- //
void d3d_DrawGouraudEnvMap(WorldPoly* pPoly);
void d3d_DrawGouraudDetail(WorldPoly* pPoly);

static void d3d_DrawGouraudList(QueuedPoly* pList)
{
	QueuedPoly *pCur, *pNext;
	SharedTexture* pTexture;

	for (pCur = pList; pCur; pCur = pNext)
	{
		pNext = pCur->m_pNext;
		g_ClipFlags = pCur->m_ClipFlags;

		if (g_CV_MultipassGouraud.m_nValue)
		{
			d3d_DrawMultipassGouraud(pCur->m_pPoly, TRUE);
		}
		else
		{
			pTexture = pCur->m_pPoly->m_pSurface->m_pTexture;
			if (g_100638c4 && pTexture && pTexture->m_pLinkedTexture)
			{
				if (pTexture->m_LinkType)
					d3d_DrawGouraudEnvMap(pCur->m_pPoly);
				else
					d3d_DrawGouraudDetail(pCur->m_pPoly);
			}
			else
			{
				d3d_DrawGouraudPoly(pCur->m_pPoly);
			}
		}

		sb_Free(&g_DeferredPolyBank, pCur);
	}
}


// ---------------------------------------------------------------------- //
//  0x1002438e -- queue the polygon's vertices for the world pieces' pass.
// ---------------------------------------------------------------------- //
void d3d_DrawGouraudEnvMap(WorldPoly* pPoly)
{
	SPolyVertex* pPolyVerts;
	TLVertex* pVerts;
	int nVerts;
	QueuedPoly* pQueued;

	if (pPoly->m_pLights && g_CV_LMDynamic.m_nValue)
	{
		d3d_DrawMultipassGouraud(pPoly, FALSE);
		return;
	}

	if (!g_CV_EnvMapWorld.m_nValue)
		d3d_DrawGouraudPoly(pPoly);

	d3d_GetPolyVerts(pPoly, &pPolyVerts, &nVerts);

	pVerts = d3d_GetTLVerts(nVerts);
	if (!pVerts)
		return;

	d3d_SetupGouraudVerts(pVerts, pPolyVerts, nVerts);

	if (!g_CV_LMDynamic.m_nValue)
		d3d_LightSkyPoly(pPoly, pVerts, nVerts);

	pQueued = d3d_QueuePoly(pPoly, (QueuedPoly**)&g_LightmapPolyList, 0);
	pQueued->m_iFirstVert = g_nTLVertsUsed;
	pQueued->m_nVerts = nVerts;
	pQueued->m_ClipFlags = g_ClipFlags;
	pQueued->m_Type = 4;

	g_nTLVertsUsed += nVerts;
	g_nDrawPrimCalls++;
}


// ---------------------------------------------------------------------- //
//  0x10024443 -- the same, clipped here first.
// ---------------------------------------------------------------------- //
void d3d_DrawGouraudDetail(WorldPoly* pPoly)
{
	TLVertex verts[MAX_GOURAUD_VERTS];
	TLVertex* pVerts;
	SPolyVertex* pPolyVerts;
	TLVertex* pOut;
	int nVerts;
	QueuedPoly* pQueued;

	if (pPoly->m_pLights && g_CV_LMDynamic.m_nValue)
	{
		d3d_DrawMultipassGouraud(pPoly, FALSE);
		return;
	}

	d3d_GetPolyVerts(pPoly, &pPolyVerts, &nVerts);

	d3d_SetupGouraudVerts(verts, pPolyVerts, nVerts);

	pVerts = verts;
	if (!g_CV_LMDynamic.m_nValue)
		d3d_LightSkyPoly(pPoly, verts, nVerts);

	if (!d3d_ClipTLVerts(&pVerts, &nVerts, &g_ViewParams, 0))
		return;

	pOut = d3d_GetTLVerts(nVerts);
	if (!pOut)
		return;

	memcpy(pOut, pVerts, nVerts * sizeof(TLVertex));

	pQueued = d3d_QueuePoly(pPoly, (QueuedPoly**)&g_LightmapPolyList, 0);
	pQueued->m_iFirstVert = g_nTLVertsUsed;
	pQueued->m_nVerts = nVerts;
	pQueued->m_ClipFlags = 0;
	pQueued->m_Type = 4;

	g_nTLVertsUsed += nVerts;
	g_nDrawPrimCalls++;
}
