// The client input, as the console sees it.

#ifndef __CLIENTINPUTVIEW_H__
#define __CLIENTINPUTVIEW_H__

#include "ltbasedefs.h"
class CClientInput
{
public:
	uint8 m_pad_00[0x10];
	void     (*PlayJoystickEffect)(CClientInput* pInput, char* pEffectName,
	                               float x, float y);                      // 0x10
	uint8 m_pad_14[0x24 - 0x14];
	LTBOOL   (*EnableDevice)(CClientInput* pInput, char* strDeviceName);   // 0x24
	uint8 m_pad_28[0x34 - 0x28];
	DeviceBinding* (*GetDeviceBindings)(uint32 nDevice);                   // 0x34
	void     (*FreeDeviceBindings)(DeviceBinding* pBindings);              // 0x38
	LTBOOL   (*StartDeviceTrack)(CClientInput* pInput, uint32 nDevices,
	                             uint32 nBufferSize);                      // 0x3c
	LTBOOL   (*TrackDevice)(DeviceInput* pInputArray, uint32* pnInOut);     // 0x40
	LTBOOL   (*EndDeviceTrack)();                                          // 0x44
	DeviceObject* (*GetDeviceObjects)(uint32 nDeviceFlags);                // 0x48
	void     (*FreeDeviceObjects)(DeviceObject* pList);                    // 0x4c
	LTBOOL   (*GetDeviceName)(uint32 nDeviceType, char* pStrBuffer,
	                          uint32 nBufferSize);                         // 0x50
	LTBOOL   (*IsDeviceEnabled)(char* strDeviceName);                      // 0x54
};

#endif  // __CLIENTINPUTVIEW_H__
