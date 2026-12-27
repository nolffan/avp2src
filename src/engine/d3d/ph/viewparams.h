// The renderer's view: its window, planes and transforms.

#ifndef __PH_VIEWPARAMS_H__
#define __PH_VIEWPARAMS_H__

// The window on the view plane (names ours).
struct ViewBox
{
	float		m_fOffX;                                // 0x00  the centre of projection
	float		m_fOffY;                                // 0x04
	float		m_fFocal;                               // 0x08
	float		m_fHalfW;                               // 0x0c  the window
	float		m_fHalfH;                               // 0x10
	float		m_fNear;                                // 0x14
	float		m_fFar;                                 // 0x18
};

// common_draw.cpp builds one; every pass reads it.
struct ViewParams
{
	void		SetCameraPos(LTVector vPos);            // 0x1000ff40 (d3d_viewparams.cpp)

	ViewBox		m_ViewBox;                              // 0x000
	LTRect		m_Rect;                                 // 0x01c
	float		m_fScreenMinX;                          // 0x02c
	float		m_fScreenMaxX;                          // 0x030  the last pixel's
	float		m_fScreenMinY;                          // 0x034
	float		m_fScreenMaxY;                          // 0x038
	int32		m_ClipLeft;                             // 0x03c
	int32		m_ClipTop;                              // 0x040
	int32		m_ClipRight;                            // 0x044
	int32		m_ClipBottom;                           // 0x048
	float		m_xFov;                                 // 0x04c
	float		m_yFov;                                 // 0x050
	float		m_fScreenWidth;                         // 0x054
	float		m_fScreenHeight;                        // 0x058
	float		m_fHalfWidth;                           // 0x05c
	float		m_fHalfHeight;                          // 0x060
	float		m_fInvHalfWidth;                        // 0x064
	float		m_fInvHalfHeight;                       // 0x068
	float		m_fCenterX;                             // 0x06c
	float		m_fCenterY;                             // 0x070
	float		m_fScaleX;                              // 0x074
	float		m_fScaleY;                              // 0x078
	float		m_fInvScaleX;                           // 0x07c
	float		m_fInvScaleY;                           // 0x080
	float		m_fScaleXY;                             // 0x084
	float		m_NearZ;                                // 0x088
	float		m_FarZ;                                 // 0x08c
	float		m_FarZ2;                                // 0x090  the far clip
	float		m_fFovXScale;                           // 0x094  the scale of sprites and particles
	float		m_fFovYScale;                           // 0x098
	LTMatrix	m_mInvView;                             // 0x09c  the camera's transform
	LTMatrix	m_mView;                                // 0x0dc
	LTMatrix	m_mFarProjection;                       // 0x11c
	LTMatrix	m_mWorldToCamera;                       // 0x15c
	LTMatrix	m_mProjection;                          // 0x19c  the device's times the projection
	LTMatrix	m_mFullTransform;                       // 0x1dc
	LTMatrix	m_mWorld;                               // 0x21c  the identity
	LTMatrix	m_mShear;                               // 0x25c  really close models: the fov
	LTMatrix	m_mShearView;                           // 0x29c  the fov
	LTMatrix	m_mReallyCloseToCamera;                 // 0x2dc
	float		m_fProjScaleX;                          // 0x31c  the projection, as the
	float		m_fProjCenterX;                         // 0x320  clipped polygons are
	float		m_fProjScaleY;                          // 0x324  projected
	float		m_fProjCenterY;                         // 0x328
	float		m_fProjScaleZ;                          // 0x32c
	float		m_fProjOffsetZ;                         // 0x330
	LTVector	m_ViewPoints[5];                        // 0x334  the eye and the far corners
	LTPlane		m_ViewPlanes[6];                        // 0x370  in camera space
	LTPlane		m_ClipPlanes[6];                        // 0x3d0
	LTPlane		m_ReallyClosePlanes[6];                 // 0x430
	LTVector	m_vUp;                                  // 0x490
	LTVector	m_vRight;                               // 0x49c
	LTVector	m_vForward;                             // 0x4a8
	LTVector	m_Pos;                                  // 0x4b4
	LTVector	m_SkyViewPos;                           // 0x4c0
	LTBOOL		m_bMirrorView;                          // 0x4cc  through an odd number of mirrors
	float		m_fMirrorSign;                          // 0x4d0
	uint32		m_bDrawHidden;                          // 0x4d4  drawing through a portal
	LTVector	m_vPortalPos;                           // 0x4d8
	LTVector	m_vCameraPos;                           // 0x4e4  for the fog
	float		m_fVFog;                                // 0x4f0  the camera's vertical fog
	uint32		m_nVFogMode;                            // 0x4f4  0 below it, 1 above, 2 inside
};

#endif  // __PH_VIEWPARAMS_H__
