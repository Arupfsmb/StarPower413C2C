#include "stdafx.h"

#include "Data.h"
#include "glut.h"
#include "MPoint.h"
#include "Recipe413.h"
#include "SRC/DOSUtil.h"
#include "WafMap/OGL/Grapher.h"
#include "WafMap/OGL/Interpolater.h"
#include "WafMap/OGL/InverseDist.h"
#include "WMap.h"
#include "WMDefines.h"
#include <algorithm>
#include "413App.h"

#include "WMapView.h"

#define PI2 6.283185307179586476925286766559f

#define IDT_POPUPMENU	(0x100)

IMPLEMENT_DYNCREATE(CWMapView, CGLView)

BEGIN_MESSAGE_MAP(CWMapView, CGLView)
	ON_WM_RBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_COMMAND(ID_FILE_PRINT, CView::OnFilePrint)
	ON_COMMAND(ID_FILE_PRINT_DIRECT, CView::OnFilePrint)
	ON_COMMAND(/*ID_FILE_PRINT_PREVIEW*/0xE109, CView::OnFilePrintPreview)
	ON_WM_MOUSEACTIVATE()
END_MESSAGE_MAP()

CWMapView::CWMapView() {
	m_nFontBase = 0;
	m_FillMode = GL_LINE;
	m_GridSize = 61;

	//CString inifile(DosUtil.GetLocalCfgFile());
	//nLevelAdjustment = GetPrivateProfileInt("2DMap", "LevelAdjustment", 0, inifile);
}

CWMapView::~CWMapView() {
	if (m_nFontBase) glDeleteLists(m_nFontBase, 256);				// Free the display list
}

BOOL CWMapView::PreCreateWindow(CREATESTRUCT& cs) {
	return CView::PreCreateWindow(cs);
}

BOOL CWMapView::OnPreparePrinting(CPrintInfo* pInfo) {
	return DoPreparePrinting(pInfo);
}

#ifdef _DEBUG
void CWMapView::AssertValid() const {
	CView::AssertValid();
}

void CWMapView::Dump(CDumpContext& dc) const {
	CView::Dump(dc);
}
#endif

void CWMapView::DrawScene() {
	Point3D pt;

	glNewList(1, GL_COMPILE);

	glEnable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	glPolygonMode(GL_FRONT_AND_BACK, m_FillMode);
	glShadeModel(GL_SMOOTH);

	if (m_bQuad) {
		glBegin(GL_QUADS);
	}
	else {
		glBegin(GL_TRIANGLES);
	}

	Point3D* p1, * p2, * p3, * p4;
	for (UINT x = 0; x < MashPoints.size(); ) {
		if (m_bQuad) {
			p1 = &MashPoints[x++];
			p2 = &MashPoints[x++];
			p3 = &MashPoints[x++];
			p4 = &MashPoints[x++];
			if (p1->d && p2->d && p3->d && p4->d) {
				Vertex(p1->x, p1->y, p1->z);
				Vertex(p2->x, p2->y, p2->z);
				Vertex(p3->x, p3->y, p3->z);
				Vertex(p4->x, p4->y, p4->z);
			}
		}
		else {
			p1 = &MashPoints[x++];
			p2 = &MashPoints[x++];
			p3 = &MashPoints[x++];
			if (p1->d && p2->d && p3->d) {
				Vertex(p1->x, p1->y, p1->z);
				Vertex(p2->x, p2->y, p2->z);
				Vertex(p3->x, p3->y, p3->z);
			}
		}
	}
	glEnd();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	//	DrawColorBar();
	glEndList();

	//BuildAxisList();
	ShowLegend(pRcp);

	HDC m_hDC = ::GetDC(m_hWnd);

	BEGIN_GL
		//PrintString("X Axis", 0, 1.5, 0);
		glColor3f(1.0, 0.0, 0.0);
	::glRasterPos3f(-300, 0.2, -300.2);
	printstring(GLUT_BITMAP_TIMES_ROMAN_10, "Help");

	glRasterPos2i(20, 40);
	printstring(GLUT_BITMAP_TIMES_ROMAN_10, "h - Togle Help");

	END_GL
}

void CWMapView::Vertex(float x, float y, float z) {
	int c = 26 * z;
	if (c > 25)  c = 25;
	if (c < 0) ASSERT(0);

	glColor3ub(cr[c], cg[c], cb[c]);
	glVertex3f(x, m_zScale * z, y);
}

void CWMapView::DefaultGraphic() {
	vector <Point3D> RawPoints;
	//GenFakeData(RawPoints);
	GenRealData(pRcp, RawPoints);
	SetGraphPoints(RawPoints);
	BuildAxisList();
	ShowLegend(pRcp);
}

void CWMapView::SetGraphPoints(vector <Point3D>& RawPoints) {
	//	m_xSize = m_zSize = m_GridSize / 2;
	MashPoints.resize(256 * m_GridSize);
	if (MashPoints.empty()) {
		return;
	}
	MashPoints.clear();

	//Circle(RawPoints);
	Square(pRcp, RawPoints);

	float fMinZ, fMaxZ;
	vector<Point3D>::iterator iter;
	iter = max_element(MashPoints.begin(), MashPoints.end(), Point3DCompareZ);
	fMaxZ = (*iter).z;
	iter = min_element(MashPoints.begin(), MashPoints.end(), Point3DCompareZ);
	fMinZ = (*iter).z;

	float m_fRangeZ = fMaxZ - fMinZ;

	float val;
	int iMashPt = MashPoints.size();
	size_t i; for (i = 0; i < MashPoints.size(); i++) {
		if (m_fRangeZ > 0)
			val = (MashPoints[i].z - fMinZ) / m_fRangeZ;
		else
			val = 0;
		MashPoints[i].z = val;
	}
}

void CWMapView::GenFakeData(vector <Point3D>& RawPoints) {
	Point3D P3D;

	RawPoints.clear();

	P3D.x = 0;
	P3D.y = 0;
	Polar2Cart(P3D.x, P3D.y);
	float z = 100 * sin(0.);
	P3D.z = z;
	RawPoints.push_back(P3D);
	for (float r = 0.1f; r <= 1.0f; r += 0.25f) {
		z = 100 * sin(r * PI / 2.0f);
		for (float a = 0; a < 360.0f; a += 90.0f) {
			P3D.x = r;
			P3D.y = a;
			Polar2Cart(P3D.x, P3D.y);
			P3D.z = z;
			RawPoints.push_back(P3D);
		}
	}
}

void CWMapView::GenRealData(CRecipe413* pRcp, std::vector <Point3D>& RawPoints) {
	//CRecipe* pRcp = AG.GetRecipe();
	if (!pRcp) return;
	CPattern* pPattern = &pRcp->Patt;
	short nCount = pPattern->MP.GetCount(); if (nCount <= 0) return;
	CWaferParam* Wp = pRcp->GetWp(); if (!Wp) return;

	RawPoints.clear();
	RawPoints.resize(nCount);
	float fRad;
	m_Rad = fRad = (float)Wp->size / 2.0;
	short n;
	for (n = 0; n < nCount; n++) {
		CMPoint* p = pPattern->MP.Get(n);
		if (!p) continue;
		float fX, fY;
		p->GetCoor(fX, fY);
		CData* d = p->GetData(0, FALSE); if (!d) continue;
		float fValue = d->Get(nDataIdx);
		// [06262024 ZHIMING
		if (pRcp->IsRoughnessMeasurement()) {
			fValue /= p413App->Global.umUnitInRoughness ? 10000.0f : 1.0f;
		}
		// ]
		if (0 < fValue) {
			RawPoints[n].x = fX;
			RawPoints[n].y = fY;
			RawPoints[n].z = fValue;
		}
	}

	float fXMin = RawPoints[0].x, fXMax = RawPoints[0].x, fYMin = RawPoints[0].y,
		fYMax = RawPoints[0].y, fZMin = RawPoints[0].z, fZMax = RawPoints[0].z;
	for (n = 1; n < nCount; n++) {
		if (fXMin > RawPoints[n].x) {
			fXMin = RawPoints[n].x;
		}
		if (fXMax < RawPoints[n].x) {
			fXMax = RawPoints[n].x;
		}
		if (fYMin > RawPoints[n].y) {
			fYMin = RawPoints[n].y;
		}
		if (fYMax < RawPoints[n].y) {
			fYMax = RawPoints[n].y;
		}
		if (fZMin > RawPoints[n].z) {
			fZMin = RawPoints[n].z;
		}
		if (fZMax < RawPoints[n].z) {
			fZMax = RawPoints[n].z;
		}
	}

	for (n = 0; n < nCount; n++) {
		float x = RawPoints[n].x;
		float y = RawPoints[n].y;
		float z = RawPoints[n].z;
#if 0
		if (x < 0) {
			RawPoints[n].x = -x / fXMin;
		}
		else {
			RawPoints[n].x = x / fXMax;
		}

		if (y < 0) {
			RawPoints[n].y = -y / fYMin;
		}
		else {
			RawPoints[n].y = y / fYMax;
		}
		if (z < 0) {
			RawPoints[n].z = -z * 10.0f / fZMin;
		}
		else {
			RawPoints[n].z = 10.0f * z / fZMax;
		}
#else
		float fXMax = max(fabs(fXMin), fabs(fXMin));
		float fYMax = max(fabs(fYMin), fabs(fYMin));
		fRad = max(fXMax, fYMax);
		m_fZMax = fZMax; m_fZMin = fZMin;
		if (fZMax > fZMin)
			RawPoints[n].z = (z - fZMin) / (fZMax - fZMin);
		if (fRad > 0) {
			RawPoints[n].x = x / fRad;
			RawPoints[n].y = y / fRad;
		}
#endif
	}
}

void CWMapView::Circle(vector <Point3D>& RawPoints) {
	int idx = 1;
	float r, d;
	inc = 1;
	d = 1 / float(m_GridSize);
	for (r = 0; r < 1.0f; r += d) {
		glBegin(GL_TRIANGLES);
		DrawCircle(RawPoints, r, d, idx++);
		glEnd();
	}
}

void CWMapView::Square(CRecipe413* pRcp, std::vector <Point3D>& RawPoints) {
	//CRecipe* pRcp = AG.GetRecipe();
	if (!pRcp) return;
	CPattern* pPattern = &pRcp->Patt; if (!pPattern) return;

	float x, y;
	//	float x1, y1;
	float fHstep = 0.5f / float(m_GridSize);
	int i, j;
	glBegin(GL_QUADS);
	m_bQuad = TRUE;
	int iXDim = 2 * m_GridSize + 1;

#if 1
	double f3 = 1.0 - 4 * fHstep + fHstep * fHstep * 4;
	double f4 = 1.0 + 4 * fHstep + fHstep * fHstep * 4;
	double fInvRange;
	if (m_fZMax - m_fZMin) fInvRange = 1 / (m_fZMax - m_fZMin);
	else fInvRange = 1;
	float* pfZ = new float[iXDim * iXDim];
	ZeroMemory(pfZ, iXDim * iXDim * sizeof(float));

	for (i = 0, x = -1.0f + fHstep; x <= 1.0f - fHstep; x += fHstep * 2.0f, i++) {
		for (j = 0, y = -1.0f + fHstep; y <= 1.0f - fHstep; y += fHstep * 2.0f, j++) {
			float r2 = x * x + y * y;
			if (r2 <= f4) {
				double fZ;
				pPattern->Interpolate(pRcp, (x - fHstep) * m_Rad, (y - fHstep) * m_Rad, nDataIdx, &fZ);
				fZ = (fZ - m_fZMin) * fInvRange;
				pfZ[i * iXDim + j] = (float)fZ;
			}
		}
	}
#endif

	for (i = 0, x = -1.0f + fHstep; x <= 1.0f - fHstep; x += fHstep * 2.0f, i++) {
		for (j = 0, y = -1.0f + fHstep; y <= 1.0f - fHstep; y += fHstep * 2.0f, j++) {
			float r2 = x * x + y * y;
			if (r2 < f3) {
				MakeMashPoint(x - fHstep, y - fHstep, pfZ[i * iXDim + j]);
				MakeMashPoint(x - fHstep, y + fHstep, pfZ[i * iXDim + j + 1]);
				MakeMashPoint(x + fHstep, y + fHstep, pfZ[(i + 1) * iXDim + j + 1]);
				MakeMashPoint(x + fHstep, y - fHstep, pfZ[(i + 1) * iXDim + j]);
			}
		}
	}
	delete[] pfZ;
	glEnd();
}

void CWMapView::DrawCircle(vector <Point3D>& RawPoints, float r, float dr, int idx) {
	float a;

	float da;
	float x1, y1;
	float x2, y2;
	float x3, y3;
	if (r != 0) {
		if ((idx < 7)) {
			da = 360.0f / pow(2., idx);
			for (a = 0; a < 360.0f; a += da) {
				x1 = r; y1 = a;
				Polar2Cart(x1, y1);
				x2 = r + dr; y2 = a;
				Polar2Cart(x2, y2);
				x3 = r + dr; y3 = a + da / 2.0f;
				Polar2Cart(x3, y3);
				MakeMashPoint(RawPoints, x1, y1);
				MakeMashPoint(RawPoints, x2, y2);
				MakeMashPoint(RawPoints, x3, y3);

				x2 = r; y2 = a + da;
				Polar2Cart(x2, y2);
				MakeMashPoint(RawPoints, x3, y3);
				MakeMashPoint(RawPoints, x2, y2);
				MakeMashPoint(RawPoints, x1, y1);

				x1 = r + dr; y1 = a + da;
				Polar2Cart(x1, y1);
				MakeMashPoint(RawPoints, x1, y1);
				MakeMashPoint(RawPoints, x2, y2);
				MakeMashPoint(RawPoints, x3, y3);
			}
		}
		else if (idx % 2) {
			da = 360.0f / pow(2., idx - inc);
			inc++;
			for (a = 0; a < 360.0f; a += da) {
				x1 = r; y1 = a;
				Polar2Cart(x1, y1);
				x2 = r + dr; y2 = a;
				Polar2Cart(x2, y2);
				x3 = r; y3 = a + da / 2;
				Polar2Cart(x3, y3);
				MakeMashPoint(RawPoints, x1, y1);
				MakeMashPoint(RawPoints, x2, y2);
				MakeMashPoint(RawPoints, x3, y3);

				x1 = r + dr; y1 = a + da;
				Polar2Cart(x1, y1);
				MakeMashPoint(RawPoints, x2, y2);
				MakeMashPoint(RawPoints, x1, y1);
				MakeMashPoint(RawPoints, x3, y3);

				x2 = r; y2 = a + da;
				Polar2Cart(x2, y2);
				MakeMashPoint(RawPoints, x1, y1);
				MakeMashPoint(RawPoints, x2, y2);
				MakeMashPoint(RawPoints, x3, y3);
			}
		}
		else {
			da = 360.0f / pow(2., idx - inc);
			inc++;
			for (a = 0; a < 360.0f; a += da) {
				x1 = r; y1 = a;
				Polar2Cart(x1, y1);
				x2 = r + dr; y2 = a;
				Polar2Cart(x2, y2);
				x3 = r + dr; y3 = a + da / 2.0f;
				Polar2Cart(x3, y3);
				MakeMashPoint(RawPoints, x1, y1);
				MakeMashPoint(RawPoints, x2, y2);
				MakeMashPoint(RawPoints, x3, y3);

				x2 = r; y2 = a + da;
				Polar2Cart(x2, y2);
				MakeMashPoint(RawPoints, x1, y1);
				MakeMashPoint(RawPoints, x3, y3);
				MakeMashPoint(RawPoints, x2, y2);

				x1 = r + dr; y1 = a + da;
				Polar2Cart(x1, y1);
				MakeMashPoint(RawPoints, x3, y3);
				MakeMashPoint(RawPoints, x1, y1);
				MakeMashPoint(RawPoints, x2, y2);
			}
		}
	}
	else {
		x1 = y1 = 0;
		x1 = x1;
		y1 = y1;
		da = 360.0f / 4.0f;
		for (float a = 0; a < 360.0f; a += da) {
			x2 = dr; y2 = a;
			Polar2Cart(x2, y2);
			x3 = dr; y3 = a + da;
			Polar2Cart(x3, y3);
			MakeMashPoint(RawPoints, x1, y1);
			MakeMashPoint(RawPoints, x2, y2);
			MakeMashPoint(RawPoints, x3, y3);
		}
	}
}

void CWMapView::MakeMashPoint(vector <Point3D>& RawPoints, float x, float y) {
	Interpolater<InverseDist> itp;
	Point3D pt = Point3D(x, y, itp.GetInterpolatedZ(x, y, RawPoints.begin(), RawPoints.end()));
	if (sqrt(x * x + y * y) > 1.01f) {
		pt.d = 0;
	}
	MashPoints.push_back(pt);
}

void CWMapView::ShowLegend(CRecipe413* pRcp) {
	if (!pRcp) return;
	int off = 500;

	CPattern* pPat = &pRcp->Patt; if (!pPat) return;

	::glPushMatrix();
	::glTranslated(m_xTrans, m_yTrans, m_zTrans);

	int i; for (i = 0; i < 26; i++) {
		glColor3ub(cr[i], cg[i], cb[i]);
		glRectf((i - 13) / 26.0 + 0.4, -1.08, 0.4 + (i - 12) / 26.0, -1.0);
	}

	char szStr[50];
	float fSpace = 0.08;

	glColor4f(0.0, 0.0, 0.0, 0.4);

	CStat pStat(pPat->MP.Stats[nDataIdx]);
	// [06262024 ZHIMING
	if (pRcp->IsRoughnessMeasurement()) {
		pStat.Divide(p413App->Global.umUnitInRoughness ? 10000.0f : 1.0f);
	}
	// ]
	float fCoeff = 1.0;
	void* pColor = GLUT_BITMAP_HELVETICA_12;
	::glRasterPos2d(-0.15, -.95);
	sprintf(szStr, "%.2f\n", pStat.m_fMin);
	printstring(pColor, szStr);
	::glRasterPos2d(0.1, -.95);
	sprintf(szStr, "%.2f\n", pStat.m_fMin + 0.25 * (pStat.m_fMax - pStat.m_fMin));
	printstring(pColor, szStr);
	::glRasterPos2d(0.35, -.95);
	sprintf(szStr, "%.2f\n", pStat.m_fMin + 0.5 * (pStat.m_fMax - pStat.m_fMin));
	printstring(pColor, szStr);
	::glRasterPos2d(0.6, -.95);
	sprintf(szStr, "%.2f\n", pStat.m_fMin + 0.75 * (pStat.m_fMax - pStat.m_fMin));
	printstring(pColor, szStr);
	::glRasterPos2d(0.85, -.95);
	sprintf(szStr, "%.2f\n", pStat.m_fMax);
	printstring(pColor, szStr);

	pColor = GLUT_BITMAP_HELVETICA_10;
	if (pPat) {
		if (pRcp->IsEchoBowWarpMeasurement() || pRcp->IsConfocalWarpMeasurement()) {	//11252022 ZHIMING
			::glRasterPos2d(-0.75, -0.95 + fSpace * 4);
			sprintf(szStr, "Min: \t%.2f\n", pStat.m_fMin);
			printstring(pColor, szStr);
			::glRasterPos2d(-0.75, -0.95 + fSpace * 3);
			sprintf(szStr, "Max: \t%.2f\n", pStat.m_fMax);
			printstring(pColor, szStr);
			sprintf(szStr, "Warp: \t%.2f\n", pStat.m_fWarp);
			::glRasterPos2d(-0.75, -0.95 + fSpace * 2);
			printstring(pColor, szStr);
			::glRasterPos2d(-0.75, -0.95 + fSpace);
			sprintf(szStr, "Bow: \t%.2f\n", pStat.m_fBow);
			printstring(pColor, szStr);
			//::glRasterPos2d(-0.75, -0.95);
			//sprintf(szStr, "Stress: \t%.2f\n", pStat->m_fStress);
			//printstring(pColor, szStr);
		}
		else {
			::glRasterPos2d(-0.75, -0.95 + fSpace * 4);
			sprintf(szStr, "Min: \t%.2f\n", pStat.m_fMin);
			printstring(pColor, szStr);
			::glRasterPos2d(-0.75, -0.95 + fSpace * 3);
			sprintf(szStr, "Ave: \t%.2f\n", pStat.m_fAverage);
			printstring(pColor, szStr);
			sprintf(szStr, "Max: \t%.2f\n", pStat.m_fMax);
			::glRasterPos2d(-0.75, -0.95 + fSpace * 2);
			printstring(pColor, szStr);
			::glRasterPos2d(-0.75, -0.95 + fSpace);
			sprintf(szStr, "Std: \t%.2f\n", pStat.m_fSTD);
			printstring(pColor, szStr);
			//::glRasterPos2d(-0.75, -0.95);
			//printstring(pColor, szStr);
		}
	}

	::glPopMatrix();

	glFlush();
	GdiFlush();
}

void CWMapView::OnRButtonUp(UINT nFlags, CPoint point) {
	//CMenu menu;
	//VERIFY(menu.LoadMenu(IDR_SUBMENUS));
	//CMenu* pPopup = menu.GetSubMenu(28); if (!pPopup) return;
	//CPoint ScrnPt = point;
	//ClientToScreen(&ScrnPt);
	//int res = pPopup->TrackPopupMenu(TPM_LEFTALIGN | TPM_RIGHTBUTTON, ScrnPt.x, ScrnPt.y, AfxGetMainWnd());

	OnWaferviewToolExport();

	CGLView::OnRButtonUp(nFlags, point);
}

BOOL WriteWindowToDIB(LPCTSTR szFile, CWnd* pWnd);

void CWMapView::OnWaferviewToolExport() {
	CString strFilter(_T("Bitmap Files (*.bmp)|*.bmp|All Files (*.*)|*.*||"));
	CFileDialog dlg(FALSE, _T("bmp"), NULL, OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT, strFilter, this);
	if (dlg.DoModal() == IDOK) {
		UpdateWindow();
		if (!::WriteWindowToDIB(dlg.GetPathName(), this)) {
			AfxMessageBox(_T("Failed to save image"));
		}
	}
}

void CWMapView::OnRButtonDown(UINT nFlags, CPoint point) {
	//	CGLView::OnRButtonDown(nFlags, point);
}

void CWMapView::BuildAxisList() {
	double x = 1.1;
	double y = 1.1 * m_zScale;
	double z = 1.1;

	string m_strXtitle = "RIGHT";
	string m_strYtitle = "Backside";
	string m_strZtitle = "Major";

	//	BEGIN_GL

	::glNewList(2, GL_COMPILE);
	// y axis(thickness)
	::glBegin(GL_LINES);
	::glColor3ub(128, 128, 255);
	::glVertex3d(0, -y + .6, 0);
	::glVertex3d(0, y + 0.6, 0);
	::glEnd();
	//PrintString("X Axis", 0, y + 0.5, 0);

	//  x axis(x-coord)
	::glBegin(GL_LINES);
	::glColor3ub(200, 0, 255);
	::glVertex3d(-x, 0.5, 0);
	::glVertex3d(x, 0.5, 0);
	::glEnd();
	::glBegin(GL_TRIANGLES);
	::glVertex3d(x, 0.5, 0);
	::glVertex3d(x - 0.02, 0.5, 0.02);
	::glVertex3d(x - 0.02, 0.5, -0.02);
	::glEnd();
	// draw "X"
	::glBegin(GL_LINES);
	::glVertex3d(x - 0.04, 0.5, 0.05);
	::glVertex3d(x, 0.5, 0.09);
	::glEnd();
	::glBegin(GL_LINES);
	::glVertex3d(x - 0.04, 0.5, 0.09);
	::glVertex3d(x, 0.5, 0.05);
	::glEnd();

	// PrintString("XAxis", 1.1, 0.5, 0);
	// y axis(thickness)
	::glBegin(GL_LINES);
	::glColor3ub(128, 128, 255);
	::glVertex3d(0, -y + .5, 0);
	::glVertex3d(0, y + 0.5, 0);
	::glEnd();
	::glBegin(GL_TRIANGLES);
	::glColor3ub(128, 128, 255);
	::glVertex3d(-0.02, y + .48, 0);
	::glVertex3d(0, y + 0.5, 0);
	::glVertex3d(0.02, y + 0.48, 0);
	::glEnd();

	// draw "Z"
	::glBegin(GL_LINES);
	::glVertex3d(0.05, y + 0.5, 0);
	::glVertex3d(0.09, y + 0.5, 0);
	::glEnd();
	::glBegin(GL_LINES);
	::glVertex3d(0.09, y + 0.5, 0);
	::glVertex3d(0.05, y + 0.46, 0);
	::glEnd();
	::glBegin(GL_LINES);
	::glVertex3d(0.05, y + 0.46, 0);
	::glVertex3d(0.09, y + 0.46, 0);
	::glEnd();

	//PrintString("XY", 0, y + 0.5, 0);

	// z axis(y-coord)
	::glBegin(GL_LINES);
	::glColor3ub(255, 0, 0);
	::glVertex3d(0, 0.5, -z);
	::glVertex3d(0, 0.5, z);
	::glEnd();
	::glBegin(GL_TRIANGLES);
	::glVertex3d(0, 0.5, -z);
	::glVertex3d(0.02, 0.5, -z + 0.02);
	::glVertex3d(-0.02, 0.5, -z + 0.02);
	::glEnd();

	// draw "y"
	::glBegin(GL_LINES);
	::glVertex3d(0.09, 0.5, -z);
	::glVertex3d(0.05, 0.5, -z + 0.04);
	::glEnd();
	::glBegin(GL_LINES);
	::glVertex3d(0.05, 0.5, -z);
	::glVertex3d(0.07, 0.5, -z + 0.02);
	::glEnd();
	//draw notch
	::glBegin(GL_TRIANGLES);
	::glColor3ub(0, 0, 0);
	::glVertex3d(-0.03, 0.5, -z + 2.05);
	::glVertex3d(0.0, 0.5, -z + 2);
	::glVertex3d(0.03, 0.5, -z + 2.05);
	::glEnd();
	//PrintString(m_strZtitle, 0, 0.5, z);
	//PrintString(m_strZtitle, 0, 0.5, -z);
	::glEndList();
	//	END_GL
}

void CWMapView::PrintString(string str, double x, double y, double z) {
	//	HDC m_hDC = ::GetDC(m_hWnd);
	//	BEGIN_GL
	::glRasterPos3f(x, y, z);
	::glPushAttrib(GL_LIST_BIT);
	::glListBase(m_nFontBase);
	::glCallLists(str.length(), GL_UNSIGNED_BYTE, str.c_str());
	::glPopAttrib();
	//	END_GL
}

void CWMapView::MakeMashPoint(float x, float y, float z) {
	Point3D pt = Point3D(0.9 * x, -0.9 * y, z);
	MashPoints.push_back(pt);
}

void CWMapView::DrawColorBar() {
	glBegin(GL_QUADS);
	int i; for (i = 0; i < 26; i++) {
		double fZ1 = (double)i / 26.0;
		double fZ2 = (double)(i + 1) / 26.0;
		glColor3ub(cr[i], cg[i], cb[i]);
		glVertex3f(0.95, 0.5, (13 - i) / 26.0);
		glColor3ub(cr[i], cg[i], cb[i]);
		glVertex3f(1.0, 0.5, (13 - i) / 26.0);
		glColor3ub(cr[i], cg[i], cb[i]);
		glVertex3f(1.0, 0.5, (12 - i) / 26.0);
		glColor3ub(cr[i], cg[i], cb[i]);
		glVertex3f(0.95, 0.5, (12 - i) / 26.0);
	}
}

void CWMapView::CreateFont(string fontName, int height) {
	HDC m_hDC = ::GetDC(m_hWnd);

	BEGIN_GL
		CFont font;

	if ((m_nFontBase = ::glGenLists(256)) == 0)
		throw CGrapherException(_T("Can't create font"));;

	if (fontName == _T("symbol"))
		font.CreateFont(height, 0, 0, 0, FW_NORMAL, 0, FALSE, FALSE, SYMBOL_CHARSET, OUT_TT_PRECIS,
			CLIP_DEFAULT_PRECIS, DRAFT_QUALITY, DEFAULT_PITCH, fontName.c_str());
	else
		font.CreateFont(height, 0, 0, 0, FW_NORMAL, 0, FALSE, FALSE, ANSI_CHARSET, OUT_TT_PRECIS,
			CLIP_DEFAULT_PRECIS, DRAFT_QUALITY, DEFAULT_PITCH, fontName.c_str());

	::SelectObject(m_hDC, font);
	::wglUseFontOutlines(m_hDC,							// This is the global HDC with the desired font selected.
		0,								// This is the starting ASCII value.
		255,							// This is the ending ASCII value to use (255 is the last).
		m_nFontBase,					// This is the base pointer of our display list we wish to use.
		0,								// This is the deviation from a true outline (floating point)
		0.4f,							// This is the extrude value, or in other words, the thickness in Z.
		WGL_FONT_POLYGONS,				// We specify here that we want it rendered in polygons rather than lines
		m_GlyphInfo);					// The address to the buffer that will hold the 3D font info for each character.
	END_GL
}

void CWMapView::OnInitialUpdate() {
	CGLView::OnInitialUpdate();
}

void CWMapView::printstring(void* font, char* string) {
	int len = (int)strlen(string);
	for (int i = 0; i < len; i++) {
		glutBitmapCharacter(font, string[i]);
	}
}

int CWMapView::OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message)
{
	// TODO: Add your message handler code here and/or call default

	return CWnd::OnMouseActivate(pDesktopWnd, nHitTest, message);
}