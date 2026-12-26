// *********************************************************************** //
//  ph/drawmodel_env.cpp -- Primal Hunt's d3d.ren, TU26 (0x10024ec0..0x10025e6c), /O1.
//
//  Model drawing: the ModelSpecular and ModelTexture console variables,
//  the environment-map stage, the OT_MODEL ProcessObject handler, the
//  solid/chromakey/translucent model passes and the blend states shared
//  with the particle systems (0x10025de5).

// *********************************************************************** //

#include "ltbasedefs.h"
#include <math.h>
#include "consolevar.h"
#include "ltobject.h"
#include "rendertexture.h"
#include "sharedtexture.h"
#include "texpair.h"
#include "tlvertex.h"
#include "viewparams.h"
#define OBJECTSET_ADD_OUT_OF_LINE
#include "d3ddevice7.h"
#include "objectdrawlist.h"
#include "renderstruct.h"
#include "stateset.h"
#include "visibleset.h"
#include "model.h"
#include "modelvert.h"



// The bump environment map's rotation, from the camera's heading.
float		g_fBumpMat00 = 0.5f;                        // 0x1004d9ac
float		g_fBumpMat11 = 0.5f;                        // 0x1004d9b0

CD3DConVar	g_CV_ModelSpecular("ModelSpecular", 1.0f, LTNULL, LTNULL);	// 0x1006d6a8  $E 0x10024ec0/0x10024ec5
CD3DConVar	g_CV_ModelTexture("ModelTexture", 1.0f, LTNULL, LTNULL);	// 0x1006d688  $E 0x10024edf/0x10024ee4


// IDirect3DDevice7, the slots used here.
typedef struct IDirect3DDevice7 CD3DDevice;	// g_pD3DDevice's real type, for its link name

extern CD3DDevice*	g_pD3DDevice;                       // 0x100638c8


extern ObjectDrawList*	g_pObjectDrawList;              // 0x100713cc
extern ViewParams		g_ViewParams;                 // 0x1005b790
extern int32			g_CV_DrawModels;                // 0x1004a788
uint32			g_FillMode;                            // 0x1006dac8
uint32			g_EnvMapColorOp;                       // 0x1006d680

extern VisibleSet*	d3d_GetVisibleSet();                // 0x1003abb0


// ---------------------------------------------------------------------- //
//  The model drawer (TU07's CD3DModelDraw): what these members read.
// ---------------------------------------------------------------------- //
#define FVF_TLVERTEX		0x1c4
#define CLIPFLAGS_ALL		0x3f

struct ModelAnim
{
	uint8		m_pad_00[0x08];
	LTVector	m_vDims;                                // +0x08
	uint8		m_pad_14[0x20 - 0x14];
};

extern void d3d_DrawModel(void* pParams, ModelInstance* pInstance);  // 0x1000b4d8 (drawmodel.cpp)

class CD3DModelDraw
{
public:
	void		DrawModelBox();                         // 0x10024efe
	void		DrawPasses();                           // 0x100254d8
	void		DrawShadows();                          // 0x1002611f (drawmodelshadows.cpp)
	void		SetupModelStates(LTBOOL* pTranslucent); // 0x10025193
	void		SetupSkin(uint32 iSkin);                // 0x10025269
	void		DrawPieces(uint32 a, uint32 b, LTBOOL bLOD);  // 0x10025acf

	void		DrawLOD();                              // 0x10005700
	void		DrawPiece(uint32 nValue);               // 0x100045a0 (d3d_modelvb.cpp)

	Model*	m_pParams;                      // +0x000
	ModelInstance*	m_pInstance;                        // +0x004
	uint8			m_pad_008[0x30 - 0x8];
	uint32			m_bEnvMap;                          // +0x030
	uint32			m_iSkinStage;                       // +0x034
	uint32			m_iDetailStage;                     // +0x038
	uint8			m_pad_03c[0x2c4 - 0x3c];
	uint8			m_bPieceHidden[256];                // +0x2c4
	uint8			m_bPieceClipped[256];               // +0x3c4
	uint32			m_bSetupSkins;                      // +0x4c4
	uint32			m_bTextured;                        // +0x4c8
	uint32			m_iCurSkin;                         // +0x4cc
	uint8			m_pad_4d0[0x590 - 0x4d0];
	LTMatrix		m_mEnvMap;                          // +0x590
	uint8			m_pad_5d0[0x5e8 - 0x5d0];
	uint32			m_nEnvMapPasses;                    // +0x5e8
	uint32			m_pfnGenSpecular;                   // +0x5ec
	uint8			m_pad_5f0[0x5f4 - 0x5f0];
	uint32			m_pfnGenUV;                         // +0x5f4
	uint8			m_pad_5f8[0x618 - 0x5f8];
	uint32			m_bEnvMapAll;                       // +0x618
	float			m_fEnvOffsetU;                      // +0x61c
	float			m_fEnvOffsetV;                      // +0x620
	float			m_fEnvScaleU;                       // +0x624
	float			m_fEnvScaleV;                       // +0x628
	uint8			m_pad_62c[0x894 - 0x62c];
	uint32			m_ModelFlags;                       // +0x894
	uint32			m_ModelFlags2;                      // +0x898
	uint8			m_pad_89c[0x8a4 - 0x89c];
	uint32			m_TextureFlags;                     // +0x8a4
	uint8			m_Alpha;                            // +0x8a8
	uint8			m_pad_8a9[0x8b8 - 0x8a9];
	uint8			m_ObjectAlpha;                      // +0x8b8
	uint8			m_pad_8b9[0x8bc - 0x8b9];
};

extern ViewParams	g_ViewParams;                       // 0x1005b790
extern uint32		g_iCurTextureStage;                 // 0x100638c0 (d3d_init.cpp)
extern RTexture*	g_pCurTextures[];                   // 0x10067270

extern TexPair		g_TexelSize[];                      // 0x100672a8 (d3d_texture.cpp)
extern float		g_fTexelOffsetU;                    // 0x10052b70
extern float		g_fTexelOffsetV;                    // 0x10052b74
extern float		g_fLightmapOffset;                  // 0x100638b4 (d3d_init.cpp)
extern float		g_fEnvMapOffsetU;                   // 0x100588c4
extern float		g_fEnvMapOffsetV;                   // 0x100588c8
extern int32		g_CV_TextureModels;                 // 0x1004a760
extern int32		g_CV_ModelFullbrite;                // 0x1004a774
extern int32		g_CV_ShowFullbriteModels;           // 0x1005df40
extern LTBOOL		g_bFullbriteCapable;                // 0x100622a0 (d3d_init.cpp)

extern void		d3d_DisableTexture(uint32 iStage);      // 0x1000a22b
extern int		d3d_SetTexture(SharedTexture* pTexture, uint32 iStage, uint32 flags);  // 0x100079e4
extern float	d3d_MatVMul_InPlace_H(LTMatrix* pMat, LTVector* pSrc);              // 0x1000868d (drawmodel_clip.cpp)

extern LTBOOL	d3d_ClipLine(TLVertex* pVerts, uint32 clipFlags);                   // 0x10016c60
extern void		d3d_ProjectTLVert(TLVertex* pVert, ViewParams* pParams);            // 0x1002739d

void d3d_ResetFillMode();


// ---------------------------------------------------------------------- //
//  0x10024efe -- ModelBoxes: the model's animation box, in lines.
// ---------------------------------------------------------------------- //
static void d3d_DrawLine3D(LTVector* pSrc, LTVector* pDest, uint32 color);

void CD3DModelDraw::DrawModelBox()
{
	ModelInstance* pInstance;
	LTVector* pPos;
	LTVector* pDims;
	LTVector box[8];
	int i;

	d3d_DisableTexture(g_iCurTextureStage);

	pInstance = m_pInstance;
	pPos = &pInstance->m_Pos;
	pDims = &pInstance->m_AnimTracker.m_pModel->m_Anims[pInstance->m_AnimTracker.m_iDestAnim].m_vDims;

	box[0].Init(pPos->x - pDims->x, pPos->y + pDims->y, pPos->z - pDims->z);
	box[1].Init(pPos->x + pDims->x, pPos->y + pDims->y, pPos->z - pDims->z);
	box[2].Init(pPos->x + pDims->x, pPos->y + pDims->y, pPos->z + pDims->z);
	box[3].Init(pPos->x - pDims->x, pPos->y + pDims->y, pPos->z + pDims->z);
	box[4].Init(pPos->x - pDims->x, pPos->y - pDims->y, pPos->z - pDims->z);
	box[5].Init(pPos->x + pDims->x, pPos->y - pDims->y, pPos->z - pDims->z);
	box[6].Init(pPos->x + pDims->x, pPos->y - pDims->y, pPos->z + pDims->z);
	box[7].Init(pPos->x - pDims->x, pPos->y - pDims->y, pPos->z + pDims->z);

	StateSet ssZWrite(D3DRS_ZWRITEENABLE, LTFALSE);
	StateSet ssZEnable(D3DRS_ZENABLE, LTFALSE);

	for (i=0; i < 4; i++)
	{
		d3d_DrawLine3D(&box[i+4], &box[((i+1) % 4) + 4], 0xFFFFFFFF);
		d3d_DrawLine3D(&box[i], &box[(i+1) % 4], 0xFFFFFFFF);
		d3d_DrawLine3D(&box[i], &box[i+4], 0xFFFFFFFF);
	}
}


// ---------------------------------------------------------------------- //
//  0x10025107 -- one world-space line, transformed, clipped and drawn.
// ---------------------------------------------------------------------- //
static void d3d_DrawLine3D(LTVector* pSrc, LTVector* pDest, uint32 color)
{
	TLVertex verts[2];

	verts[0].color = verts[1].color = color;
	verts[0].m_Vec = *pSrc;
	verts[1].m_Vec = *pDest;

	d3d_MatVMul_InPlace_H(&g_ViewParams.m_mWorldToCamera, &verts[0].m_Vec);
	d3d_MatVMul_InPlace_H(&g_ViewParams.m_mWorldToCamera, &verts[1].m_Vec);

	if (d3d_ClipLine(verts, CLIPFLAGS_ALL))
	{
		d3d_ProjectTLVert(&verts[0], &g_ViewParams);
		d3d_ProjectTLVert(&verts[1], &g_ViewParams);
		g_pD3DDevice->DrawPrimitive(D3DPT_LINELIST, FVF_TLVERTEX, verts, 2, 0);
	}
}


// ---------------------------------------------------------------------- //
//  0x10025193 -- the model's texturing and fill states; whether its
//  texture is drawn translucent.
// ---------------------------------------------------------------------- //
void CD3DModelDraw::SetupModelStates(LTBOOL* pTranslucent)
{
	uint32 alphaBlend;
	LTBOOL bTranslucent;

	g_fTexelOffsetV = 0.0f;
	g_fTexelOffsetU = 0.0f;

	m_bTextured = LTFALSE;
	if (g_CV_TextureModels && (m_ModelFlags & 1))
		m_bTextured = LTTRUE;
	else
		d3d_DisableTexture(g_iCurTextureStage);

	g_pD3DDevice->GetRenderState(D3DRS_FILLMODE, &g_FillMode);
	if (m_ModelFlags2 & 0x10)
		g_pD3DDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);

	g_pD3DDevice->GetRenderState(D3DRS_ALPHABLENDENABLE, &alphaBlend);

	bTranslucent = LTFALSE;
	if (g_bFullbriteCapable && g_CV_ModelFullbrite && g_pCurTextures[g_iCurTextureStage] &&
		g_pCurTextures[g_iCurTextureStage]->IsTranslucent() && !alphaBlend)
	{
		bTranslucent = LTTRUE;
		if (g_CV_ShowFullbriteModels)
		{
			bTranslucent = LTFALSE;
			d3d_DisableTexture(g_iCurTextureStage);
		}
	}

	*pTranslucent = bTranslucent;
}


// ---------------------------------------------------------------------- //
//  0x10025269 -- bind a skin (and its environment map) for the pieces.
// ---------------------------------------------------------------------- //
void CD3DModelDraw::SetupSkin(uint32 iSkin)
{
	SharedTexture* pSkin;
	float fScale;

	if (!m_bSetupSkins)
		return;

	if (m_bTextured && iSkin < 4 && (pSkin = m_pInstance->m_pSkins[iSkin]) != LTNULL)
	{
		if (g_CV_ModelTexture.m_nValue && d3d_SetTexture(pSkin, m_iSkinStage, m_TextureFlags))
		{
			fScale = g_fLightmapOffset;
			g_fTexelOffsetU = g_TexelSize[0].u * fScale;
			g_fTexelOffsetV = g_TexelSize[0].v * fScale;
		}
		else
		{
			d3d_DisableTexture(g_iCurTextureStage);
		}

		if (m_iDetailStage != (uint32)-1)
			d3d_SetTexture(pSkin, m_iDetailStage, m_TextureFlags);

		if (m_bEnvMap && pSkin->m_pLinkedTexture)
		{
			g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, g_EnvMapColorOp);
			d3d_SetTexture(pSkin->m_pLinkedTexture, 1, 0);
		}
		else if (m_nEnvMapPasses < 2)
		{
			g_pD3DDevice->GetTextureStageState(1, D3DTSS_COLOROP, &g_EnvMapColorOp);
			g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
			d3d_DisableTexture(1);
		}

		m_iCurSkin = iSkin;
	}
	else
	{
		d3d_DisableTexture(g_iCurTextureStage);
	}
}


// ---------------------------------------------------------------------- //
//  0x10025397 / 0x1002541b -- stage 1 set for the environment map
//  (added, clamped), and put back.
// ---------------------------------------------------------------------- //
void d3d_SetEnvMapStage(uint32* pSaved)
{
	g_pD3DDevice->GetTextureStageState(1, D3DTSS_COLOROP, &pSaved[0]);
	g_pD3DDevice->GetTextureStageState(1, D3DTSS_ADDRESS, &pSaved[1]);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_ADD);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
	g_EnvMapColorOp = D3DTOP_ADD;
}

void d3d_UnsetEnvMapStage(uint32* pSaved)
{
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, pSaved[0]);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_ADDRESS, pSaved[1]);
}


#ifdef PRIMAL_HUNT
// ---------------------------------------------------------------------- //
//  0x1002544b / 0x10025469 -- texture coordinate generators (the
//  drawer's per-vertex function pointers, as TU01's 0x10001370..).
// ---------------------------------------------------------------------- //
void __fastcall d3d_GenUVQuarter(UVVert* pOut, UVVert* pSrc, float* pUV)
{
	pOut->SetUV(pUV[0] * 0.25f, pUV[1] * 0.25f);
}

// The rows accumulated, and the normal's x through a local for u's last
// term, as TU01's 0x10001420.
void __fastcall d3d_GenUVEnvMapOffset(CD3DModelDraw* pDraw, ModelVert* pVert, UVVert* pOut)
{
	float fU, fV;

	fV  = pVert->m_vNormal.y * pDraw->m_mEnvMap.m[1][1];
	fV += pVert->m_vNormal.x * pDraw->m_mEnvMap.m[1][0];
	fV += pVert->m_vNormal.z * pDraw->m_mEnvMap.m[1][2];

	float fX = pVert->m_vNormal.x;
	fU  = pVert->m_vNormal.y * pDraw->m_mEnvMap.m[0][1];
	fU += pVert->m_vNormal.z * pDraw->m_mEnvMap.m[0][2];
	fU += fX * pDraw->m_mEnvMap.m[0][0];

	pOut->SetUV(fU * pDraw->m_fEnvScaleU + pDraw->m_fEnvOffsetU + g_fEnvMapOffsetU,
	            fV * pDraw->m_fEnvScaleV + pDraw->m_fEnvOffsetV + g_fEnvMapOffsetV);
}
#endif  // Primal Hunt's generators


// ---------------------------------------------------------------------- //
//  0x100254d8 -- the model's passes: the environment map over everything
//  (EnvMapAll), then the bump-mapped specular pass, the specular pass,
//  the environment map pass or the plain one; then its shadow and box.
// ---------------------------------------------------------------------- //

// Save a texture stage state, set it, and put it back when the scope closes
// (drawworld.cpp's, 0x1000a48c and 0x1000a4d1, out of line).

#define TSS(x)	((D3DTEXTURESTAGESTATETYPE)(x))

inline uint32 F2DW(float f)
{
	return *((uint32*)&f);
}

struct IDirectDrawSurface7;

extern int32				g_CV_EnvMapAll;             // 0x1005d868 (common_stuff.cpp)
extern int32				g_CV_ModelBoxes;            // 0x1005df68 (common_stuff.cpp)
uint32				g_bCanBumpMap;                     // 0x1006eacc
float				g_fBumpMat01;                      // 0x1006ead0
float				g_fBumpMat10;                      // 0x1006ead4
extern LTBOOL				g_bCanValidateEnvMap;       // 0x100622a4 (d3d_init.cpp)
extern IDirectDrawSurface7*	g_pGammaTexture;            // 0x10068318 (d3d_texture.cpp)
extern CD3DConVar			g_CV_NearZ;                 // 0x1005b748 (d3d_viewparams.cpp)

extern RenderStruct*		g_pStruct;                  // 0x1005df08

void __fastcall d3d_GenUV(UVVert* pOut, UVVert* pSrc, float* pUV);                // 0x10001370
void __fastcall d3d_GenUVDetail(UVVert* pOut, UVVert* pSrc, float* pUV);          // 0x10001390
void __fastcall d3d_GenUVVert(UVVert* pOut, UVVert* pSrc, float* pUV);            // 0x100013d0
void __fastcall d3d_GenUVVert2(UVVert* pOut, UVVert* pSrc, float* pUV);           // 0x100013e0
void __fastcall d3d_GenUVNone(CD3DModelDraw* pDraw, ModelVert* pVert, UVVert* pOut);     // 0x10001410
void __fastcall d3d_GenUVEnvMap(CD3DModelDraw* pDraw, ModelVert* pVert, UVVert* pOut);   // 0x10001420
void __fastcall d3d_GenUVSpecular(CD3DModelDraw* pDraw, ModelVert* pVert, UVVert* pOut); // 0x10001490
void __fastcall d3d_GenUVQuarter(UVVert* pOut, UVVert* pSrc, float* pUV);         // 0x1002544b
void __fastcall d3d_GenUVEnvMapOffset(CD3DModelDraw* pDraw, ModelVert* pVert, UVVert* pOut);  // 0x10025469

void CD3DModelDraw::DrawPasses()
{
	uint32 oldAlphaBlend;
#ifdef PRIMAL_HUNT
	uint8 oldAlpha;
#endif
	LTBOOL bLOD;
	void* pOldTexture;
	uint32 i;
	double fAngle;

	for (i=0; i < 256; i++)
		m_bPieceHidden[i] = m_bPieceClipped[i] = 0;

	m_iDetailStage = (uint32)-1;
	m_nEnvMapPasses = 1;
	m_iSkinStage = 0;

	g_pD3DDevice->GetRenderState(D3DRS_ALPHABLENDENABLE, &oldAlphaBlend);

#ifdef PRIMAL_HUNT
	oldAlpha = m_Alpha;
	if (m_pInstance->m_Flags2 & 0x800)
	{
		m_Alpha = m_ObjectAlpha;
		if (m_Alpha >= 0xFF)
		{
			g_pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, LTFALSE);
			g_pD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, LTTRUE);
		}
		else
		{
			g_pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, LTTRUE);
			g_pD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, LTFALSE);
		}
	}

#endif

	bLOD = LTTRUE;

#ifdef PRIMAL_HUNT
	if ((g_CV_EnvMapAll || m_bEnvMapAll) && (g_pStruct->m_pEnvMap || m_pInstance->m_pEnvMap))
	{
		if (m_pInstance->m_Flags2 & 0x1000)
		{
			m_pfnGenUV = (uint32)d3d_GenUVVert;
			m_pfnGenSpecular = (uint32)d3d_GenUVEnvMapOffset;
		}
		else if (m_pInstance->m_Flags2 & 0x800)
		{
			m_pfnGenUV = (uint32)d3d_GenUVQuarter;
			m_pfnGenSpecular = (uint32)d3d_GenUVNone;
		}
		else
		{
			m_pfnGenUV = (uint32)d3d_GenUVVert;
			m_pfnGenSpecular = (uint32)d3d_GenUVEnvMap;
		}

		DrawLOD();
		if (m_pInstance->m_pEnvMap)
			d3d_SetTexture(m_pInstance->m_pEnvMap, g_iCurTextureStage, 0);
		else
			d3d_SetTexture(g_pStruct->m_pEnvMap, g_iCurTextureStage, 0);
		m_bSetupSkins = LTFALSE;
		DrawPiece(0);
		bLOD = LTFALSE;
		g_pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, LTTRUE);
	}

	if (m_pInstance->m_Flags2 & 0x800)
	{
		bLOD = LTTRUE;
		m_Alpha = oldAlpha;
		if (m_Alpha >= 0xFF)
		{
			g_pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, LTFALSE);
			g_pD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, LTTRUE);
		}
		else
		{
			g_pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, LTTRUE);
			g_pD3DDevice->SetRenderState(D3DRS_ZWRITEENABLE, LTFALSE);
		}
	}
#else
	// AvP2's: no object alpha override, no per-instance environment map
	// and no special texture coordinates for it.
	if ((g_CV_EnvMapAll || m_bEnvMapAll) && g_pStruct->m_pEnvMap)
	{
		m_pfnGenUV = (uint32)d3d_GenUVVert;
		m_pfnGenSpecular = (uint32)d3d_GenUVEnvMap;

		DrawLOD();
		d3d_SetTexture(g_pStruct->m_pEnvMap, g_iCurTextureStage, 0);
		m_bSetupSkins = LTFALSE;
		DrawPiece(0);
		bLOD = LTFALSE;
		g_pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, LTTRUE);
	}

	if ((float)m_Alpha < 255.0f)
		g_pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, LTTRUE);
#endif

	if (!g_CV_EnvMapAll)
	{
		if (g_bCanBumpMap)
		{
			m_nEnvMapPasses = 2;
			m_iDetailStage = 0x101;

			g_pD3DDevice->GetTexture(2, &pOldTexture);
			g_pD3DDevice->SetTexture(2, g_pGammaTexture);

			StageStateSet ssTexCoord1(1, TSS(D3DTSS_TEXCOORDINDEX), 0);
			StageStateSet ssColorOp1(1, TSS(D3DTSS_COLOROP), D3DTOP_BUMPENVMAP);
			StageStateSet ssColorArg11(1, TSS(D3DTSS_COLORARG1), D3DTA_TEXTURE);
			StageStateSet ssColorArg21(1, TSS(D3DTSS_COLORARG2), D3DTA_CURRENT);

			fAngle = atan2(g_ViewParams.m_vForward.x, g_ViewParams.m_vForward.z);
			g_fBumpMat00 = (float)cos(fAngle);
			g_fBumpMat01 = -(float)sin(fAngle);
			g_fBumpMat10 = (float)sin(fAngle);
			g_fBumpMat11 = (float)cos(fAngle);

			StageStateSet ssBumpMat00(1, TSS(D3DTSS_BUMPENVMAT00), F2DW(g_fBumpMat00));
			StageStateSet ssBumpMat01(1, TSS(D3DTSS_BUMPENVMAT01), F2DW(g_fBumpMat01));
			StageStateSet ssBumpMat10(1, TSS(D3DTSS_BUMPENVMAT10), F2DW(g_fBumpMat10));
			StageStateSet ssBumpMat11(1, TSS(D3DTSS_BUMPENVMAT11), F2DW(g_fBumpMat11));
			StageStateSet ssMagFilter1(1, TSS(D3DTSS_MAGFILTER), D3DTFG_LINEAR);
			StageStateSet ssMinFilter1(1, TSS(D3DTSS_MINFILTER), D3DTFN_LINEAR);

			StageStateSet ssTexCoord2(2, TSS(D3DTSS_TEXCOORDINDEX), 1);
			StageStateSet ssColorOp2(2, TSS(D3DTSS_COLOROP), D3DTOP_ADD);
			StageStateSet ssColorArg12(2, TSS(D3DTSS_COLORARG1), D3DTA_TEXTURE);
			StageStateSet ssColorArg22(2, TSS(D3DTSS_COLORARG2), D3DTA_CURRENT);
			StageStateSet ssAddress2(2, TSS(D3DTSS_ADDRESS), D3DTADDRESS_CLAMP);
			StageStateSet ssMagFilter2(2, TSS(D3DTSS_MAGFILTER), D3DTFG_LINEAR);
			StageStateSet ssMinFilter2(2, TSS(D3DTSS_MINFILTER), D3DTFN_LINEAR);

			DrawPieces((uint32)d3d_GenUVVert2, (uint32)d3d_GenUVSpecular, LTTRUE);

			g_pD3DDevice->SetTexture(2, pOldTexture);
		}
		else if (g_CV_ModelSpecular.m_nValue && g_bCanValidateEnvMap && m_pParams->m_bSpecular && g_pGammaTexture)
		{
			m_nEnvMapPasses = 2;

			g_pD3DDevice->GetTexture(1, &pOldTexture);
			g_pD3DDevice->SetTexture(1, g_pGammaTexture);

			// RETAIL BUG: each of these is a temporary, so it puts its
			// state back as soon as it has set it.
#ifdef AVP2SRC_MODERN
			StageStateSet ssColorOp1(1, TSS(D3DTSS_COLOROP), D3DTOP_ADD);
			StageStateSet ssColorArg11(1, TSS(D3DTSS_COLORARG1), D3DTA_TEXTURE);
			StageStateSet ssColorArg21(1, TSS(D3DTSS_COLORARG2), D3DTA_CURRENT);
			StageStateSet ssAddress1(1, TSS(D3DTSS_ADDRESS), D3DTADDRESS_CLAMP);
#else
			StageStateSet(1, TSS(D3DTSS_COLOROP), D3DTOP_ADD);
			StageStateSet(1, TSS(D3DTSS_COLORARG1), D3DTA_TEXTURE);
			StageStateSet(1, TSS(D3DTSS_COLORARG2), D3DTA_CURRENT);
			StageStateSet(1, TSS(D3DTSS_ADDRESS), D3DTADDRESS_CLAMP);
#endif

			DrawPieces((uint32)d3d_GenUVVert2, (uint32)d3d_GenUVSpecular, LTTRUE);

			g_pD3DDevice->SetTexture(1, pOldTexture);
		}
		else if (m_bEnvMap)
		{
			m_nEnvMapPasses = 2;

			g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_ADDSIGNED);
			g_pD3DDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
			g_EnvMapColorOp = D3DTOP_ADDSIGNED;

			DrawPieces((uint32)d3d_GenUVDetail, (uint32)d3d_GenUVNone, LTTRUE);

			g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
			g_pD3DDevice->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
		}
		else
		{
			g_EnvMapColorOp = D3DTOP_DISABLE;
			DrawPieces((uint32)d3d_GenUV, (uint32)d3d_GenUVNone, bLOD);
		}
	}

	g_pD3DDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, oldAlphaBlend);

	if (m_ModelFlags2 & 2)
		DrawShadows();

	if (g_CV_ModelBoxes)
		DrawModelBox();

	if (m_ModelFlags2 & 0x40)
		g_ViewParams.m_NearZ = g_CV_NearZ.m_fValue;
}


// ---------------------------------------------------------------------- //
//  0x10025acf -- set up the states and skins, then draw the pieces.
// ---------------------------------------------------------------------- //
void CD3DModelDraw::DrawPieces(uint32 a, uint32 b, LTBOOL bLOD)
{
	LTBOOL bTranslucent;

	m_pfnGenUV = a;
	m_pfnGenSpecular = b;
	m_bSetupSkins = LTTRUE;
	SetupModelStates(&bTranslucent);

	if (bLOD)
		DrawLOD();

	DrawPiece(bTranslucent);
	d3d_ResetFillMode();
}


// ---------------------------------------------------------------------- //
//  0x10025b1b
// ---------------------------------------------------------------------- //
void d3d_ResetFillMode()
{
	g_pD3DDevice->SetRenderState(D3DRS_FILLMODE, g_FillMode);
}


// ---------------------------------------------------------------------- //
//  0x10025b2f -- the OT_MODEL ProcessObject handler.
// ---------------------------------------------------------------------- //
void d3d_ProcessModel(LTObject *pObject)
{
	VisibleSet* pSet = d3d_GetVisibleSet();

	if (pObject->m_ColorA != 0xFF)
		pSet->m_TranslucentModels.Add(pObject);
	else if (pObject->m_Flags2 & 2)
		pSet->m_ChromakeyModels.Add(pObject);
	else
		pSet->m_SolidModels.Add(pObject);
}


// ---------------------------------------------------------------------- //
//  0x10025b66
// ---------------------------------------------------------------------- //
void d3d_DrawSolidModels()
{
	if (g_CV_DrawModels)
	{
		BaseObjectSet* pSet = &d3d_GetVisibleSet()->m_SolidModels;
		if (pSet->m_nObjects)
		{
			g_pD3DDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
			g_pD3DDevice->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
			g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
			g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
			g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);
			pSet->Draw(&g_ViewParams, (DrawObjectFn)d3d_DrawModel);
			g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
		}
	}
}


// ---------------------------------------------------------------------- //
//  0x10025c04
// ---------------------------------------------------------------------- //
void d3d_DrawChromakeyModels()
{
	if (g_CV_DrawModels)
	{
		BaseObjectSet* pSet = &d3d_GetVisibleSet()->m_ChromakeyModels;
		if (pSet->m_nObjects)
			pSet->Draw(&g_ViewParams, (DrawObjectFn)d3d_DrawModel);
	}
}


static void d3d_DrawTranslucentModel(ViewParams* pContext, LTObject* pObject);

// ---------------------------------------------------------------------- //
//  0x10025c2f
// ---------------------------------------------------------------------- //
void d3d_QueueTranslucentModels()
{
	uint32 i;

	if (g_CV_DrawModels)
	{
		BaseObjectSet* pSet = &d3d_GetVisibleSet()->m_TranslucentModels;
		if (pSet->m_nObjects)
		{
			for (i=0; i < pSet->m_nObjects; i++)
				g_pObjectDrawList->Add(pSet->m_pObjects[i], d3d_DrawTranslucentModel);
		}
	}
}


void d3d_GetBlendStates(LTObject* pObject, uint32* pSrcBlend, uint32* pDestBlend,
	uint32* pFogEnable, uint32* pFogColor);

// ---------------------------------------------------------------------- //
//  0x10025c72
// ---------------------------------------------------------------------- //
static void d3d_DrawTranslucentModel(ViewParams* pContext, LTObject* pObject)
{
	uint32 srcBlend, destBlend, fogEnable, fogColor;

	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLORARG2, D3DTA_CURRENT);

	d3d_GetBlendStates(pObject, &srcBlend, &destBlend, &fogEnable, &fogColor);
#ifdef PRIMAL_HUNT
	// Primal Hunt's additive-alpha blend; AvP2 has none.
	if (pObject->m_Flags2 & 0x4000)
	{
		srcBlend = D3DBLEND_SRCALPHA;
		destBlend = D3DBLEND_ONE;
	}
#endif

	StateSet ssSrcBlend(D3DRS_SRCBLEND, srcBlend);
	StateSet ssDestBlend(D3DRS_DESTBLEND, destBlend);
	StateSet ssFogEnable(D3DRS_FOGENABLE, fogEnable);
	StateSet ssFogColor(D3DRS_FOGCOLOR, fogColor);

	d3d_DrawModel(&g_ViewParams, (ModelInstance*)pObject);
	g_pD3DDevice->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
}


// ---------------------------------------------------------------------- //
//  0x10025de5 -- the blend and fog states for a translucent object.
// ---------------------------------------------------------------------- //
void d3d_GetBlendStates(LTObject* pObject, uint32* pSrcBlend, uint32* pDestBlend,
	uint32* pFogEnable, uint32* pFogColor)
{
	g_pD3DDevice->GetRenderState(D3DRS_FOGCOLOR, pFogColor);
	g_pD3DDevice->GetRenderState(D3DRS_FOGENABLE, pFogEnable);

	if ((pObject->m_Flags & FLAG_FOGDISABLE) && (uint8)pObject->m_ObjectType != OT_MODEL)
		*pFogEnable = 0;

	if (pObject->m_Flags2 & 4)
	{
		*pDestBlend = *pSrcBlend = D3DBLEND_ONE;
		*pFogColor = 0;
	}
	else if (pObject->m_Flags2 & 8)
	{
		*pSrcBlend = D3DBLEND_ZERO;
		*pDestBlend = D3DBLEND_SRCCOLOR;
		*pFogColor = 0xFFFFFFFF;
	}
	else
	{
		*pSrcBlend = D3DBLEND_SRCALPHA;
		*pDestBlend = D3DBLEND_INVSRCALPHA;
	}
}
