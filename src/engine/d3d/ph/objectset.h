// The frame's lists of visible objects (tagnodes.cpp), and the list that
// sorts the translucent ones by distance (drawobjects.cpp).

#ifndef __PH_OBJECTSET_H__
#define __PH_OBJECTSET_H__

struct ViewParams;
struct VisibleSet;
class LTObject;

typedef void (*DrawObjectFn)(ViewParams* pContext, LTObject* pObject);

extern void		AddDebugMessage(int32 debugLevel, const char* pMsg, ...);  // 0x10013b13

class BaseObjectSet
{
public:
	BaseObjectSet()
	{
		m_Link.m_pData = this;
		m_nObjects = 0;
		m_pObjects = NULL;
		m_pSetName = "";
		m_nMaxObjects = 0;
	}

	LTBOOL		Init(VisibleSet *pVisibleSet, const char *pSetName);

	LTBOOL		IsEmpty()	{return m_nObjects == 0;}

	void		ClearSet()
	{
		m_nObjects = 0;
	}

#ifdef OBJECTSET_ADD_OUT_OF_LINE              // the files that call Add's own copy
	void		Add(LTObject *pObject);                 // 0x10023797
#else
	void		Add(LTObject *pObject)                    // 0x10023797
	{
		if(m_nObjects < m_nMaxObjects)
		{
			m_pObjects[m_nObjects] = pObject;
			m_nObjects++;
		}
		else
		{
			AddDebugMessage(1, "Set '%s' overflowed", m_pSetName);
		}
	}
#endif

	void		Draw(ViewParams* pContext, DrawObjectFn fn);  // 0x100397e0

	// The objects that pass the filter are kept for later.
	template<class T>
	void		DrawFiltered(ViewParams* pContext, DrawObjectFn fn, T* pTester, BaseObjectSet* pRejects)
	{
		uint32 i;
		LTObject* pObject;

		pRejects->m_nObjects = 0;
		for (i=0; i < m_nObjects; i++)
		{
			pObject = m_pObjects[i];

			if (pObject->m_Flags & FLAG_VISIBLE)
			{
				if (pContext->m_bDrawHidden && (pObject->m_Flags2 & 1))
					continue;
			}
			else
			{
				if (pContext->m_bDrawHidden && !(pObject->m_Flags & 0x400))
					continue;
			}

			if (T::Filter(pObject))
				pRejects->Add(pObject);
			else
				fn(pContext, pObject);
		}
	}

	LTObject**	m_pObjects;                             // 0x00
	uint32	m_nObjects;                                 // 0x04
	LTLink	m_Link;                                     // 0x08
	uint32	m_nMaxObjects;                              // 0x14
	const char*	m_pSetName;                             // 0x18
};

// A set that owns its array.
class AllocSet : public BaseObjectSet
{
public:
	AllocSet();
	~AllocSet()
	{
		Term();
	}

	LTBOOL		Init(VisibleSet *pVisibleSet, const char *pSetName, uint32 defaultMax);
	void		Term();

	LTObject**	m_pArray;                               // 0x1c
};

#endif  // __PH_OBJECTSET_H__
