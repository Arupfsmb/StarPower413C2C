// EnlargeDlg.cpp : implementation file
//

#include "stdafx.h"
#include "e95.h"
#include "EnlargeDlg.h"

#include "WaferViewOptions.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CEnlargeDlg dialog

CEnlargeDlg::CEnlargeDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CEnlargeDlg::IDD, pParent) {
	//{{AFX_DATA_INIT(CEnlargeDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}

void CEnlargeDlg::DoDataExchange(CDataExchange* pDX) {
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CEnlargeDlg)
	DDX_Control(pDX, IDC_WAFERMAP, m_cWaferMap);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CEnlargeDlg, CDialog)
	//{{AFX_MSG_MAP(CEnlargeDlg)
	ON_BN_CLICKED(IDC_SAVEBMP, OnSavebmp)
	ON_BN_CLICKED(IDC_SAVEBMP2, OnSavebmp2)
	ON_BN_CLICKED(IDC_OPTIONS, OnOptions)
	ON_BN_CLICKED(IDC_PROFILEVIEW, OnProfileview)
	ON_BN_CLICKED(IDC_2DVIEW, On2dview)
	ON_BN_CLICKED(IDC_WAFERVIEW, OnWaferview)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CEnlargeDlg message handlers

BOOL CEnlargeDlg::OnInitDialog() {
	CDialog::OnInitDialog();

	m_cWaferMap.dmMode = CWaferMap::dmUSER;
	m_cWaferMap.Redraw();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // EXCEPTION: OCX Property Pages should return FALSE
}

void CEnlargeDlg::OnSavebmp() {
	CFile fp;
	CFileDialog fd(FALSE, "BMP", NULL,
		OFN_CREATEPROMPT | OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY,
		"Bitmap file|*.BMP|");
	if (fd.DoModal() == IDOK) {
		CString path = fd.GetPathName();
		if (fp.Open(path, CFile::modeCreate | CFile::modeWrite)) {
			CRect rc;
			rc.SetRect(0, 0, 1280, 960);
			m_cWaferMap.SaveBitmap(fp, rc);
			fp.Close();
		}
	}
}

void CEnlargeDlg::OnSavebmp2() {
	CFile fp;
	CFileDialog fd(FALSE, "BMP", NULL,
		OFN_CREATEPROMPT | OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY,
		"Bitmap file|*.BMP|");
	if (fd.DoModal() == IDOK) {
		CString path = fd.GetPathName();
		if (fp.Open(path, CFile::modeCreate | CFile::modeWrite)) {
			CRect rc;
			rc.SetRect(0, 0, 1600, 1200);
			m_cWaferMap.SaveBitmap(fp, rc);
			fp.Close();
		}
	}
}

void CEnlargeDlg::OnOptions() {
	CWaferViewOptions dlg;

	dlg.pWaferMap = &m_cWaferMap;
	dlg.DoModal();
}

void CEnlargeDlg::OnProfileview() {
	m_cWaferMap.m_nImageType = 2;
	m_cWaferMap.Redraw();
}

void CEnlargeDlg::On2dview() {
	m_cWaferMap.m_nImageType = 1;
	m_cWaferMap.Redraw();
}

void CEnlargeDlg::OnWaferview() {
	m_cWaferMap.m_nImageType = 0;
	m_cWaferMap.Redraw();
}