// What a client has been told of a sound.

#ifndef __SOUNDSTATE_H__
#define __SOUNDSTATE_H__

class CSoundSentState
{
public:
	uint8  m_ChangeFlags;                    // +0x00
	uint8  m_pad_01[0x02 - 0x01];
	uint16 m_Flags;                          // +0x02  the sound's flag word
	uint8  m_Unknown04;                      // +0x04  SoundInstance's +0x3c
	uint8  m_pad_05[0x06 - 0x05];
	uint16 m_nRange;                         // +0x06  min(m_fRadius, 65535)
	uint8  m_nInnerRatio;                    // +0x08  inner/outer * 255, capped
};

#endif  // __SOUNDSTATE_H__
