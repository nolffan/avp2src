// The lightmap texture pools (lmsurfaces.cpp's g_LightmapPages, 0x1008067c).

#ifndef __PH_LIGHTMAPPAGES_H__
#define __PH_LIGHTMAPPAGES_H__

class CLightmapPages
{
public:
				CLightmapPages();

	void		Reset();                                // 0x10035c00 (its body overwrites ecx, never reads this)
	void		Term();                                 // 0x10035c24
	void		SetAllocator(void* (*fn)(uint32 width, uint32 height, uint32 caps));  // 0x10035b7b
};

#endif  // __PH_LIGHTMAPPAGES_H__
