// The struct the engine and the renderer talk through: the engine's services,
// the frame's counters, the entry points that d3d.ren's RenderDLLSetup fills
// in, and what the scene is drawn with.  clientrender.cpp defines the one
// object, g_RenderStruct; g_pRender points at it while a renderer is up.
// The renderer's side of it is src/engine/d3d/ph/renderstruct.h.
//
// AvP2 and Primal Hunt have two renderer entries and one engine dword more
// than NOLF.  The 0x004b.... addresses in the sources are NOLF's.

#ifndef __RENDERSTRUCT_H__
#define __RENDERSTRUCT_H__

#include "ltbasedefs.h"

class CIBlitRequest;
class LTRect;
class SharedTexture;
struct RenderStructInit;
struct RenderWorldRequest;
struct SceneDescQ5;

// The two textures panned over the world in screen space.
class PanInfo
{
public:
	SharedTexture* m_pTexture;                                  // 0x00
	LTFLOAT        m_xOffset;                                   // 0x04
	LTFLOAT        m_zOffset;                                   // 0x08
	LTFLOAT        m_xScale;                                    // 0x0c
	LTFLOAT        m_zScale;                                    // 0x10
};

class RenderStruct
{
public:
	// The engine's services (r_InitRenderStruct).
	void*    m_pfnCreateClientObject_00;                        // 0x000
	void*    m_pfnLoadTexture_04;                               // 0x004
	void*    m_pfnGetTextureData_08;                            // 0x008
	void*    m_pfnFreeTextureData_0c;                           // 0x00c
	void*    m_pfnConsolePrint_10;                              // 0x010
	void*    m_pfnConsolePrintf_14;                             // 0x014
	void*    m_pfnGetConsoleVar_18;                             // 0x018
	void*    m_pfnGetVarValueFloat_1c;                          // 0x01c
	void*    m_pfnGetVarValueString_20;                         // 0x020
	void*    m_pfnEmpty_24;                                     // 0x024
	void*    m_pfnShellSlot0_28;                                // 0x028
	void*    m_pfnShellSlot1_2c;                                // 0x02c
	void*    m_pfnNextFrameCode;                                 // 0x030
	void*    m_pfnAlloc_34;                                     // 0x034
	void*    m_pfnFree_38;                                      // 0x038

	// The screen.
	int      m_Width;                                           // 0x03c
	int      m_Height;                                          // 0x040
	int      m_bInited;                                         // 0x044  the renderer is up
	uint8    m_pad_048[0x58 - 0x48];                            // 0x048

	// The frame's counters, under the names the engine prints them with.
	uint32   m_nTagVisibleLeaves;                               // 0x058
	uint32   m_nFlushObjectQueues;                              // 0x05c
	uint32   m_nModels;                                         // 0x060
	uint32   m_nWorldModels;                                    // 0x064
	uint32   m_nTranslucent;                                    // 0x068
	uint32   m_SkyTicks;                                        // 0x06c  neither engine uses it

	// The renderer's entry points.
	int      (*Init)(RenderStructInit* pInit);                  // 0x070
	void     (*Term)();                                         // 0x074
	void     (*BindTexture)(SharedTexture* pTexture, LTBOOL bChanged);  // 0x078
	void     (*UnbindTexture)(SharedTexture* pTexture);         // 0x07c
	void     (*RebindLightmaps)(void* pLightmapData);           // 0x080
	void*    (*CreateWorld)(RenderWorldRequest* pRequest);      // 0x084
	void     (*DestroyWorld)(void* pRenderWorld);               // 0x088
	void     (*ClearScreen)(LTRect* pRect, uint32 dwFlags, LTVector* pColor);  // 0x08c
	void     (*Start3D)();                                      // 0x090
	void     (*End3D)();                                        // 0x094
	LTBOOL   (*IsIn3D)();                                       // 0x098
	void     (*StartOptimized2D)();                             // 0x09c
	void     (*EndOptimized2D)();                               // 0x0a0
	LTBOOL   (*IsInOptimized2D)();                              // 0x0a4
	LTBOOL   (*SetOptimized2DBlend)(LTSurfaceBlend blend);      // 0x0a8
	LTBOOL   (*GetOptimized2DBlend)(LTSurfaceBlend* pBlend);    // 0x0ac
	LTBOOL   (*SetOptimized2DColor)(HLTCOLOR hColor);           // 0x0b0
	LTBOOL   (*GetOptimized2DColor)(HLTCOLOR* pColor);          // 0x0b4
	LTBOOL   (*RenderScene)(SceneDescQ5* pScene);               // 0x0b8
	void     (*RenderCommand)(int argc, char** argv);           // 0x0bc
	void*    (*GetHook)(char* pName);                           // 0x0c0
	void     (*FlipScreen)(uint32 dwFlags);                     // 0x0c4
	uint32   (*GetInfoFlags)();                                 // 0x0c8
	void     (*GetScreenFormat)(void* pFormat);                 // 0x0cc  a PFormat to fill in
	void*    (*CreateSurface)(uint32 nWidth, uint32 nHeight);   // 0x0d0
	void     (*DestroySurface)(void* pRenderData);              // 0x0d4
	void     (*GetSurfaceInfo)(void* pRenderData, uint32* pWidth,
	                           uint32* pHeight, uint32* pPitch);  // 0x0d8
	void*    (*LockSurface)(void* pRenderData);                 // 0x0dc
	void     (*UnlockSurface)(void* pRenderData);               // 0x0e0
	LTBOOL   (*OptimizeSurface)(void* pRenderData, HLTCOLOR hTransColor);  // 0x0e4
	void     (*UnoptimizeSurface)(void* pRenderData);           // 0x0e8
	LTBOOL   (*LockScreen)(int nLeft, int nTop, int nRight, int nBottom,
	                       void** ppPixels, uint32* pPitch);    // 0x0ec
	void     (*UnlockScreen)();                                 // 0x0f0
	void     (*BlitToScreen)(CIBlitRequest* pRequest);          // 0x0f4
	LTBOOL   (*WarpToScreen)(CIBlitRequest* pRequest);          // 0x0f8
	void     (*MakeScreenShot)(char* pFilename);                // 0x0fc
	void     (*ReadConsoleVars)();                              // 0x100
	void     (*BlitFromScreen)(CIBlitRequest* pRequest);        // 0x104

	// What the scene is drawn with.  r_InitRenderStruct can clear all that is
	// above this line and keep the rest.
	uint8    m_pad_108[0x10c - 0x108];                          // 0x108
	SharedTexture* m_pEnvMapTexture;                            // 0x10c
	PanInfo  m_GlobalPanInfo[2];                                // 0x110
	LTVector m_GlobalLightDir;                                  // 0x138
	LTVector m_GlobalLightColor;                                // 0x144
	uint32   m_nAmbientLight;                                   // 0x150  0 to 255, unsigned
	uint32   m_dwDirtyFlags;                                    // 0x154
};

extern RenderStruct  g_RenderStruct;
extern RenderStruct* g_pRender;

#endif  // __RENDERSTRUCT_H__
