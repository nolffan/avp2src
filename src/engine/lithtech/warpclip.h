// Clippers of the warped blit.

#ifndef __WARPCLIP_H__
#define __WARPCLIP_H__

class CWarpClipRightQ438
{
public:
	// Out-of-class on purpose: /Ob1 never expands a non-template member
	// declared out of class, which is what the shipped image shows at both
	// call sites.
	void InterpolateQ438(LTWarpPtQ438* pPrev, LTWarpPtQ438* pCur,
	                     LTWarpPtQ438* pOut);
};

class CWarpClipTopQ438
{
public:
	void InterpolateQ438(LTWarpPtQ438* pPrev, LTWarpPtQ438* pCur,
	                     LTWarpPtQ438* pOut);
};

#endif  // __WARPCLIP_H__
