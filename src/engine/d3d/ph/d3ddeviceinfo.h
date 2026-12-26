// A Direct3D device the enumeration found (gdenum.cpp).

#ifndef __PH_D3DDEVICEINFO_H__
#define __PH_D3DDEVICEINFO_H__

struct D3DDeviceInfo
{
	LTLink			m_Link;                             // 0x00
	LTBOOL			m_bHardware;                        // 0x0c
	GUID			m_DriverGUID;                       // 0x10
	GUID*			m_pDriverGUID;                      // 0x20
	char			m_Name[100];                        // 0x24
	char			m_Desc[100];                        // 0x88
};

#endif  // __PH_D3DDEVICEINFO_H__
