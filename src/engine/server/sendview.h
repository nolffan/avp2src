// The send state of a client.

#ifndef __SENDVIEW_H__
#define __SENDVIEW_H__

// Only the two int SendToConnection(ServerMessage*, NetConnection*, uint32) declarations agree.
class CNetMgrSendView
{
public:
	int SendToConnection(class ServerMessage* pMsg, class NetConnection* pConn,
	                     uint32 flags);      // 0x10021c55
};

#endif  // __SENDVIEW_H__
