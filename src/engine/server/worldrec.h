// World records that smgr.cpp and commonmodel.cpp share.

#ifndef __WORLDREC_H__
#define __WORLDREC_H__

// Use the owning world record and the matching Term and Clear declarations.
class CWorldGeom;
class CWorldSubFCView
{
public:
	void*  m_pData;                          // +0x00

	void Term();                             // 0x10014295
	void Clear();                            // 0x1001424e  CWorldSubFC::Clear
};

class CServerWorldRec
{
public:
	CServerWorldRec();                       // 0x10007ead
	// 0x10007eb9 -- five bytes, `jmp 0x10007ecc`: the destructor is Term.
	// LDelete_Array's BaseDelete for this sixteen-byte element (0x1000d22c)
	// calls it directly, once per record.
	~CServerWorldRec();                      // 0x10007eb9

	// 0x10007ebe — the record back to empty: one `xor eax,eax` and four
	// stores, in field order. It leaves the zero register in eax, so it is
	// an ordinary void member and not the constructor (a VC6 constructor
	// ends `mov %ecx,%eax`); 0x10007ead is the constructor and its whole
	// body is a call to this, and 0x10007ecc (Term) calls it again after
	// giving the two geometry objects back (name ours).
	void Clear();                            // 0x10007ebe

	// 0x10007ecc — the record emptied: each of the two geometry objects
	// is given back if its own flag bit is set, and then Clear. The
	// `delete` is expanded (destructor, then operator delete, under
	// delete's own null test), and the destructor it reaches is
	// 0x1000abe5 -- ~CWorldBsp, called NON-virtually, so the pointer's
	// static type in the shipped source is the concrete world and the
	// abstract view below is ours. Relocations are masked, so which
	// destructor the `call` names costs nothing here.
	void Term();                             // 0x10007ecc

	uint32      m_Flags;                     // 0x00
	CWorldGeom* m_pWorldBsp;                 // 0x04
	CWorldGeom* m_pOriginal;                 // 0x08
	CWorldGeom* m_pCurrent;                  // 0x0c
};

// Server lighting samples use blue, green and red in that order. Leave alpha untouched.
class CShadeSample
{
public:
	uint8 m_b;                               // 0x00
	uint8 m_g;                               // 0x01
	uint8 m_r;                               // 0x02
	uint8 m_a;                               // 0x03  never assigned
};

#endif  // __WORLDREC_H__
