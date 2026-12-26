// The frame's translucent objects, drawn from the farthest (drawobjects.cpp,
// which has the whole class).

#ifndef __PH_OBJECTDRAWLIST_H__
#define __PH_OBJECTDRAWLIST_H__

struct ViewParams;
class LTObject;

class ObjectDrawList
{
public:
	void	Add(LTObject* pObject, void (*fn)(ViewParams* pContext, LTObject* pObject));  // 0x10029980
};

#endif  // __PH_OBJECTDRAWLIST_H__
