// The command line parser of the console.

#ifndef __COMMANDPARSER_H__
#define __COMMANDPARSER_H__

class CommandParser
{
public:
	int Next();                              // 0x10005d3d

	// 0x10005d74 — walk on until a command whose first argument is the given
	// name turns up. A zero minimum still means one: a command with no
	// arguments at all has nothing to match against (name ours).
	// The flag is CASE SENSITIVE, not ignore-case; see console.cpp.
	LTBOOL Find(char* pName, LTBOOL bCaseSensitive, int nMinArgs);

	char* m_ArgPointers[64];                 // 0x0000
	int   m_nArgs;                           // 0x0100
	char* m_pPos;                            // 0x0104
	char  m_ArgBuffer[0x1400];               // 0x0108
};

#endif  // __COMMANDPARSER_H__
