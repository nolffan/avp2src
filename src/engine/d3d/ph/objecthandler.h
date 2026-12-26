// The renderer's handler of one type of object: a row of drawobjects.cpp's
// table (0x1004da88), whose symbol is the start of the first row.  Declare it
// whole: with a shorter record the displacements are masked relocations, so the
// bytes still match, and the link resolves to the wrong hook.

#ifndef __PH_OBJECTHANDLER_H__
#define __PH_OBJECTHANDLER_H__

class LTObject;

struct ObjectHandler
{
	void		(*m_ModuleInit)();                      // 0x00
	void		(*m_ModuleTerm)();                      // 0x04
	uint32		m_bModuleInitted;                       // 0x08
	void		(*m_PreFrameFn)();                      // 0x0c
	void		(*m_ProcessObjectFn)(LTObject *pObject);  // 0x10
};

#endif  // __PH_OBJECTHANDLER_H__
