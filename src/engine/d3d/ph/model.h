// The engine's models as the model drawer reads them: the geometry, and an
// instance of one in the world.

#ifndef __PH_MODEL_H__
#define __PH_MODEL_H__

#include "../../LT2/lithshared/stdlith/dynarray.h"
#include "ltobject.h"

struct Model;
struct ModelAnim;
struct SharedTexture;

// One bone's share of a model vertex: its position in the node's space,
// pre-multiplied by the weight (w is the weight).
struct NewVertexWeight
{
	float	m_Vec[4];                                   // 0x00
	uint32	m_iNode;                                    // 0x10
};

// A model vertex, as the model file has it.
struct ModelVert
{
	NewVertexWeight*	m_Weights;                      // 0x00
	uint16	m_nWeights;                                 // 0x04
	uint16	m_iReplacement;                             // 0x06  in the next LOD
	LTVector	m_Vec;                                  // 0x08
	LTVector	m_vNormal;                              // 0x14
};

// A model triangle: three vertex indices and a uv pair per corner.
struct ModelTri
{
	uint16	m_Indices[3];                               // 0x00
	uint16	m_pad_06;                                   // 0x06
	float	m_UV[3][2];                                 // 0x08
};

// One LOD of a piece: its vertices and its triangles, each a CMoArray.
struct ModelVertSet
{
	void*	m_pVertsVTable;                             // 0x00  CMoArray<ModelVert>
	ModelVert*	m_pVerts;                               // 0x04
	uint32	m_nVerts;                                   // 0x08
	uint32	m_nVertsAlloc;                              // 0x0c
	void*	m_pTrisVTable;                              // 0x10  CMoArray<ModelTri>
	ModelTri*	m_pTris;                                // 0x14
	uint32	m_nTris;                                    // 0x18
	uint8	m_pad_1c[0x24 - 0x1c];
};

// A piece of a model: its full-detail LOD, then the lower ones.
struct ModelPiece : public ModelVertSet
{
	// LOD 0 is the piece itself, LOD i its m_LODs[i - 1].
	ModelVertSet* GetLOD(uint32 iLOD)
	{
		if (iLOD == 0)
			return this;

		iLOD--;
		if (iLOD < m_nLODs)
			return &m_LODs[iLOD];

		return LTNULL;
	}

	uint32	m_iTexture;                                 // 0x24
	uint8	m_pad_28[0x2c - 0x28];
	float	m_fSpecularPower;                           // 0x2c
	float	m_fSpecularScale;                           // 0x30
	uint8	m_pad_34[0x38 - 0x34];
	ModelVertSet*	m_LODs;                             // 0x38  LODs 1..
	uint32	m_nLODs;                                    // 0x3c
};

struct Model
{
	// The arrays are CMoArrays, whose members most of the drawer reads.
	uint32		NumPieces()			{ return ((CMoArray<ModelPiece*>*)&m_pPiecesVTable)->GetSize(); }
	ModelPiece*	GetPiece(uint32 i)	{ return (*(CMoArray<ModelPiece*>*)&m_pPiecesVTable)[i]; }

	// LOD 0's distance is the model's own, LOD i's its m_LODDists[i - 1].
	float* GetLODDist(uint32 iLOD)
	{
		if (iLOD == 0)
			return &m_fLODDist0;

		iLOD--;
		if (iLOD < m_nLODs)
			return &m_LODDists[iLOD];

		return LTNULL;
	}

	uint8	m_pad_000[0x34];
	void*	m_pPiecesVTable;                            // 0x034  CMoArray<ModelPiece*>
	ModelPiece**	m_Pieces;                           // 0x038
	uint32	m_nPieces;                                  // 0x03c
	uint8	m_pad_040[0x64 - 0x40];
	uint32	m_nVerts;                                   // 0x064
	uint8	m_pad_068[0x70 - 0x68];
	void*	m_pTransformsVTable;                        // 0x070  CMoArray<LTMatrix>
	LTMatrix*	m_Transforms;                           // 0x074  the animation's, one per node
	uint32	m_nNodes;                                   // 0x078
	uint8	m_pad_07c[0x90 - 0x7c];
	float*	m_LODDists;                                 // 0x090  LODs 1..
	uint32	m_nLODs;                                    // 0x094
	uint8	m_pad_098[0xa0 - 0x98];
	float	m_fLODDist0;                                // 0x0a0
	float	m_fRadius;                                  // 0x0a4
	float	m_fVisRadius;                               // 0x0a8
	uint8	m_pad_0ac[0xb0 - 0xac];
	float	m_fSpriteNear;                              // 0x0b0
	float	m_fSpriteNearSqr;                           // 0x0b4
	float	m_fSpriteFar;                               // 0x0b8
	float	m_fSpriteFarSqr;                            // 0x0bc
	SharedTexture*	m_pSpriteTexture;                   // 0x0c0
	float	m_fSpriteWidth;                             // 0x0c4
	float	m_fSpriteHeight;                            // 0x0c8
	uint8	m_pad_0cc[0xd4 - 0xcc];
	uint32	m_bShadow;                                  // 0x0d4
	float	m_fShadowLength;                            // 0x0d8
	float	m_fShadowStart;                             // 0x0dc
	float	m_fShadowSizeX;                             // 0x0e0
	float	m_fShadowSizeY;                             // 0x0e4
	LTVector	m_vShadowOffset;                        // 0x0e8
	uint32	m_iSocketNode;                              // 0x0f4
	uint8	m_pad_0f8[0xfc - 0xf8];
	LTMatrix	m_mSocket;                              // 0x0fc
	LTBOOL	m_bSocketLit;                               // 0x13c
	LTBOOL	m_bFovScale;                                // 0x140
	float	m_fFovX;                                    // 0x144
	float	m_fFovY;                                    // 0x148
	uint32	m_bSpecular;                                // 0x14c
	LTBOOL	m_bRigid;                                   // 0x150
	uint8	m_pad_154[0x168 - 0x154];
	ModelAnim*	m_Anims;                                // 0x168
	uint32	m_nAnims;                                   // 0x16c
};

// A model instance's animation tracker.
struct AnimTracker
{
	LTBOOL IsValid()
	{
		if (m_pModel && m_iDestAnim < m_pModel->m_nAnims &&
			m_iAnim < m_pModel->m_nAnims)
		{
			return LTTRUE;
		}
		return LTFALSE;
	}

	uint8	m_pad_00[0x28];
	Model*	m_pModel;                                   // 0x28
	uint16	m_iAnim;                                    // 0x2c
	uint8	m_pad_2e[0x38 - 0x2e];
	uint16	m_iDestAnim;                                // 0x38
	uint8	m_pad_3a[0x3c - 0x3a];
};

// The offsets are Primal Hunt's; AvP2's instance has no environment map of its
// own (its tracker is at 0x1d0), and what follows the tracker is 0x14 lower.
struct ModelInstance : public LTObject
{
	virtual void	Slot38();
	virtual void	Slot3c();
	virtual void	Slot40();
	virtual float	GetRadius();                     // slot 0x44
	virtual LTMatrix*	GetNodeTransforms();         // slot 0x48

	Model*	GetModel() { return m_AnimTracker.m_pModel; }

	uint8	m_pad_1b0[0x1bc - 0x1b0];
	ModelInstanceHookFn	m_InstanceHookFn;               // 0x1bc
	SharedTexture*	m_pSkins[4];                        // 0x1c0
#ifdef PRIMAL_HUNT
	SharedTexture*	m_pEnvMap;                          // 0x1d0
	AnimTracker	m_AnimTracker;                          // 0x1d4
	uint8	m_pad_210[0x258 - 0x210];
#else
	AnimTracker	m_AnimTracker;
	uint8	m_pad_20c[0x244 - 0x20c];
#endif
	void*	m_pAttachments;                             // 0x258
	uint8	m_pad_25c[0x260 - 0x25c];
	uint32	m_HiddenPieces;                             // 0x260
	uint8	m_pad_264[0x2c4 - 0x264];
	LTVector	m_LastSunPos;                           // 0x2c4
	float	m_fLastSunVis;                              // 0x2d0
	LTVector	m_vColorSum;                            // 0x2d4  the lit colours' sum, then mean
};

// A light the model is lit by, in model space.
struct ModelLight
{
	ModelLight();                                       // 0x1000b981

	LTVector	m_Pos;                                  // 0x00
	float	m_fRadiusSqr;                               // 0x0c
	LTVector	m_Dir;                                  // 0x10
	LTVector	m_Color;                                // 0x1c
};

#endif  // __PH_MODEL_H__
