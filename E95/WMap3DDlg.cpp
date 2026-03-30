// WMap3DDlg.cpp : implementation file
//

#include "stdafx.h"
#include "E95.h"
#include "afxdialogex.h"
#include "WMap3DDlg.h"

#include "E95/Recipe413.h"
#include "WafMap/WMapView.h"

// CWMap3DDlg dialog

IMPLEMENT_DYNAMIC(CWMap3DDlg, CDialog)

CWMap3DDlg::CWMap3DDlg(CWnd* pParent /*=nullptr*/)
	: CDialog(IDD_WAFERMAP3D_DLG, pParent)
{
}

CWMap3DDlg::~CWMap3DDlg()
{
}

void CWMap3DDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CWMap3DDlg, CDialog)
END_MESSAGE_MAP()

// CWMap3DDlg message handlers

BOOL CWMap3DDlg::OnInitDialog()
{
	if (pRcp == nullptr) return FALSE;

	CDialog::OnInitDialog();

	CWnd* pWnd = GetDlgItem(IDC_WAFERMAP_3D);
	CRect RectTargetCtrl;
	pWnd->GetWindowRect(RectTargetCtrl);
	this->ScreenToClient(RectTargetCtrl);
	pView = (CWMapView*)RUNTIME_CLASS(CWMapView)->CreateObject();
	if (NULL == pView)
	{
		return FALSE;
	}
	pView->Create(NULL, NULL, AFX_WS_DEFAULT_VIEW, RectTargetCtrl, this, IDC_WAFERMAP_3D);
	pView->pRcp = pRcp;
	pView->nDataIdx = nDataIdx;
	pView->OnInitialUpdate();
	return TRUE;
}