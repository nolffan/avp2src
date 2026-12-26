// *********************************************************************** //
//
//  ph/drawmodel_clip.cpp -- Primal Hunt's d3d.ren, TU04:
//  0x10007930..0x10008c72, /O1.
//
//  World polygon drawing: the deferred polygons, texture binding, the
//  lightmapped polygon draw and its clipper, which is ph/d3d_clip.h's
//  ClipPoly over the 40-byte vertex (its out-of-line copies are this
//  object's: ClipPoly<ClipVert2> 0x10008779, ClipNear and ClipLeft
//  0x10008895, 0x100089cc, the edge functions 0x10008b01..0x10008c72).
//  The name is the map's guess.
//
//  The SDK and StdLith inlines this object calls out of line are its
//  COMDATs: sb_Allocate (0x10007e36), LTMatrix::Inverse (0x10008197),
//  LTMatrix::Apply4x4 (0x1000832e), _CVector::MagSqr (0x100085d3),
//  MatVMul_InPlace_H (0x1000868d), with a counter adder's destructor
//  (0x100083ae), each after the first function to use it.
//
//  The lightmapped polygon (0x10007b41) draws through the light tables
//  and the screen-scale terms, its dynamic lights either as vertex
//  colours (0x100083ec, LMDynamic off) or as small additive lightmap
//  textures (0x10007e5d, which brings Inverse, Apply4x4 and the counter
//  adder's destructor). g_fScreenScale*/g_fScreenCenter* are ordinary
//  globals: drawlightmaps.cpp (TU40) reads them.
//
//  Near, and why:
//    * 0x10007b41: size-exact; the fog StateSet and pVerts trade stack
//      slots (-0x14/-0xc), and the final g_nTLVertsUsed add uses eax for
//      retail's edx. No declaration order or scope moved the slots.
//    * 0x10007e5d: size-exact; the second dot product's term order
//      (up.y, up.z, up.x in retail), cl 8966's choice.
//    * 0x100079e4 (d3d_SetTexture): size-exact; retail tail-merges the two
//      d3d_SetTextureDirect calls into one block after the create path.
//
// *********************************************************************** //

#include <d3d.h>
#include <math.h>

#include "ltbasedefs.h"
#include "..\..\LT2\lithshared\stdlith\struct_bank.h"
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
#include "renderstruct.h"
#include "stateset.h"
// Not used below, but wanted: VC6 orders registers and x87 additions by the
// set of declarations a unit has seen, and without this one the clipping
// functions lose the bytes they had.
#include "findobjinfo.h"


// The render context's projection, and the texture size the half-texel
// offsets are scaled for.


// A lightmapped polygon deferred until the end of the frame.
struct DeferredPiece
{
	WorldPoly* m_pPiece;                                   // +0x00
	uint8       m_pad_04[0x0c - 0x04];
	uint32      m_ClipFlags;                                // +0x0c
	DeferredPiece* m_pNext;                                 // +0x10
};

extern RenderContext*   g_pRenderContext;                   // 0x1005b778
extern TexPair          g_TexelSize[];                      // 0x100672a8
extern uint32           g_TextureStage;                     // 0x100622d0
extern uint32           g_iCurTextureStage;                 // 0x100638c0
extern uint32           g_ClipFlags;                        // 0x1005bd0c
extern StructBank       g_DeferredPolyBank;                 // 0x1005e1f0

int     d3d_SetTexture(SharedTexture* pTexture, uint32 iStage, uint32 iLOD); // 0x100079e4
void    d3d_DrawDeferredPiece(WorldPoly* pPoly);           // 0x10007b41

float                   g_fScreenScaleX;                    // 0x10052bd8
float                   g_fScreenScaleY;                    // 0x10052bdc
float                   g_fScreenCenterX;                   // 0x10053fe0
float                   g_fScreenCenterY;                   // 0x10053fe4
static DeferredPiece*   g_pDeferredPieces;                  // 0x10053fe8


// 0x10007930
void d3d_SetupScreenScale()
{
	if (g_pRenderContext)
	{
		g_fScreenScaleX = 1.0f / g_pRenderContext->m_fWidth * g_TexelSize[g_TextureStage].u;
		g_fScreenScaleY = 1.0f / g_pRenderContext->m_fHeight * g_TexelSize[g_TextureStage].v;
		*(uint32*)&g_fScreenCenterX = *(uint32*)&g_pRenderContext->m_fCenterX;
		*(uint32*)&g_fScreenCenterY = *(uint32*)&g_pRenderContext->m_fCenterY;
	}
}

// 0x10007976 -- draw the deferred pieces and free them.
void d3d_DrawDeferredPieces()
{
	DeferredPiece *pCur, *pNext;

	if (!g_pDeferredPieces)
		return;

	d3d_SetTexture(g_pRenderContext->m_pTexture, g_iCurTextureStage, 0);
	d3d_SetupScreenScale();

	pCur = g_pDeferredPieces;
	while (pCur)
	{
		pNext = pCur->m_pNext;
		g_ClipFlags = pCur->m_ClipFlags;
		d3d_DrawDeferredPiece(pCur->m_pPiece);
		sb_Free(&g_DeferredPolyBank, pCur);
		pCur = pNext;
	}

	g_pDeferredPieces = LTNULL;
}


// ----------------------------------------------------------------------- //
//  Texture binding.
// ----------------------------------------------------------------------- //


extern RenderStruct*        g_pStruct;                      // 0x1005df08
extern LPDIRECT3DDEVICE7    g_pD3DDevice;                   // 0x100638c8
extern LTLink               g_RTextures;                    // 0x10068300
extern RTexture*            g_pCurTextures[];               // 0x10067270
extern uint16               g_CurFrameCode;                 // 0x1005d238
extern uint16               g_CurTextureFrameCode;          // 0x1005d250
extern uint32               g_nTextureChanges;              // 0x1005d22c

RTexture* d3d_CreateRenderTexture(SharedTexture* pTexture, uint32 iStage,
                                  LTBOOL bStageCopy);       // 0x10020cd0
void d3d_SetTextureDirect(RTexture* pTexture);              // 0x10007a89

// A texture's copy for a stage (d3d_matrix.cpp's d3d_GetStageTexture).
inline RTexture* d3d_FindStageTexture(RTexture* pTexture, uint8 iStage)
{
	while (pTexture)
	{
		if (pTexture->m_Stage == (uint16)iStage)
			return pTexture;

		pTexture = pTexture->m_pNext;
	}

	return LTNULL;
}

// 0x100079e4 -- bind a shared texture to a stage at a mip level: its copy
// for that stage, made (and chained to the others) if there is none yet.
int d3d_SetTexture(SharedTexture* pTexture, uint32 iStage, uint32 iLOD)
{
	RTexture *pRenderData, *pCur;

	if (!pTexture)
		return LTFALSE;

	pRenderData = pTexture->m_pRenderData;
	pTexture->m_FrameCode = g_CurTextureFrameCode;

	pCur = LTNULL;
	if (pRenderData)
		pCur = d3d_FindStageTexture(pRenderData, (uint8)iStage);

	if (!pCur || pCur != g_pCurTextures[iStage])
	{
		if (!pCur)
		{
			pRenderData = pTexture->m_pRenderData;
			if (pRenderData)
			{
				pCur = d3d_CreateRenderTexture(pTexture, iStage, LTTRUE);
				if (!pCur)
					return LTFALSE;

				pCur->m_pNext = pRenderData->m_pNext;
				pRenderData->m_pNext = pCur;
			}
			else
			{
				pCur = d3d_CreateRenderTexture(pTexture, iStage, LTFALSE);
				if (!pCur)
					return LTFALSE;
			}
		}

		d3d_SetTextureDirect(pCur);
	}

	if (pCur->m_LOD != iLOD)
	{
		pCur->m_pSurface->SetLOD(iLOD);
		pCur->m_LOD = (uint16)iLOD;
	}

	return LTTRUE;
}

// 0x10007a89 -- put a texture on its stage: first use this frame moves it
// to the end of the texture list (most recently used) and counts its
// memory.
void d3d_SetTextureDirect(RTexture* pTexture)
{
	g_pCurTextures[pTexture->m_Stage] = pTexture;

	if (pTexture->m_FrameCode != g_CurFrameCode)
	{
		dl_Remove(&pTexture->m_Link);
		dl_Insert(g_RTextures.m_pPrev, &pTexture->m_Link);
		g_pStruct->m_TextureMemoryUsed += pTexture->m_MemoryUse;
		pTexture->m_FrameCode = g_CurFrameCode;
	}

	g_pD3DDevice->SetTexture(pTexture->m_Stage & 0xFF, pTexture->m_pSurface);
	if (pTexture->m_AlphaRef)
		g_pD3DDevice->SetRenderState(D3DRENDERSTATE_ALPHAREF, pTexture->m_AlphaRef);

	g_TexelSize[pTexture->m_Stage].Init(pTexture->m_fInvWidth, pTexture->m_fInvHeight);
	g_nTextureChanges++;
}


// ----------------------------------------------------------------------- //
//  The lightmapped polygon.
// ----------------------------------------------------------------------- //

#define MAX_LMPOLY_VERTS    128
#define FVF_TLVERTEX        (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1)

extern uint8            g_LightTableR[256];                 // 0x1005fa9c
extern uint8            g_LightTableG[256];                 // 0x1005fb9c
extern uint8            g_LightTableB[256];                 // 0x1005fc9c
extern uint8            g_VertexAlpha;                      // 0x1005d20c
extern void             (__fastcall *g_pfnCalcFog)(const LTVector* pPos, uint32* pSpecular);  // 0x1005e1c4 (d3d_draw.cpp)
extern FogColor         g_FogColor;                         // 0x1005dad8
extern int32            g_CV_FixTJunc;                      // 0x1005dbb4
extern int32            g_CV_Saturate;                      // 0x1005d384
extern CD3DConVar       g_CV_LMDynamic;                     // 0x1007c220
extern CD3DConVar       g_CV_LMDynamicScale;                // 0x1007c200
extern CD3DConVar       g_CV_LMDynamicSize;                 // 0x1007c640
extern ViewParams     g_ViewParams;                     // 0x1005b790
extern CD3DConVar       g_CV_UseD3DClip;                    // 0x100622b0 (d3d_init.cpp)

#include "d3d_clip.h"

extern CRenderStateList g_SavedStates;                      // 0x10069728
extern TexQueue*        g_LightmapPolyList;                 // 0x1005fda0 (drawlightmaps.cpp)
extern uint32           g_nTLVertsUsed;                     // 0x1005e27c
extern uint32           g_nTLVertPool;                      // 0x1005fe00
extern TLVertex*        g_TLVertPool;                       // 0x1005e294
extern uint32           g_nDrawPrimCalls;                   // 0x1005c144
extern uint32           g_nSkyLightsApplied;                // 0x1005c164

void        dd_ConsolePrint(const char* pMsg, ...);         // 0x10013ade
uint32      d3d_GammaRGB(uint8 r, uint8 g, uint8 b);        // 0x10014340
LTBOOL      d3d_GrowTLVertPool(uint32 nWanted);             // 0x10014900
QueuedPoly* d3d_QueuePoly(void* pPoly, void* pList, uint32 nType); // 0x10007ddb
void        d3d_DrawLMPolyLights(WorldPoly* pPoly, TLVertex* pVerts, uint32 nVerts); // 0x10007e5d
void        d3d_LightLMPoly(WorldPoly* pPoly, ClipVert2* pVerts, uint32 nVerts);    // 0x100083ec
LTBOOL      d3d_ClipLMVerts(ClipVert2** ppVerts, int32* pnVerts, ViewParams* pContext, uint32 flags); // 0x100085f2

// 0x10007b41 -- draw a lightmapped polygon: its vertices lit through the
// light tables, the second texture coordinates (the lightmap page's) from
// the screen-scale terms, clipped and drawn with the fog colour, then its
// dynamic lights; and queued for the lightmap pass, which draws the
// polygon's own texture coordinates.
void d3d_DrawDeferredPiece(WorldPoly* pPoly)
{
	int32 nVerts, i;
	ClipVert2* pVerts;
	ClipVert2 verts[MAX_LMPOLY_VERTS];
	ClipVert2* pVert;
	SPolyVertex* pPolyVerts;
	LTVector* pVec;
	uint32 n;
	TLVertex *pOut, *pTL;
	QueuedPoly* pQueued;
	CRenderStateList* pStateList;

	if (g_CV_FixTJunc)
	{
		pPolyVerts = pPoly->m_pTJuncVerts;
		nVerts = pPoly->m_nTJuncVerts;
	}
	else
	{
		pPolyVerts = pPoly->m_Verts;
		nVerts = pPoly->m_nVerts;
	}

	if (nVerts > MAX_LMPOLY_VERTS)
	{
		dd_ConsolePrint("Error: vertex buffer overflow");
		return;
	}

	StateSet fogState(D3DRENDERSTATE_FOGCOLOR, d3d_GammaRGB(g_FogColor.m_Color[0], g_FogColor.m_Color[1], g_FogColor.m_Color[2]));

	pVert = verts;
	for (i = nVerts; i > 0; i--)
	{
		pVec = pPolyVerts->m_pVec;
		pVert->m_vPos.x = pVec->x;
		pVert->m_vPos.y = pVec->y;
		pVert->m_vPos.z = pVec->z;
		pVert->m_Diffuse.m_b[2] = g_LightTableR[pPolyVerts->m_Color[2]];
		pVert->m_Diffuse.m_b[1] = g_LightTableG[pPolyVerts->m_Color[1]];
		pVert->m_Diffuse.m_b[0] = g_LightTableB[pPolyVerts->m_Color[0]];
		pVert->m_Diffuse.m_b[3] = g_VertexAlpha;
		g_pfnCalcFog((const LTVector*)pVert, &pVert->m_Specular.m_n);
		pVert->SetUV((pVec->x + g_fScreenCenterX) * g_fScreenScaleX,
		             (pVec->z + g_fScreenCenterY) * g_fScreenScaleY);
		pVert->m_fU2 = pPolyVerts->m_U;
		pVert->m_fV2 = pPolyVerts->m_V;
		pPolyVerts++;
		pVert++;
	}

	pVerts = verts;
	if (!g_CV_LMDynamic.m_nValue)
		d3d_LightLMPoly(pPoly, pVerts, nVerts);

	if (!d3d_ClipLMVerts(&pVerts, &nVerts, &g_ViewParams, 0))
		return;

	if (g_nTLVertsUsed + nVerts > g_nTLVertPool)
	{
		if (!d3d_GrowTLVertPool(g_nTLVertPool + nVerts + 1500))
			return;
	}

	pOut = &g_TLVertPool[g_nTLVertsUsed];
	pVert = pVerts;
	pTL = pOut;
	for (i = nVerts; i; i--)
	{
		*pTL = *(TLVertex*)pVert;
		pTL++;
		pVert++;
	}

	g_SavedStates.Restore();
	pStateList = g_pRenderContext->m_pTexture->m_pStateList;
	if (pStateList)
		g_SavedStates.Apply(pStateList, g_iCurTextureStage);

	g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, FVF_TLVERTEX, pOut, nVerts, 0);
	g_SavedStates.Restore();

	if (pPoly->m_pLights)
		d3d_DrawLMPolyLights(pPoly, pOut, nVerts);

	pQueued = d3d_QueuePoly(pPoly, (QueuedPoly**)&g_LightmapPolyList, 0);
	pQueued->m_iFirstVert = g_nTLVertsUsed;
	pQueued->m_nVerts = nVerts;
	pQueued->m_ClipFlags = g_ClipFlags;
	pQueued->m_Type = 3;

	pVert = pVerts;
	pTL = pOut;
	for (n = nVerts; n; n--)
	{
		pTL->tu = pVert->m_fU2;
		pTL->tv = pVert->m_fV2;
		pTL++;
		pVert++;
	}

	g_nTLVertsUsed += nVerts;
	g_nDrawPrimCalls++;
}


// ----------------------------------------------------------------------- //
//  Polygon queues.
// ----------------------------------------------------------------------- //

struct QueueSurface
{
	uint8       m_pad_00[0x2c];                             // +0x00
	SharedTexture* m_pTexture;                               // +0x2c
};

struct QueuePolyHdr
{
	uint8       m_pad_00[0x2c];                             // +0x00
	QueueSurface* m_pSurface;                               // +0x2c
};

extern StructBank       g_ClipPointBank;                    // 0x1005e730

// 0x10007ddb -- queue a polygon on its texture's queue of that kind,
// starting the queue (and chaining it on pList) on the texture's first.
QueuedPoly* d3d_QueuePoly(void* pPoly, void* pList, uint32 nType)
{
	SharedTexture* pTexture = ((QueuePolyHdr*)pPoly)->m_pSurface->m_pTexture;
	TexQueue** ppQueue = &pTexture->m_Queues[nType];
	TexQueue* pQueue = *ppQueue;
	QueuedPoly* pQueued;

	if (!pQueue)
	{
		pQueue = (TexQueue*)sb_Allocate(&g_ClipPointBank);
		pQueue->m_pTexture = pTexture;
		*ppQueue = pQueue;
		pQueue->m_pPolys = LTNULL;
		pQueue->m_pNext = *(TexQueue**)pList;
		*(TexQueue**)pList = pQueue;
	}

	pQueued = (QueuedPoly*)sb_Allocate(&g_DeferredPolyBank);
	pQueued->m_pNext = pQueue->m_pPolys;
	pQueue->m_pPolys = pQueued;
	pQueued->m_pPoly = (WorldPoly*)pPoly;
	return pQueued;
}

// ----------------------------------------------------------------------- //
//  A lightmapped polygon's dynamic lights.
// ----------------------------------------------------------------------- //

// The profiling counters (TU14: 0x10013fb7, 0x10013fd5, 0x10013fe0).


extern SceneDesc*       g_pSceneDesc;                       // 0x1005c14c

struct LMPoly;
struct LMTextureList;

void    d3d_GetLMAxes(int iBasis, LTVector* pNormal, LTVector* pRight, LTVector* pUp); // 0x10035860
LTBOOL  d3d_DrawDynamicLM(LMDrawDesc* pDesc, LMPoly* pPoly, LightLink* pLight, float fScale); // 0x100333c0

// 0x10007e5d -- add a lightmapped polygon's dynamic lights: each light's
// falloff is drawn into a small lightmap texture, which is added over the
// polygon with texture coordinates from the polygon's lightmap axes.
void d3d_DrawLMPolyLights(WorldPoly* pPoly, TLVertex* pVerts, uint32 nVerts)
{
	LightLink* pLight;
	LTVector right, up, vPos, vLightPos, vDelta;
	LTMatrix mInvTransform;
	uint32 oldAddress;
	LTBOOL bChanged;
	float fScale;
	TLVertex* pVert;
	uint32 i;

	if (!g_CV_LMDynamic.m_nValue)
		return;

	CountAdder cntLights(g_pSceneDesc->m_pLightTicks);

	pPoly->m_LMWidth = (uint8)g_CV_LMDynamicSize.m_nValue;
	pPoly->m_LMHeight = (uint8)g_CV_LMDynamicSize.m_nValue;
	d3d_GetLMAxes((pPoly->m_PageFlags >> 11) & 7, &((RenderPlane *)pPoly->m_pPlane)->m_Normal, &right, &up);

	StateSet blendState(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
	StateSet srcState(D3DRENDERSTATE_SRCBLEND, D3DBLEND_ONE);
	StateSet destState(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
	StateSet fogState(D3DRENDERSTATE_FOGCOLOR, 0);

	g_pD3DDevice->GetTextureStageState(0, D3DTSS_ADDRESS, (unsigned long*)&oldAddress);
	g_pD3DDevice->SetTextureStageState(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
	g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);

	mInvTransform = g_ViewParams.m_mFullTransform.MakeInverse();

	for (pLight = pPoly->m_pLights; pLight; pLight = pLight->m_pNext)
	{
		LMDrawDesc desc;

		if (!desc.Begin((WorldPoly*)pPoly, TRUE, 0, 0))
			continue;

		bChanged = d3d_DrawDynamicLM(&desc, (LMPoly*)pPoly, pLight, 1.0f);
		if (!desc.End(bChanged) || !bChanged)
			continue;

		fScale = 1.0f / (pLight->m_pLight->GetRadius(pLight->m_pLight) * g_CV_LMDynamicScale.m_fValue);

		pVert = pVerts;
		for (i = nVerts; i; i--)
		{
			mInvTransform.Apply4x4(pVert->m_Vec, vPos);
			vLightPos = pLight->m_vPos;
			vDelta = vPos - vLightPos;

			pVert->tu = right.Dot(vDelta) * fScale + 0.5f;
			pVert->tv = vDelta.Dot(up) * fScale + 0.5f;
			pVert++;
		}

		g_pD3DDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, FVF_TLVERTEX, pVerts, nVerts, 0);
	}

	g_pD3DDevice->SetTextureStageState(0, D3DTSS_ADDRESS, oldAddress);
	g_pD3DDevice->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	d3d_SetTexture(g_pRenderContext->m_pTexture, g_iCurTextureStage, 0);
}

// 0x100083bf -- the lightmapped polygon draw (g_pfnDrawLightmapPoly): the
// polygon is kept, with the clip flags, for d3d_DrawDeferredPieces.
void d3d_DrawLightmapPoly(WorldPoly* pPoly)
{
	DeferredPiece* pDeferred;

	pDeferred = (DeferredPiece*)sb_Allocate(&g_DeferredPolyBank);
	if (pDeferred)
	{
		pDeferred->m_ClipFlags = g_ClipFlags;
		pDeferred->m_pNext = g_pDeferredPieces;
		g_pDeferredPieces = pDeferred;
		pDeferred->m_pPiece = pPoly;
	}
}

// 0x100083ec -- add the dynamic lights touching a lightmapped polygon to
// its vertices' colours (LMDynamic off).
//
// RETAIL BUG: it lights pPoly->m_nVerts vertices and ignores nVerts, the
// count the caller filled (the T-junction vertex count when FixTJunc is
// set), as d3d_skyobjects.cpp's d3d_LightSkyPoly does.
void d3d_LightLMPoly(WorldPoly* pPoly, ClipVert2* pVerts, uint32 nVerts)
{
	LightLink* pLink;
	DynamicLight* pLight;
	LTVector vLightPos, vDelta;
	RenderPlane* pPlane;
	float r, g, b, fDist, fRadiusSqr, fInvRadius, fDistSqr, fScale;
	int32 newR, newG, newB;
	uint32 i;
	ClipVert2* pVert;

	for (pLink = pPoly->m_pLights; pLink; pLink = pLink->m_pNext)
	{
		pLight = pLink->m_pLight;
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

		if (fDist >= pLight->m_LightRadius)
			continue;

		fRadiusSqr = pLight->m_LightRadius * pLight->m_LightRadius;
		fInvRadius = 1.0f / pLight->m_LightRadius;

		pVert = pVerts;
		for (i = pPoly->m_nVerts; i > 0; i--)
		{
			VEC_SUB(vDelta, pVert->m_vPos, vLightPos);
			fDistSqr = vDelta.MagSqr();
			if (fDistSqr < fRadiusSqr)
			{
				fDist = (float)sqrt(fDistSqr);
				fScale = 1.0f - fDist * fInvRadius;

				newR = (int32)(fScale * r) + pVert->m_Diffuse.m_b[2];
				newG = (int32)(fScale * g) + pVert->m_Diffuse.m_b[1];
				newB = (int32)(fScale * b) + pVert->m_Diffuse.m_b[0];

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

				pVert->m_Diffuse.m_b[2] = (uint8)newR;
				pVert->m_Diffuse.m_b[1] = (uint8)newG;
				pVert->m_Diffuse.m_b[0] = (uint8)newB;
			}

			pVert++;
		}
	}
}

// ----------------------------------------------------------------------- //
//  The lightmapped polygons' vertices: transformed and projected, or
//  taken to view space, clipped and then projected.
// ----------------------------------------------------------------------- //


void d3d_ProjectTLVert(TLVertex* pVert, ViewParams* pParams); // 0x1002739d

// 0x10008719 -- a vertex into view space (d3d_skyobjects.cpp calls this
// copy).
inline void d3d_TransformToCamera(TLVertex* pVert, LTMatrix* pMat)
{
	float x = pMat->m[0][0]*pVert->m_Vec.x + pMat->m[0][1]*pVert->m_Vec.y + pMat->m[0][2]*pVert->m_Vec.z + pMat->m[0][3];
	float y = pMat->m[1][0]*pVert->m_Vec.x + pMat->m[1][1]*pVert->m_Vec.y + pMat->m[1][2]*pVert->m_Vec.z + pMat->m[1][3];
	float z = pMat->m[2][0]*pVert->m_Vec.x + pMat->m[2][1]*pVert->m_Vec.y + pMat->m[2][2]*pVert->m_Vec.z + pMat->m[2][3];

	pVert->m_Vec.z = z;
	pVert->m_Vec.x = x;
	pVert->m_Vec.y = y;
}

// 0x100085f2 -- with nothing to clip against, the vertices go straight
// through the full transform; otherwise to view space, through the
// clipper and then projected.
LTBOOL d3d_ClipLMVerts(ClipVert2** ppVerts, int32* pnVerts, ViewParams* pContext, uint32 flags)
{
	ClipVert2* pVert;
	int32 nVerts;

	if (!g_ClipFlags)
	{
		pVert = *ppVerts;
		for (nVerts = *pnVerts; nVerts; nVerts--)
		{
			pVert->m_fRHW = MatVMul_InPlace_H(&pContext->m_mFullTransform, &pVert->m_vPos);
			pVert++;
		}
		return LTTRUE;
	}

	pVert = *ppVerts;
	for (nVerts = *pnVerts; nVerts; nVerts--)
	{
		d3d_TransformToCamera((TLVertex*)pVert, &pContext->m_mWorldToCamera);
		pVert++;
	}

	if (!ClipPoly(g_ClipFlags, ppVerts, pnVerts))
		return LTFALSE;

	pVert = *ppVerts;
	for (nVerts = *pnVerts; nVerts; nVerts--)
	{
		d3d_ProjectTLVert((TLVertex*)pVert, (ViewParams*)pContext);
		pVert++;
	}

	return LTTRUE;
}


// The out-of-line transform the /O2 files call (d3d_draw.cpp,
// drawmodelshadows.cpp, drawmodel_env.cpp): ltmatrix.h's
// MatVMul_InPlace_H, written once here, which the link folds with the
// inline's out-of-line copy (0x1000868d).
float d3d_MatVMul_InPlace_H(LTMatrix* pMat, LTVector* pSrc)
{
	float one_over_w = 1.0f / (pMat->m[3][0]*pSrc->x + pMat->m[3][1]*pSrc->y + pMat->m[3][2]*pSrc->z + pMat->m[3][3]);
	LTVector temp;

	temp.x = one_over_w * (pMat->m[0][0]*pSrc->x + pMat->m[0][1]*pSrc->y + pMat->m[0][2]*pSrc->z + pMat->m[0][3]);
	temp.y = one_over_w * (pMat->m[1][0]*pSrc->x + pMat->m[1][1]*pSrc->y + pMat->m[1][2]*pSrc->z + pMat->m[1][3]);
	temp.z = one_over_w * (pMat->m[2][0]*pSrc->x + pMat->m[2][1]*pSrc->y + pMat->m[2][2]*pSrc->z + pMat->m[2][3]);

	*pSrc = temp;
	return one_over_w;
}
