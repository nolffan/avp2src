// The server's class and object records.

#ifndef __SERVERINFO_H__
#define __SERVERINFO_H__

// Use the complete server class metadata. Preserve the alias at 0x24 and static object at 0x48.
class CClassStats;
class CClassInfo
{
public:
	char*        m_pClassName;               // 0x00
	uint8        m_pad_04[0x24 - 0x04];
	// 0x24: one internal pointer table. Slot 0 is the SDK ClassDef — HCLASS
	// is a CClassInfo*, and the reflection methods (GetNumClassProps,
	// GetClassProp, GetClassName) walk the property chain through it —
	// while CClassMgr::m_nIndex indexes the same table for the
	// per-class tick records, so the stats slot is never zero.
	union {
		struct ClassDef* m_pClassDef;        // 0x24
		CClassStats*     m_Stats[1];         // 0x24 + 4*m_ClassStatsSlot
	};
	uint8        m_pad_28[0x48 - 0x28];
	class LTObject* m_pStaticObject;         // 0x48  si_GetStaticObject's answer;
	                                         //       null for most classes
};

class CObjInfo
{
public:
	uint16 m_ChangeFlags;                    // +0x00
	uint8  m_nSoundFlags;                    // +0x02  cleared at world entry
	uint8  m_Unknown03;                      // +0x03
};

class CObjectMapEntry
{
public:
	uint8  m_nFlags;                         // +0x00  zeroed on removal
	uint8  m_pad_01[0x04 - 0x01];
	void*  m_pRecord;                        // +0x04  zeroed on removal
};

#endif  // __SERVERINFO_H__
