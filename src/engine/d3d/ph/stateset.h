// A render state or a texture stage state set for as long as the object lives:
// the constructor saves the old value, the destructor puts it back.

#ifndef __PH_STATESET_H__
#define __PH_STATESET_H__

extern struct IDirect3DDevice7*	g_pD3DDevice;           // 0x100638c8 (d3d_init.cpp)

class StateSet
{
public:
	StateSet(D3DRENDERSTATETYPE state, uint32 val)
	{
		m_State = state;
		g_pD3DDevice->GetRenderState(state, (unsigned long *)&m_OldVal);
		g_pD3DDevice->SetRenderState(state, val);
	}

	~StateSet()
	{
		g_pD3DDevice->SetRenderState(m_State, m_OldVal);
	}

	D3DRENDERSTATETYPE	m_State;                        // 0x00
	uint32	m_OldVal;                                   // 0x04
};

class StageStateSet
{
public:
	StageStateSet(uint32 stage, D3DTEXTURESTAGESTATETYPE state, uint32 val);  // 0x1000a48c (drawworld.cpp)
	~StageStateSet();                                   // 0x1000a4d1

	uint32	m_Stage;                                    // 0x00
	D3DTEXTURESTAGESTATETYPE	m_State;                // 0x04
	uint32	m_OldVal;                                   // 0x08
};

#endif  // __PH_STATESET_H__
