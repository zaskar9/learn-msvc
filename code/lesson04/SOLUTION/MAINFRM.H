// mainfrm.h : The main window, which draws the board.
//
// Learn Visual C++ 1.0, Lesson 4.

class CMainFrame : public CFrameWnd
{
public:
    CMainFrame();

protected:
    // GDI objects. Their destructors delete them.
    CBrush  m_abrPiece[7];          // one brush per piece colour
    CBitmap m_bmTitle;
    CBitmap m_bmScore;
    CFont   m_fontScore;

    // Drawing helpers
    void DrawCell(CDC* pDC, int col, int row, CBrush* pBrush);
    void DrawPiece(CDC* pDC, int nPiece, int nRot, int col, int row);
    void DrawFrame(CDC* pDC);
    void DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y);
    void DrawScore(CDC* pDC, int nLines, int nPoints, int nLevel);

    // Message handlers
    afx_msg void OnPaint();
    afx_msg void OnExit();
    afx_msg void OnHowToPlay();
    afx_msg void OnAbout();

    DECLARE_MESSAGE_MAP()
};
