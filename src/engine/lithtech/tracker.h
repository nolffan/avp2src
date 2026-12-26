// The animation tracker.

#ifndef __TRACKER_H__
#define __TRACKER_H__

// Both loaders pass a 0x14 tracker to the same sprite initialization function.
class CSpriteFrameQ474;
class CSpriteTrackerQ474
{
public:
	uint8             m_pad_00[0x08];
	CSpriteFrameQ474* m_pFrame08;                              // 0x08
	uint8             m_pad_0c[0x14 - 0x0c];
};

#endif  // __TRACKER_H__
