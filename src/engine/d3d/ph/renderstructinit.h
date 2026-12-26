// What the engine hands the renderer to start with.

#ifndef __PH_RENDERSTRUCTINIT_H__
#define __PH_RENDERSTRUCTINIT_H__

struct RenderStructInit
{
	int	m_RendererVersion;                              // 0x000
	RMode	m_Mode;                                     // 0x004
	void*	m_hWnd;                                     // 0x218
};

#endif  // __PH_RENDERSTRUCTINIT_H__
