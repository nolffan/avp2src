// Loaded files and their numbers.

#ifndef __FILEIDS_H__
#define __FILEIDS_H__

// Two file lookup paths in smgr read a 16-bit identifier at +8.
class CSoundIDRec
{
public:
	uint8  m_pad_00[0x08];
	uint16 m_nID;                            // +0x08
};

#endif  // __FILEIDS_H__
