// The renderer's lookup tables (d3d_tables.cpp).

#ifndef __PH_TABLES_H__
#define __PH_TABLES_H__

// 0x10097c00: an identity table, then 256 bytes of 0xff, so a sum of two
// bytes indexes it (into m_Full) clamped.
class CIdentTable
{
public:
			CIdentTable();

	uint8	m_Ident[256];
	uint8	m_Full[256];
};

// 0x10087c00: a * b / 255 for every pair of bytes.
class CMulTable
{
public:
			CMulTable();

	uint8	m_Table[256][256];
};

// 0x10087b00: the fog colour's gamma curve, sqrt(i / 512) * 255.
class CGammaTable
{
public:
			CGammaTable();

	uint8	m_Table[256];
};

extern CIdentTable	g_IdentTable;
extern CMulTable	g_MulTable;
extern CGammaTable	g_GammaTable;

#endif  // __PH_TABLES_H__
