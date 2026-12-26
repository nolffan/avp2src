// Connection events.

#ifndef __NETEVENTS_H__
#define __NETEVENTS_H__

// The network manager and its driver notify the same two-argument slot at +0x10.
class CNetHandlerQ556
{
public:
	virtual void _v00()=0;
	virtual void _v04()=0;
	virtual void _v08()=0;
	virtual void _v0c()=0;
	virtual void Notify(int nEvent, char* pName)=0;                 // 0x10
};

#endif  // __NETEVENTS_H__
