// score.h : interface of the CHighScore class
//
/////////////////////////////////////////////////////////////////////////////
// CHighScore: one entry of the high score table. An object, so that it
// can live in an MFC collection and be written to a file.

class CHighScore : public CObject
{
protected: // create from serialization only
	CHighScore();
	DECLARE_SERIAL(CHighScore)

public:
	CHighScore(const CString& strName, long lPoints, int nLines, int nLevel);

// Attributes
public:
	CString m_strName;
	long    m_lPoints;
	int     m_nLines;
	int     m_nLevel;
	CTime   m_time;             // when the game ended

// Implementation
public:
	virtual void Serialize(CArchive& ar);
};
