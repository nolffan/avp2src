// Direct3D 7's device for the files built without <d3d.h>: its slots in their
// order, and the state and flag values those files use.

#ifndef __PH_D3DDEVICE7_H__
#define __PH_D3DDEVICE7_H__

#define D3DRS_ZENABLE                       7
#define D3DRS_FILLMODE                      8
#define D3DRS_ZWRITEENABLE                  14
#define D3DRS_SRCBLEND                      19
#define D3DRS_DESTBLEND                     20
#define D3DRS_ALPHABLENDENABLE              27
#define D3DRS_FOGENABLE                     28
#define D3DRS_FOGCOLOR                      34

#define D3DRENDERSTATE_ZENABLE              7
#define D3DRENDERSTATE_ZWRITEENABLE         14
#define D3DRENDERSTATE_SRCBLEND             19
#define D3DRENDERSTATE_DESTBLEND            20
#define D3DRENDERSTATE_ALPHABLENDENABLE     27
#define D3DRENDERSTATE_FOGENABLE            28

#define D3DTSS_COLOROP                      1
#define D3DTSS_COLORARG1                    2
#define D3DTSS_COLORARG2                    3
#define D3DTSS_ALPHAOP                      4
#define D3DTSS_ALPHAARG1                    5
#define D3DTSS_ALPHAARG2                    6
#define D3DTSS_BUMPENVMAT00                 7
#define D3DTSS_BUMPENVMAT01                 8
#define D3DTSS_BUMPENVMAT10                 9
#define D3DTSS_BUMPENVMAT11                 10
#define D3DTSS_TEXCOORDINDEX                11
#define D3DTSS_ADDRESS                      12
#define D3DTSS_MAGFILTER                    16
#define D3DTSS_MINFILTER                    17

#define D3DTOP_DISABLE                      1
#define D3DTOP_SELECTARG1                   2
#define D3DTOP_SELECTARG2                   3
#define D3DTOP_MODULATE                     4
#define D3DTOP_ADD                          7
#define D3DTOP_ADDSIGNED                    8
#define D3DTOP_BUMPENVMAP                   22

#define D3DTA_CURRENT                       1
#define D3DTA_TEXTURE                       2

#define D3DTADDRESS_WRAP                    1
#define D3DTADDRESS_CLAMP                   3

#define D3DBLEND_ZERO                       1
#define D3DBLEND_ONE                        2
#define D3DBLEND_SRCCOLOR                   3
#define D3DBLEND_INVSRCCOLOR                4
#define D3DBLEND_SRCALPHA                   5
#define D3DBLEND_INVSRCALPHA                6

#define D3DPT_LINELIST                      2
#define D3DPT_TRIANGLELIST                  4
#define D3DPT_TRIANGLEFAN                   6

#define D3DFILL_WIREFRAME                   2

#define D3DFVF_TLVERTEX                     0x1c4

#define D3DTFG_LINEAR                       2
#define D3DTFN_LINEAR                       2

// The state enumerations are part of the mangled names of what takes them.
typedef uint32 D3DRENDERSTATETYPE;             // the states here are macros
enum _D3DTEXTURESTAGESTATETYPE { D3DTSS_FORCE_DWORD = 0x7fffffff };
typedef enum _D3DTEXTURESTAGESTATETYPE D3DTEXTURESTAGESTATETYPE;

struct IDirect3DDevice7
{
public:
	virtual long __stdcall QueryInterface(void*, void**) = 0;
	virtual uint32  __stdcall AddRef() = 0;
	virtual uint32  __stdcall Release() = 0;
	virtual long __stdcall GetCaps(void*) = 0;
	virtual long __stdcall EnumTextureFormats(void*, void*) = 0;
	virtual long __stdcall BeginScene() = 0;
	virtual long __stdcall EndScene() = 0;
	virtual long __stdcall GetDirect3D(void**) = 0;
	virtual long __stdcall SetRenderTarget(void*, uint32) = 0;
	virtual long __stdcall GetRenderTarget(void**) = 0;
	virtual long __stdcall Clear(uint32, void*, uint32, uint32, float, uint32) = 0;
	virtual long __stdcall SetTransform(uint32, void*) = 0;
	virtual long __stdcall GetTransform(uint32, void*) = 0;
	virtual long __stdcall SetViewport(void*) = 0;
	virtual long __stdcall MultiplyTransform(uint32, void*) = 0;
	virtual long __stdcall GetViewport(void*) = 0;
	virtual long __stdcall SetMaterial(void*) = 0;
	virtual long __stdcall GetMaterial(void*) = 0;
	virtual long __stdcall SetLight(uint32, void*) = 0;
	virtual long __stdcall GetLight(uint32, void*) = 0;
	virtual long __stdcall SetRenderState(uint32 state, uint32 value) = 0;
	virtual long __stdcall GetRenderState(uint32 state, uint32* pValue) = 0;
	virtual long __stdcall BeginStateBlock() = 0;
	virtual long __stdcall EndStateBlock(uint32*) = 0;
	virtual long __stdcall PreLoad(void*) = 0;
	virtual long __stdcall DrawPrimitive(uint32 type, uint32 fvf, void* pVerts,
									 uint32 nVerts, uint32 flags) = 0;
	virtual long __stdcall DrawIndexedPrimitive(uint32, uint32, void*, uint32, uint16*, uint32, uint32) = 0;
	virtual long __stdcall SetClipStatus(void*) = 0;
	virtual long __stdcall GetClipStatus(void*) = 0;
	virtual long __stdcall DrawPrimitiveStrided(uint32, uint32, void*, uint32, uint32) = 0;
	virtual long __stdcall DrawIndexedPrimitiveStrided(uint32, uint32, void*, uint32, uint16*, uint32, uint32) = 0;
	virtual long __stdcall DrawPrimitiveVB(void*, uint32, uint32, uint32) = 0;
	virtual long __stdcall DrawIndexedPrimitiveVB(void*, uint32, uint32, uint16*, uint32, uint32) = 0;
	virtual long __stdcall ComputeSphereVisibility(void*, float*, uint32, uint32, uint32*) = 0;
	virtual long __stdcall GetTexture(uint32, void**) = 0;
	virtual long __stdcall SetTexture(uint32, void*) = 0;
	virtual long __stdcall GetTextureStageState(uint32 stage, uint32 type, uint32* pValue) = 0;
	virtual long __stdcall SetTextureStageState(uint32 stage, uint32 type, uint32 value) = 0;
};

#endif  // __PH_D3DDEVICE7_H__
