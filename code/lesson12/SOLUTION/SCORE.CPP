// score.cpp : implementation of the CHighScore class
//

#include "stdafx.h"
#include "score.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHighScore

// Schema 2: with the date
IMPLEMENT_SERIAL(CHighScore, CObject, 2)

CHighScore::CHighScore()
{
	m_lPoints = 0;
	m_nLines  = 0;
	m_nLevel  = 0;
}

CHighScore::CHighScore(const CString& strName, long lPoints,
                       int nLines, int nLevel)
{
	m_strName = strName;
	m_lPoints = lPoints;
	m_nLines  = nLines;
	m_nLevel  = nLevel;
	m_time    = CTime::GetCurrentTime();
}

/////////////////////////////////////////////////////////////////////////////
// CHighScore serialization

// An archive has no operators for int, whose size depends on the
// compiler. The lines and the level are written as WORD, 2 bytes.
void CHighScore::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);

	if (ar.IsStoring())
	{
		ar << m_strName << m_lPoints << (WORD)m_nLines << (WORD)m_nLevel
		   << m_time;
	}
	else
	{
		WORD wLines, wLevel;
		ar >> m_strName >> m_lPoints >> wLines >> wLevel >> m_time;
		m_nLines = wLines;
		m_nLevel = wLevel;
	}
}
