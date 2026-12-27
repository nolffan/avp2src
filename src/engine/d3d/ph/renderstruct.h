// The struct the engine and the renderer talk through (the engine's
// g_RenderStruct): its services, the frame's counters, and the entry points
// that RenderDLLSetup fills in.

#ifndef __PH_RENDERSTRUCT_H__
#define __PH_RENDERSTRUCT_H__

struct Attachment;
struct D3DRenderData;
struct RenderBlitRequest;
struct RenderStructInit;
struct SceneDesc;
struct SharedTexture;
class LTObject;
class PFormat;
class TextureData;

typedef void* HLTPARAM;
typedef D3DRenderData* HLTBUFFER;               // a surface's data (d3d_surface.cpp)
typedef struct RenderBlitRequest BlitRequest;   // d3d_surface.cpp's

// The two textures panned over the world in screen space.
struct RenderContext
{
	SharedTexture*	m_pTexture;                         // 0x00
	float	m_fCenterX;                                 // 0x04
	float	m_fCenterY;                                 // 0x08
	float	m_fWidth;                                   // 0x0c
	float	m_fHeight;                                  // 0x10
};

struct RenderStruct
{
	// The engine's.
	LTObject*	(*ProcessAttachment)(LTObject *pObject, Attachment *pAttachment);  // 0x000
	SharedTexture*	(*GetSharedTexture)(const char *pFilename);  // 0x004
	TextureData*	(*GetTexture)(SharedTexture *pTexture, LTBOOL *bFound);  // 0x008
	void	(*FreeTexture)(SharedTexture *pTexture);    // 0x00c
	void	(*RunConsoleString)(char *pString);         // 0x010
	void	(*ConsolePrint)(char *pMsg, ...);           // 0x014
	HLTPARAM	(*GetParameter)(char *pName);           // 0x018
	float	(*GetParameterValueFloat)(HLTPARAM hParam);  // 0x01c
	char*	(*GetParameterValueString)(HLTPARAM hParam);  // 0x020
	void	(*m_pfnPoll)();                             // 0x024
	uint32	(*m_GetTime)();                             // 0x028
	uint8	m_pad_02c[0x30 - 0x2c];
	uint32	(*m_GetTextureFrameCode)();                 // 0x030
	void*	(*Alloc)(uint32 size);                      // 0x034
	void	(*Free)(void *ptr);                         // 0x038
	uint32	m_Width;                                    // 0x03c
	uint32	m_Height;                                   // 0x040
	uint8	m_pad_044[0x48 - 0x44];

	// The counters.
	uint32	m_TextureMemoryUsed;                        // 0x048
	uint32	m_nLightmapBytes;                           // 0x04c
	uint32	m_SystemTextureMemory;                      // 0x050
	uint8	m_pad_054[0x58 - 0x54];
	uint32	m_WorldTicks;                               // 0x058
	uint32	m_WorldFlushTicks;                          // 0x05c
	uint32	m_SortedTicks;                              // 0x060
	uint32	m_ObjectTicks;                              // 0x064
	uint32	m_FlushTicks;                               // 0x068
	uint32	m_SkyTicks;                                 // 0x06c

	// The renderer's.
	int	(*Init)(RenderStructInit *pInit);               // 0x070
	void	(*Term)();                                  // 0x074
	void	(*BindTexture)(SharedTexture *pTexture, LTBOOL bTextureChanged);  // 0x078
	void	(*UnbindTexture)(SharedTexture *pTexture);  // 0x07c
	void	(*RebindWorld)(void *pWorld);               // 0x080
	void*	(*CreateWorld)(void **pWorldData);          // 0x084
	void	(*DestroyWorld)(void *pWorld);              // 0x088
	void	(*Clear)(LTRect *pRect, uint32 flags, LTVector *pClearColor);  // 0x08c
	LTBOOL	(*Start3D)();                               // 0x090
	LTBOOL	(*End3D)();                                 // 0x094
	LTBOOL	(*IsIn3D)();                                // 0x098
	LTBOOL	(*StartOptimized2D)();                      // 0x09c
	void	(*EndOptimized2D)();                        // 0x0a0
	LTBOOL	(*IsInOptimized2D)();                       // 0x0a4
	LTBOOL	(*SetOptimized2DBlend)(LTSurfaceBlend blend);  // 0x0a8
	LTBOOL	(*GetOptimized2DBlend)(LTSurfaceBlend *pBlend);  // 0x0ac
	LTBOOL	(*SetOptimized2DColor)(uint32 color);       // 0x0b0
	LTBOOL	(*GetOptimized2DColor)(uint32 *pColor);     // 0x0b4
	LTBOOL	(*RenderScene)(SceneDesc *pScene);          // 0x0b8
	void	(*RenderCommand)(int argc, char **argv);    // 0x0bc
	void*	(*GetHook)(char *pName);                    // 0x0c0
	void	(*SwapBuffers)(uint32 flags);               // 0x0c4
	uint32	(*GetInfoFlags)();                          // 0x0c8
	void	(*GetScreenFormat)(PFormat *pFormat);       // 0x0cc
	HLTBUFFER	(*CreateSurface)(int width, int height);  // 0x0d0
	void	(*DeleteSurface)(HLTBUFFER hSurf);          // 0x0d4
	void	(*GetSurfaceInfo)(HLTBUFFER hSurf, uint32 *pWidth, uint32 *pHeight, long *pPitch);  // 0x0d8
	void*	(*LockSurface)(HLTBUFFER hSurf);            // 0x0dc
	void	(*UnlockSurface)(HLTBUFFER hSurf);          // 0x0e0
	LTBOOL	(*OptimizeSurface)(HLTBUFFER hSurf, uint32 transparentColor);  // 0x0e4
	void	(*UnoptimizeSurface)(HLTBUFFER hSurf);      // 0x0e8
	LTBOOL	(*LockScreen)(int left, int top, int right, int bottom, void **pData, long *pPitch);  // 0x0ec
	void	(*UnlockScreen)();                          // 0x0f0
	void	(*BlitToScreen)(BlitRequest *pRequest);     // 0x0f4
	LTBOOL	(*WarpToScreen)(BlitRequest *pRequest);     // 0x0f8
	void	(*MakeScreenShot)(const char *pFilename);   // 0x0fc
	void	(*ReadConsoleVariables)();                  // 0x100
	void	(*BlitFromScreen)(BlitRequest *pRequest);   // 0x104

	// What the scene is drawn with.
	uint8	m_pad_108[0x10c - 0x108];
	union // 0x10c
	{
		SharedTexture*	m_pEnvMap;
		LTBOOL	m_bEnvMapEnable;                    //       the same, as a yes or no
	};
	RenderContext	m_Context[2];                       // 0x110
	LTVector	m_vSunDir;                              // 0x138
	LTVector	m_vSunColor;                            // 0x144
};

#endif  // __PH_RENDERSTRUCT_H__
