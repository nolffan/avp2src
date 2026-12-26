// The cursor manager.

#ifndef __CURSORTYPES_H__
#define __CURSORTYPES_H__

#include "clientmgrlayout.h"

class CClientCursorProxy
{
public:
	uint8                 m_pad_00[0x04];    // 0x000  the vptr
	CClientMgr* m_pClientMgr;      // 0x004

	LTRESULT SetCursorMode(CursorMode cMode);                          // 0x00405dc0
	LTRESULT GetCursorMode(CursorMode& cMode);                         // 0x00405df0
	LTRESULT IsCursorModeAvailable(CursorMode cMode);                  // 0x00405e20
	LTRESULT LoadCursorBitmapResource(const char* pName,
	                                  HLTCURSOR& hCursor);             // 0x00405e50
	LTRESULT FreeCursor(const HLTCURSOR hCursor);                      // 0x00405e80
	LTRESULT SetCursor(HLTCURSOR hCursor);                             // 0x00405eb0
	LTRESULT IsValidCursor(HLTCURSOR hCursor);                         // 0x00405ee0
	LTRESULT RefreshCursor();                                          // 0x00405f10
};

#endif  // __CURSORTYPES_H__
