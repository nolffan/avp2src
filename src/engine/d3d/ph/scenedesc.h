// The scene as the engine hands it to d3d_RenderScene.

#ifndef __PH_SCENEDESC_H__
#define __PH_SCENEDESC_H__

class LTObject;
struct SceneWorld;
struct RenderWorld;

struct SceneDesc
{
	int32		m_DrawMode;                             // 0x000
	uint32*		m_pTicks_Render_Objects;                // 0x004
	uint8		m_pad_008[0x10 - 0x08];
	uint32*		m_pVisTicks;                            // 0x010
	uint32*		m_pTicks_Render_ParticleSystems;        // 0x014
	uint32*		m_pLightTicks;                          // 0x018
	LTVector	m_GlobalModelLightAdd;                  // 0x01c
	uint8		m_pad_028[0x34 - 0x28];
	RenderWorld*	m_pRenderWorld;                     // 0x034
	LTVector	m_GlobalLightDir;                       // 0x038
	LTVector	m_v44;                                  // 0x044
	LTVector	m_GlobalLightScale;                     // 0x050
	LTVector	m_GlobalLightColor;                     // 0x05c
	LTVector	m_FogColor;                             // 0x068
	LTVector	m_GlobalLightAdd;                       // 0x074
	float		m_FrameTime;                            // 0x080
	SkyDef		m_SkyDef;                               // 0x084
	LTObject**	m_SkyObjects;                           // 0x0b4
	int32		m_nSkyObjects;                          // 0x0b8
	LTRect		m_Rect;                                 // 0x0bc
	float		m_xFov;                                 // 0x0cc
	float		m_yFov;                                 // 0x0d0
	float		m_FarZ;                                 // 0x0d4
	LTVector	m_Pos;                                  // 0x0d8  the camera's
	LTRotation	m_Rotation;                             // 0x0e4
	LTObject**	m_pObjectList;                          // 0x0f4
	int			m_ObjectListSize;                       // 0x0f8
	void		(*m_ModelHookFn)(struct ModelHookData* pData, void* pUser);  // 0x0fc
	void*		m_ModelHookUser;                        // 0x100
};

#endif  // __PH_SCENEDESC_H__
