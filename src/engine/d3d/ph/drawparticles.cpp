// *********************************************************************** //
//  ph/drawparticles.cpp -- Primal Hunt's d3d.ren, TU29
//  (0x1002a480..0x1002a70f), /O1.
//
//  Particle systems: the PSSrcBlend / PSDestBlend console variables, the
//  shared particle index list (also read by TU05's batch drawer), the
//  OT_PARTICLESYSTEM entry of the object handler table (PreFrame and
//  ProcessObject at 0x1004db0c/0x1004db10), and the sorted draw.
// *********************************************************************** //

#include "ltbasedefs.h"
#include "consolevar.h"
#include "ltobject.h"
#include "viewparams.h"
#define OBJECTSET_ADD_OUT_OF_LINE
#include "d3ddevice7.h"
#include "objectdrawlist.h"
#include "stateset.h"
#include "visibleset.h"



// IDirect3DDevice7, the two slots used here (index 20 and 21).
typedef struct IDirect3DDevice7 CD3DDevice;	// g_pD3DDevice's real type, for its link name

extern CD3DDevice*	g_pD3DDevice;                       // 0x100638c8


extern ObjectDrawList*	g_pObjectDrawList;           // 0x100713cc
extern ViewParams			g_ViewParams;             // 0x1005b790
extern int32				g_CV_DrawParticles;         // 0x1004a784

extern VisibleSet*	d3d_GetVisibleSet();                // 0x1003abb0
extern LTBOOL		d3d_ClipSphere(LTVector* pCenter, float fRadius,
					               LTPlane* pPlanes, uint32* pOut);  // 0x1000b5eb (drawworld.cpp)
extern void			d3d_GetBlendStates(LTObject* pObject, uint32* pSrcBlend,
					                   uint32* pDestBlend, uint32* pFogEnable,
					                   uint32* pFogColor);                    // 0x10025de5
extern void			d3d_DrawParticles(LTObject* pSystem);         // 0x10008c90


#define PARTICLE_BATCH_SIZE		128


// ---------------------------------------------------------------------- //
//  Globals.
// ---------------------------------------------------------------------- //
//  The object's .bss is laid out last-defined first: 0x10072810 PSDestBlend,
//  0x10072c30 PSSrcBlend, 0x10072c50 the indices, 0x10074250 the flag.
//  (0x10072830..0x10072c30 and 0x10072f50..0x10074250 hold more of this
//  object's globals that no code addresses directly.)
int32		g_bParticleIndicesInitted;                                   // 0x10074250
uint16		g_ParticleIndices[PARTICLE_BATCH_SIZE * 6];                  // 0x10072c50

CD3DConVar	g_CV_PSSrcBlend("PSSrcBlend", -1.0f, LTNULL, LTNULL);          // 0x1002a480 / 0x1002a485
CD3DConVar	g_CV_PSDestBlend("PSDestBlend", -1.0f, LTNULL, LTNULL);        // 0x1002a4a3 / 0x1002a4a8


// ---------------------------------------------------------------------- //
//  0x1002a4c6 -- the PreFrame handler: build the index list once.
// ---------------------------------------------------------------------- //
void d3d_ParticlePreFrame()
{
	uint32 i;
	uint16 curIndex;
	uint16 *pCurIndex;

	if (!g_bParticleIndicesInitted)
	{
		g_bParticleIndicesInitted = 1;

		curIndex = 0;
		pCurIndex = g_ParticleIndices;
		for (i = 0; i < PARTICLE_BATCH_SIZE; i++)
		{
			*pCurIndex++ = curIndex++;
			*pCurIndex++ = curIndex++;
			*pCurIndex++ = curIndex++;

			*pCurIndex++ = curIndex - 3;
			*pCurIndex++ = curIndex - 1;
			*pCurIndex++ = curIndex;
			++curIndex;
		}
	}
}


// ---------------------------------------------------------------------- //
//  0x1002a517 -- the ProcessObject handler.
// ---------------------------------------------------------------------- //
void d3d_ProcessParticles(LTObject* pObject)
{
	d3d_GetVisibleSet()->m_ParticleSystems.Add(pObject);
}


#define MAX(a, b)	((a) > (b) ? (a) : (b))

// ---------------------------------------------------------------------- //
//  0x1002a52e -- draw one particle system, with its blend and fog states.
// ---------------------------------------------------------------------- //
static void d3d_DrawParticleSystem(ViewParams* pContext, LTObject* pSystem)
{
	float fRadius;
	uint32 visOut;
	uint32 srcBlend, destBlend, fogEnable, fogColor;

	fRadius = MAX(pSystem->m_Scale.x, MAX(pSystem->m_Scale.y, pSystem->m_Scale.z)) * ((ParticleSystem*)pSystem)->m_SystemRadius;
	if (!d3d_ClipSphere(&((ParticleSystem*)pSystem)->m_SystemCenter, fRadius,
		(pSystem->m_Flags & FLAG_REALLYCLOSE) ? g_ViewParams.m_ReallyClosePlanes : g_ViewParams.m_ClipPlanes, &visOut))
		return;

	pSystem->m_Flags |= 0x40000000;

	d3d_GetBlendStates(pSystem, &srcBlend, &destBlend, &fogEnable, &fogColor);

	StateSet ssSrcBlend(D3DRS_SRCBLEND, srcBlend);
	StateSet ssDestBlend(D3DRS_DESTBLEND, destBlend);
	StateSet ssFogEnable(D3DRS_FOGENABLE, fogEnable);
	StateSet ssFogColor(D3DRS_FOGCOLOR, fogColor);

	d3d_DrawParticles(pSystem);
}


static void d3d_QueueParticleSystem(ViewParams* pContext, LTObject* pSystem);

// ---------------------------------------------------------------------- //
//  0x1002a6d6 -- queue every visible particle system for the sorted draw.
// ---------------------------------------------------------------------- //
void d3d_DrawParticleSystems()
{
	if (g_CV_DrawParticles)
	{
		VisibleSet* pVisibleSet = d3d_GetVisibleSet();
		pVisibleSet->m_ParticleSystems.Draw(&g_ViewParams, d3d_QueueParticleSystem);
	}
}


// ---------------------------------------------------------------------- //
//  0x1002a6fa
// ---------------------------------------------------------------------- //
static void d3d_QueueParticleSystem(ViewParams* pContext, LTObject* pSystem)
{
	g_pObjectDrawList->Add(pSystem, d3d_DrawParticleSystem);
}
