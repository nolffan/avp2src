// The world's polygons as the renderer reads them (the engine's
// WorldPoly, Surface and SPolyVertex).

#ifndef __PH_WORLDPOLY_H__
#define __PH_WORLDPOLY_H__

struct SharedTexture;
struct WorldPoly;
class DynamicLight;
class CLMPage;

struct SPolyVertex
{
	LTVector*	m_pVec;                                 // 0x00
	float		m_U;                                    // 0x04
	float		m_V;                                    // 0x08
	float		m_LMU;                                  // 0x0c  the lightmap coordinates
	float		m_LMV;                                  // 0x10
	union                                               // 0x14
	{
		uint8	m_Color[4];                             //       b, g, r, a
		uint32	m_DynLight;                             //       what the dynamic lights add
	};
};

// What SPolyVertex::m_pVec points at.
struct RenderVertex
{
	LTVector	m_Vec;                                  // 0x00
};

// A plane as the sky and the model clipping code test against it.  (LTPlane's
// own DistTo takes a const vector and goes through Dot.)
struct RenderPlane
{
	float		DistTo(LTVector &vec) {return (m_Normal.x*vec.x + m_Normal.y*vec.y + m_Normal.z*vec.z) - m_Dist;}

	LTVector	m_Normal;                               // 0x00
	float		m_Dist;                                 // 0x0c
};

struct Surface
{
	uint8		m_pad_00[0x2c];
	SharedTexture*	m_pTexture;                         // 0x2c
	uint32		m_Flags;                                // 0x30
	uint16		m_TextureFlags;                         // 0x34
	uint8		m_pad_36[0x3a - 0x36];
	uint16		m_iLMAnim;                              // 0x3a
	uint8		m_pad_3c[0x48 - 0x3c];
	uint32		m_BatchFlags;                           // 0x48  drawpolymgr.cpp's
};

// A polygon's place in a lightmap animation.
struct LightAnimRef
{
	uint16		m_iLight;                               // 0x00
	uint16		m_iVert;                                // 0x02
};

// A dynamic light that reaches a polygon.
struct LightLink
{
	LightLink*	m_pNext;                                // 0x00
	DynamicLight*	m_pLight;                           // 0x04
	LTVector	m_vPos;                                 // 0x08
};

struct WorldPoly
{
	LTPlane*	GetPlane()		{return m_pPlane;}
	Surface*	GetSurface()	{return m_pSurface;}
	LTVector&	GetCenter()		{return m_vCenter;}
	float		GetRadius()		{return m_fRadius;}

	uint32		GetNumVertices()
	{
		if(m_pTJuncVerts != m_Verts)
			return m_nVerts + m_nTJuncVerts;
		else
			return m_nVerts;
	}

	CheapLTLink	m_Link;                                 // 0x00
	uint32		m_BatchInfo;                            // 0x08  first stored vertex << 16 | count
	LightAnimRef*	m_pLightIndices;                    // 0x0c
	uint32		m_nLightIndices;                        // 0x10
	uint16		m_PageFlags;                            // 0x14  low six bits: paged; 0x3800: the basis
	uint8		m_pad_16[0x18 - 0x16];
	LTVector	m_vCenter;                              // 0x18
	float		m_fRadius;                              // 0x24
	LTPlane*	m_pPlane;                               // 0x28
	Surface*	m_pSurface;                             // 0x2c
	LightLink*	m_pLights;                              // 0x30
	uint8		m_pad_34[0x38 - 0x34];
	LTVector	m_LMOrigin;                             // 0x38  texel (0,0)
	uint8		m_pad_44[0x46 - 0x44];
	uint16		m_FrameCode;                            // 0x46
	CLMPage*	m_pLMPage;                              // 0x48
	uint8		m_LMWidth;                              // 0x4c
	uint8		m_LMHeight;                             // 0x4d
	uint8		m_LMPageX;                              // 0x4e  its place on the page
	uint8		m_LMPageY;                              // 0x4f
	SPolyVertex*	m_pTJuncVerts;                      // 0x50  with the T junctions' vertices
	uint16		m_nVerts;                               // 0x54
	uint16		m_nTJuncVerts;                          // 0x56  what they add
	SPolyVertex	m_Verts[1];                             // 0x58  m_nVerts of them
};

// One entry of the frame's list of lit polygons.
struct LitObjectRef
{
	WorldPoly*	m_pPoly;                                // 0x00
	LitObjectRef*	m_pNext;                            // 0x04
};

// A node of the world's tree.
struct Node
{
	LTPlane*	GetPlane() const
	{
		if (m_pPoly && m_pPoly->m_pSurface)
			return m_pPoly->GetPlane();
		else
			return LTNULL;
	}

	WorldPoly*	m_pPoly;                                // 0x00
	Node*		m_Sides[2];                             // 0x04
	uint8		m_pad_0c[0x16 - 0x0c];
	uint8		m_Flags;                                // 0x16  NF_IN, NF_OUT
};

// A polygon kept for a later pass.
struct DeferredPoly
{
	WorldPoly*	m_pPoly;                                // 0x00
	uint8		m_pad_04[0x0c - 0x04];
	uint32		m_ClipFlags;                            // 0x0c
	DeferredPoly*	m_pNext;                            // 0x10
	uint8		m_pad_14[0x18 - 0x14];
};

#endif  // __PH_WORLDPOLY_H__
