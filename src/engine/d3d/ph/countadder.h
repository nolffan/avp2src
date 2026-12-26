// The renderer's tick counters (counter.cpp): a count is added to a total
// when its CountAdder goes out of scope.

#ifndef __PH_COUNTADDER_H__
#define __PH_COUNTADDER_H__

#define CSTART_NONE	0

class CounterFinal
{
public:
	CounterFinal(unsigned long startMode=CSTART_NONE);  // 0x10013fb7

	unsigned long	m_Data[2];                          // 0x00
};

typedef CounterFinal Counter;

void			cnt_StartCounterFinal(CounterFinal &cCounter);  // 0x10013fd5
unsigned long	cnt_EndCounterFinal(CounterFinal &cCounter);    // 0x10013fe0

inline void cnt_StartCounter(Counter &cCounter)	{ cnt_StartCounterFinal(cCounter); }
inline unsigned long cnt_EndCounter(Counter &cCounter)	{ return cnt_EndCounterFinal(cCounter); }

class CountAdder
{
public:
	CountAdder(uint32 *pNum)
	{
		m_pNum = pNum;
		cnt_StartCounter(m_Counter);
	}

	~CountAdder()
	{
		*m_pNum += cnt_EndCounter(m_Counter);
	}

	Counter		m_Counter;                              // 0x00
	uint32*		m_pNum;                                 // 0x08
};

#endif  // __PH_COUNTADDER_H__
