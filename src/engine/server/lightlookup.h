// Looking a light up by name.

#ifndef __LIGHTLOOKUP_H__
#define __LIGHTLOOKUP_H__

class CWorldLightAnims
{
public:
	// slot 0: nonzero if the world has an animation of that name, with its
	// handle written through the second argument (name ours).
	virtual LTBOOL FindLightAnim(const char* pName, HLIGHTANIM* phLightAnim) = 0;
};

#endif  // __LIGHTLOOKUP_H__
