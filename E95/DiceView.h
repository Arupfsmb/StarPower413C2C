#pragma once

class CSiteItem {
public:
	BOOL bSel;
	short n;
	float X, Y, W, H;
	CSiteItem() {
		n = 0;
		bSel = FALSE;
	}
	void Sel() {
		bSel = TRUE;
	}
	void Desel() {
		bSel = FALSE;
	}
	void Set(short nn, float fX, float fY, float fW, float fH) {
		n = nn;
		X = fX; Y = fY; W = fW; H = fH;
	}
};

class CDiceView : public CStatic {
	DECLARE_DYNAMIC(CDiceView)

public:
	CDiceView();
	virtual ~CDiceView();

protected:
	DECLARE_MESSAGE_MAP()
public:
	COLORREF m_bgColor;
	CPtrList Sites;
	float iX, iY;
public:
	void SetSelectAll();
	void ClearSelectAll();
	afx_msg void OnPaint();
	void Redraw(void);
	void Draw(CDC* pDC);
	void AddCell(float cx, float cy, float wd, float ht, short n);
	void Clear(void);
	void Locate(float fX, float fY);
	void GetCoor(POINT& coord, float& fX, float& fY);
};
