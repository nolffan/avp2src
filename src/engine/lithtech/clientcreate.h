// What the client's object creator works from: the files of an object and the
// struct it was asked for.

#ifndef __CLIENTCREATE_H__
#define __CLIENTCREATE_H__

#include "clientfileref.h"

// AVP2: four skins, and a flag after the create struct that the request's
// constructor sets (`movl $0x1,0x50(%esp)`, AvP2 1.0.9.6 0x004054ba; Primal
// Hunt 0x00405cb7). PH: one more file ahead of the struct -- the model's
// extra texture (ObjectCreateStruct's m_ExtraTextureName; read after the
// skins, 0x00495b4f..0x00495bd3) -- so the struct is at +0x48 and the flag at
// +0x4c. The unit gives MAX_MODEL_TEXTURES and ObjectCreateStruct.
class CClientCreateRequest
{
public:
#ifdef CLIENTCREATE_CONSTRUCTOR             // the units that build a request; anywhere
                                            // else VC6 would emit its array helper
	CClientCreateRequest() { m_pStruct = 0; m_bResetAnimations = 1; }
#endif

	CClientFileRef             m_ObjectFile;                     // 0x00
	CClientFileRef             m_SkinFiles[MAX_MODEL_TEXTURES];  // 0x0c
#ifdef PRIMAL_HUNT
	CClientFileRef             m_ExtraFile;                      // 0x3c
#endif
	struct ObjectCreateStruct* m_pStruct;                        // 0x3c (PH 0x48)
	unsigned long              m_bResetAnimations;               // 0x40 (PH 0x4c)
};

#endif  // __CLIENTCREATE_H__
