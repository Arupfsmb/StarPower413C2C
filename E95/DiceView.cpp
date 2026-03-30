#include "stdafx.h"
#include "E95.h"
#include "DiceView.h"

IMPLEMENT_DYNAMIC(CDiceView, CStatic)

CDiceView::CDiceView() {
	iX = 9999;
	iY = 9999;
	m_bgColor = RGB(125, 125, 125);
}

CDiceView::~CDiceView() {
	Clear();
}

BEGIN_MESSAGE_MAP(CDiceView, CStatic)
	ON_WM_PAINT()
END_MESSAGE_MAP()

// CDiceView message handlers

void CDiceView::OnPaint() {
	CPaintDC dc(this); // device context for painting
	Redraw();
	// Do not call CStatic::OnPaint() for painting messages
}

void CDiceView::Redraw(void) {
	CDC* pDC = GetDC();
	Draw(pDC);
	ReleaseDC(pDC);
}

#define DIMSON	350.0f

void CDiceView::Draw(CDC* pDC) {
	CString str;
	CRect rc;
	GetClientRect(&rc);
	CRgn Rg;
	Rg.CreateRectRgn(rc.left, rc.top, rc.right, rc.bottom);
	pDC->SelectClipRgn(&Rg);

	pDC->FillSolidRect(rc.left, rc.top, rc.Width(), rc.Height(), m_bgColor);

	float wd = DIMSON;
	float ht = DIMSON;
	float sfX = rc.Width() / wd;
	float sfY = rc.Height() / ht;
	int cx = rc.Width() / 2.0f;
	int cy = rc.Height() / 2.0f;

	pDC->Ellipse(cx - 150 * sfX, cy - 150 * sfY, cx + 150 * sfX, cy + 150 * sfY);
	CBrush* pB1 = new CBrush(RGB(0xC0, 0xC0, 0xC0));
	CBrush* pB2 = new CBrush(RGB(0xFF, 0xD0, 0xD0));
	CBrush* pOldBrush = pDC->SelectObject(pB1);

	pDC->SetBkMode(TRANSPARENT);

	POSITION pos = Sites.GetHeadPosition();
	while (pos) {
		CSiteItem* p = (CSiteItem*)Sites.GetNext(pos);
		if (p) {
			if (p->bSel) {
				pDC->SelectObject(pB1);
				pDC->Rectangle(cx + p->X * sfX, cy - p->Y * sfY, cx + (p->X + p->W) * sfX, cy - (p->Y + p->H) * sfY);
			}
			else {
				pDC->SelectObject(pB2);
				pDC->Rectangle(cx + p->X * sfX, cy - p->Y * sfY, cx + (p->X + p->W) * sfX, cy - (p->Y + p->H) * sfY);
			}
			str.Format("%d", p->n);
			pDC->TextOut(cx + p->X * sfX, cy - (p->Y + p->H) * sfY, str);
		}
	}

	pDC->SelectStockObject(NULL_BRUSH);
	pDC->Ellipse(cx - 150 * sfX, cy - 150 * sfY, cx + 150 * sfX, cy + 150 * sfY);
	pDC->SelectObject(pOldBrush);
	delete pB1;
	delete pB2;
}

void CDiceView::AddCell(float cx, float cy, float wd, float ht, short n) {
	CSiteItem* p = new CSiteItem;
	if (p) {
		p->Set(n, cx, cy, wd, ht);
		Sites.AddTail(p);
		Redraw();
	}
}

void CDiceView::Clear(void) {
	POSITION pos = Sites.GetHeadPosition();
	while (pos) {
		CSiteItem* p = (CSiteItem*)Sites.GetNext(pos);
		if (p) {
			delete p;
		}
	}
	Sites.RemoveAll();
}

void CDiceView::Locate(float fX, float fY) {
	POSITION pos = Sites.GetHeadPosition();
	while (pos) {
		CSiteItem* p = (CSiteItem*)Sites.GetNext(pos);
		if (p) {
			if ((fX >= p->X) && (fX <= (p->X + p->W))) {
				if ((fY >= p->Y) && (fY <= (p->Y + p->H))) {
					if (p->bSel) {
						p->bSel = FALSE;
					}
					else {
						p->bSel = TRUE;
					}
					break;
				}
			}
		}
	}
	Redraw();
}

void CDiceView::GetCoor(POINT& coord, float& fX, float& fY) {
	CRect rc;
	GetClientRect(&rc);
	float wd = DIMSON;
	float ht = DIMSON;
	float sfX = rc.Width() / wd;
	float sfY = rc.Height() / ht;

	ScreenToClient(&coord);
	int cx = coord.x - rc.Width() / 2.0f;
	int cy = coord.y - rc.Height() / 2.0f;

	fX = cx / sfX;
	fY = -cy / sfY;
}

void CDiceView::ClearSelectAll() {
	POSITION pos = Sites.GetHeadPosition();
	while (pos) {
		CSiteItem* p = (CSiteItem*)Sites.GetNext(pos);
		if (p) {
			p->bSel = FALSE;
		}
	}
	Redraw();
}

void CDiceView::SetSelectAll() {
	POSITION pos = Sites.GetHeadPosition();
	while (pos) {
		CSiteItem* p = (CSiteItem*)Sites.GetNext(pos);
		if (p) {
			p->bSel = TRUE;
		}
	}
	Redraw();
}