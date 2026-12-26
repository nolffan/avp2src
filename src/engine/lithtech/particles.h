// Particle records.

#ifndef __PARTICLES_H__
#define __PARTICLES_H__

// The engine extends the SDK particle with position, lifetimes and a back link.
class CClientParticle : public LTParticle
{
public:
	LTVector         m_Pos;                  // 0x024
	LTFLOAT          m_Lifetime;             // 0x030
	LTFLOAT          m_TotalLifetime;        // 0x034
	CClientParticle* m_pPrev;                // 0x038
};

#endif  // __PARTICLES_H__
