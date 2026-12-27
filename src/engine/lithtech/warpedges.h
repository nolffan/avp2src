// Edges of the warped blit.

#ifndef __WARPEDGES_H__
#define __WARPEDGES_H__

// The warp setup and draw functions exchange 12-byte edges with two 16.16 coordinates.
struct SWarpEdgeQ438
{
	int16  x;                  // 0x00  `mov (%eax),%cx` / `movswl`
	int16  m_pad02;            // 0x02  never touched
	int32  u;                  // 0x04  16.16, the column
	int32  v;                  // 0x08  16.16, the row
};

#endif  // __WARPEDGES_H__
