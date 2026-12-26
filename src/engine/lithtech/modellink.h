// Links between models and their textures.

#ifndef __MODELLINK_H__
#define __MODELLINK_H__

// The texture bank calls the constructor and Init implemented by the network module.
class CModelSub14
{
public:
	CModelSub14();                           // 0x100243f6
	LTBOOL Init(void* pOwner);               // 0x10024409
	void   sub_10024419();                   // 0x10024419
	LTBOOL Walk(void* pArg1, void* pArg2);   // 0x10024431 (netobj.cpp's WalkQ458)

	void*  m_pHead;                          // 0x00
	void*  m_pOwner;                         // 0x04
};

#endif  // __MODELLINK_H__
