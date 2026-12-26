// What the renderer draws a scene from, and where to.

#ifndef __PH_RENDERWORLD_H__
#define __PH_RENDERWORLD_H__

struct SceneWorld;
struct SharedTexture;

struct RenderWorld
{
	uint8		m_pad_00[0x08];
	SceneWorld*	m_pSceneWorld;                          // 0x08
	uint16		m_FrameCode;                            // 0x0c
	uint8		m_pad_0e[0x10 - 0x0e];
};

#endif  // __PH_RENDERWORLD_H__
