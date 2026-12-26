// The renderer's console variable.

#ifndef __PH_CONSOLEVAR_H__
#define __PH_CONSOLEVAR_H__

class CD3DConVar
{
public:
	CD3DConVar(const char* pName, float fDefault, int32* pnValue, float* pfValue);  // 0x10011f36

	int32		m_nValue;                               // 0x00
	float		m_fValue;                               // 0x04
	float		m_fDefault;                             // 0x08
	int32*		m_pnValue;                              // 0x0c
	float*		m_pfValue;                              // 0x10
	const char*	m_pName;                                // 0x14
	void*		m_hParam;                               // 0x18  the engine's HLTPARAM
	CD3DConVar*	m_pNext;                                // 0x1c
};

#endif  // __PH_CONSOLEVAR_H__
