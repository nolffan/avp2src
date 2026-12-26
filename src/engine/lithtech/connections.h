// The connection list of the client.

#ifndef __CONNECTIONS_H__
#define __CONNECTIONS_H__

// The connection at client manager +0x161c owns the ID and the game mode.
class CClientConnectionView
{
public:
	void RunConsoleString(char* pCommand);             // 0x00413c60

    uint8 m_pad_00[0x34];
    uint32 m_nConnID;
    uint8 m_pad_38[0x84 - 0x38];
	int    m_nGameMode;                      // 0x084  GetGameMode
};

#endif  // __CONNECTIONS_H__
