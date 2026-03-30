// ViewContentDlg413.cpp : implementation file
//

#include "stdafx.h"
#include "e95.h"
#include "ViewContentDlg413.h"

#include "GlobalUIContainer.h"
#include "GlobalDeviceContainer.h"
#include "InfoPanelView.h"
#include "..\SYS\CUMMsg.h"

#include "MPoint.h"
#include "Data.h"
#include "WaferViewOptions.h"
#include "MaxMinPa.h"
#include "413App.h"
#include "..\128\gem\OLnClt.h"

#include "ViewBaseline.h"

#include "..\MFC\KeyPad.h"
#include "..\PLT\HSL2RGB.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CViewContentDlg413 dialog

CViewContentDlg413::CViewContentDlg413(CWnd* pParent /*=NULL*/)
	: CViewContentDlgBase(CViewContentDlg413::IDD, pParent) {
	//{{AFX_DATA_INIT(CViewContentDlg413)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_cWaferMap.dmMode = CWaferMap::dmUSER;

	Show = 1;
	nCjName = 0;
	for (int i = 0; i < MAXMEPASET * MaXPA; i++) {
		dwCjName[i] = "";
	}
}

void CViewContentDlg413::DoDataExchange(CDataExchange* pDX) {
	CViewContentDlgBase::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CViewContentDlg413)
	DDX_Control(pDX, IDC_STATS, m_cStats);
	DDX_Control(pDX, IDC_REPORT, m_cReport);
	DDX_Control(pDX, IDC_VIEW, m_cWaferMap);
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_ROUGHNESS_UNIT_UM, cRoughnessUnit);
}

BEGIN_MESSAGE_MAP(CViewContentDlg413, CViewContentDlgBase)
	//{{AFX_MSG_MAP(CViewContentDlg413)
	ON_BN_CLICKED(IDC_CLOSETAB, OnClosetab)
	ON_BN_CLICKED(IDC_ENLARGE, OnEnlarge)
	ON_BN_CLICKED(IDC_WAFERVIEW, OnWaferview)
	ON_BN_CLICKED(IDC_2DVIEW, On2dview)
	ON_BN_CLICKED(IDC_OPTIONS, OnOptions)
	ON_BN_CLICKED(IDC_EXPORT, OnExport)
	ON_BN_CLICKED(IDC_SAVEBMP, OnSavebmp)
	ON_BN_CLICKED(IDC_PROFILEVIEW, OnProfileview)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_REPORT, OnColumnclickReport)
	ON_BN_CLICKED(IDC_BOW, OnBow)
	ON_BN_CLICKED(IDC_GENSECSREPORT, OnGensecsreport)
	ON_BN_CLICKED(IDC_GENSECSREPORT2, OnGensecsreport2)
	ON_NOTIFY(LVN_COLUMNCLICK, IDC_STATS, OnColumnclickStats)
	ON_BN_CLICKED(IDC_RELOAD, OnReload)
	ON_BN_CLICKED(IDC_BOW2, OnBow2)
	ON_BN_CLICKED(IDC_SWITCHVIEW, OnSwitchview)
	ON_BN_CLICKED(IDC_COORDINATEVIEW, OnCoordinateview)
	ON_BN_CLICKED(IDC_VIEWBASELINE, OnViewbaseline)
	ON_BN_CLICKED(IDC_BASELINEVIEW, OnBaselineview)
	ON_BN_CLICKED(IDC_EXPORT2, OnExport2)
	ON_BN_CLICKED(IDC_MAKEBLINE, OnMakebline)
	ON_BN_CLICKED(IDC_BLCORRECT, OnBlcorrect)
	ON_BN_CLICKED(IDC_BLRECOVER, OnBlrecover)
	ON_BN_CLICKED(IDC_XXX, OnXxx)
	ON_BN_CLICKED(IDC_XXX2, OnXxx2)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_3DVIEW, &CViewContentDlg413::OnBnClicked3dview)
	ON_BN_CLICKED(IDC_ROUGHNESS_UNIT_UM, &CViewContentDlg413::OnBnClickedRoughnessUnitUm)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CViewContentDlg413 message handlers

long CViewContentDlg413::OnTabSelected(WPARAM wP, LPARAM lP) {
	CString msg;
	msg.Format("View\n%s", (char*)lP);
	pUDev->SetCurrentView(msg);

	return 0;
}

void CViewContentDlg413::PostNcDestroy() {
	CViewContentDlgBase::PostNcDestroy();
	delete this;
}

BOOL CViewContentDlg413::OnInitDialog() {
	CViewContentDlgBase::OnInitDialog();

	AddAnchor(IDC_RELOAD, TOP_RIGHT);
	AddAnchor(IDC_SAVE, TOP_RIGHT);
	AddAnchor(IDC_BOW, TOP_RIGHT);
	AddAnchor(IDC_BOW2, TOP_RIGHT);
	AddAnchor(IDC_BFPLANE, TOP_RIGHT);
	AddAnchor(IDC_GENSECSREPORT, TOP_RIGHT);
	AddAnchor(IDC_GENSECSREPORT2, TOP_RIGHT);
	AddAnchor(IDC_EXPORT, TOP_RIGHT);
	AddAnchor(IDC_EXPORT2, TOP_RIGHT);
	AddAnchor(IDC_CLOSETAB, BOTTOM_RIGHT);
	AddAnchor(IDC_STATS, TOP_LEFT, TOP_RIGHT);
	AddAnchor(IDC_REPORT, TOP_LEFT, BOTTOM_RIGHT);
	AddAnchor(IDC_VIEWBASELINE, TOP_RIGHT);
	AddAnchor(IDC_MAKEBLINE, TOP_RIGHT);
	AddAnchor(IDC_BLCORRECT, TOP_RIGHT);
	AddAnchor(IDC_BLRECOVER, TOP_RIGHT);

	// [06262024 ZHIMING
	AddAnchor(IDC_ROUGHNESS_UNIT_UM, TOP_RIGHT);
	// ]

	CString carrierID, recipe, filename;
	filename = ViewDir + ViewName;
	if (CasMgr.OpenCassette(filename)) {
		SetupReportHeader();
		short start = 0;
		m_cWaferMap.MapCol = 0;
		m_cWaferMap.DataCol = GetCurrentRecipe()->MeParam[0].GetDataCol(m_cWaferMap.MapCol, start);
		if (m_cWaferMap.DataCol == -1) {
			m_cWaferMap.DataCol = GetCurrentRecipe()->MeParam[1].GetDataCol(m_cWaferMap.MapCol, start) + MaXPA;
			if (m_cWaferMap.DataCol == -1) {
				m_cWaferMap.DataCol = GetCurrentRecipe()->MeParam[2].GetDataCol(m_cWaferMap.MapCol, start) + 2 * MaXPA;
				if (m_cWaferMap.DataCol == -1) {
					m_cWaferMap.DataCol = GetCurrentRecipe()->MeParam[3].GetDataCol(m_cWaferMap.MapCol, start) + 3 * MaXPA;
					if (m_cWaferMap.DataCol == -1) {
						m_cWaferMap.DataCol = GetCurrentRecipe()->MeParam[4].GetDataCol(m_cWaferMap.MapCol, start) + 4 * MaXPA;
						if (m_cWaferMap.DataCol == -1) {
							m_cWaferMap.DataCol = GetCurrentRecipe()->MeParam[5].GetDataCol(m_cWaferMap.MapCol, start) + 5 * MaXPA;
							if (m_cWaferMap.DataCol == -1) {
								m_cWaferMap.DataCol = GetCurrentRecipe()->MeParam[6].GetDataCol(m_cWaferMap.MapCol, start) + 6 * MaXPA;
								if (m_cWaferMap.DataCol == -1) {
									m_cWaferMap.DataCol = GetCurrentRecipe()->MeParam[7].GetDataCol(m_cWaferMap.MapCol, start) + 7 * MaXPA;
									if (m_cWaferMap.DataCol == -1) {
										m_cWaferMap.DataCol = GetCurrentRecipe()->MeParam[8].GetDataCol(m_cWaferMap.MapCol, start) + 8 * MaXPA;
									}
								}
							}
						}
					}
				}
			}
		}
		if (m_cWaferMap.DataCol != -1) {
			m_cWaferMap.Title = dwCjName[m_cWaferMap.MapCol + 3];
		}
		else {
			m_cWaferMap.Title = "";
		}
		RefreshDialog();
	}

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CViewContentDlg413::OnClosetab() {
	if (Parent) {
		ShowWindow(SW_HIDE);
		Parent->PostMessage(UM_CLOSETAB, 0, (LPARAM)this);
	}
}

void CViewContentDlg413::RefreshDialog() {
	CNCas* pCas = CasMgr.GetCurCas();
	m_cWaferMap.pRcp = pCas->GetRecipe413();
	m_cWaferMap.bSiteView = FALSE; // Show recipe points [6/25/2010 Yuen]
	
	// [06262024 ZHIMING
	if (m_cWaferMap.pRcp->IsRoughnessMeasurement()) {
		cRoughnessUnit.ShowWindow(TRUE);
		cRoughnessUnit.SetCheck(p413App->Global.umUnitInRoughness);
	}
	// ]

	UpdateReport(m_cWaferMap);
}

void CViewContentDlg413::SetupReportHeader() {
	int i, j;
	int nSize[MAXMEPASET * MaXPA];
	int n = 0;
	dwCjName[n] = "No";    nSize[n++] = 42;
	dwCjName[n] = "X mm";  nSize[n++] = 56;
	dwCjName[n] = "Y mm";  nSize[n++] = 56;
	nCjName = 3;

	CRecipe413* pRcp = GetCurrentRecipe();
	for (i = 0; i < MAXMEPASET; i++) {
		CMeParam* Me = &pRcp->MeParam[i];
		for (j = 0; j < MaXPA; j++) {
			if (Me->MPa[j].Prb > 0) {
				dwCjName[n] = Me->MPa[j].Name;
				nSize[n++] = 56;
				nCjName++;
			}
		}
	}

	m_cReport.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
	m_cStats.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);

	LV_COLUMN nListColumn;

	nListColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
	nListColumn.fmt = LVCFMT_LEFT;
	nListColumn.iSubItem = 0;
	nListColumn.cx = 68;
	nListColumn.pszText = "Name";
	m_cStats.InsertColumn(0, &nListColumn);

	for (i = 0; i < n; i++) {
		nListColumn.cx = nSize[i];
		nListColumn.pszText = dwCjName[i].GetBuffer(0);
		m_cReport.InsertColumn(i, &nListColumn);
		if (i > 2) {
			m_cStats.InsertColumn(i - 2, &nListColumn);
		}
	}
}

void CViewContentDlg413::UpdateReport(CWaferMap& m_cWaferMap) {
	m_cReport.DeleteAllItems();
	CRecipe413* pRcp = GetCurrentRecipe();

	CPtrList* pMPList = GetMPList();
	if (pMPList) {
		POSITION pos = pMPList->GetHeadPosition();
		while (pos) {
			CMPoint* p = (CMPoint*)pMPList->GetNext(pos);
			if (p) {
				UpdateReportPoint(pRcp, p);
			}
		}

		m_cReport.EnsureVisible(m_cReport.GetItemCount(), FALSE);
	}

	m_cStats.DeleteAllItems();
	CPattern* pPatt = &pRcp->Patt;
	CString Name[7] = { "Max", "Min", "Ave", "StDev", "TTV", "", "" };
	if (p413App->Global.bEnableBow) { Name[5] = "Bow"; }
	if (p413App->Global.bEnableWarp) { Name[6] = "Warp"; }

	if (pPatt) {
		m_cWaferMap.strList.RemoveAll();
		for (int k = 0; k < 7; k++)  // 7 Name items [3/9/2011 FSMT]
		{
			int cnt = 1;
			int idx = m_cStats.InsertItem(k, Name[k]);
			for (int j = 0; j < MAXMEPASET; j++) {
				short jj = j * MaXPA;
				CMeParam* pMeP = &pRcp->MeParam[j];
				for (int i = 0; i < MaXPA; i++) {
					if (pMeP->MPa[i].Prb > 0) {
						CString str, str2;
						CString dec1;
						float val = 0.0f;
						switch (k) {
						case 0:
							val = pPatt->MP.Stats[jj + i].m_fMax;
							if (pMeP->MPa[i].Prb == MParam::ROUGHPRB) {
								val /= p413App->Global.umUnitInRoughness ? 10000.0f : 1.0f;
							}
							dec1.Format("%%.%df", pMeP->MPa[i].D);
							str.Format(/*"%.3f"*/dec1, val);
							if (m_cWaferMap.DataCol == jj + i) {
								str2.Format("Max=%s", str);
								m_cWaferMap.strList.AddTail(str2);
							}
							break;
						case 1:
							val = pPatt->MP.Stats[jj + i].m_fMin;
							if (pMeP->MPa[i].Prb == MParam::ROUGHPRB) {
								val /= p413App->Global.umUnitInRoughness ? 10000.0f : 1.0f;
							}
							dec1.Format("%%.%df", pMeP->MPa[i].D);
							str.Format(/*"%.3f"*/dec1, val);
							if (m_cWaferMap.DataCol == jj + i) {
								str2.Format("Min=%s", str);
								m_cWaferMap.strList.AddTail(str2);
							}
							break;
						case 2:
							val = pPatt->MP.Stats[jj + i].m_fAverage;
							if (pMeP->MPa[i].Prb == MParam::ROUGHPRB) {
								val /= p413App->Global.umUnitInRoughness ? 10000.0f : 1.0f;
							}
							dec1.Format("%%.%df", pMeP->MPa[i].D);
							str.Format(/*"%.3f"*/dec1, val);
							if (m_cWaferMap.DataCol == jj + i) {
								str2.Format("Ave=%s", str);
								m_cWaferMap.strList.AddTail(str2);
							}
							break;
						case 3:
							val = pPatt->MP.Stats[jj + i].m_fSTD;
							if (pMeP->MPa[i].Prb == MParam::ROUGHPRB) {
								val /= p413App->Global.umUnitInRoughness ? 10000.0f : 1.0f;
							}
							dec1.Format("%%.%df", pMeP->MPa[i].D);
							str.Format(/*"%.3f"*/dec1, val);
							if (m_cWaferMap.DataCol == jj + i) {
								str2.Format("StDev=%s", str);
								m_cWaferMap.strList.AddTail(str2);
							}
							break;
						case 4:
							if (pMeP->MPa[i].Fr == 1) {
								str = "";
								if (pMeP->MPa[i].IsTTV()) {
									val = pPatt->MP.Stats[jj + i].m_fTTV;
									if (pMeP->MPa[i].Prb == MParam::ROUGHPRB) {
										val /= p413App->Global.umUnitInRoughness ? 10000.0f : 1.0f;
									}
									dec1.Format("%%.%df", pMeP->MPa[i].D);
									str.Format(/*"%.3f"*/dec1, val);
								}
							}
							else {
								val = pPatt->MP.Stats[jj + i].m_fTTV;
								if (pMeP->MPa[i].Prb == MParam::ROUGHPRB) {
									val /= p413App->Global.umUnitInRoughness ? 10000.0f : 1.0f;
								}
								dec1.Format("%%.%df", pMeP->MPa[i].D);
								str.Format(/*"%.3f"*/dec1, val);
							}
							if (m_cWaferMap.DataCol == jj + i) {
								str2.Format("TTV=%s", str);
								m_cWaferMap.strList.AddTail(str2);
							}
							break;
						case 5:
						case 6:
							switch (pMeP->MPa[i].Prb) {
							case MParam::BOWWARP1:
							case MParam::BOWWARP2:
							case MParam::CONFOCAL_WARP:
								switch (k) {
								case 5:
									val = pPatt->MP.Stats[jj + i].m_fBow;
									dec1.Format("%%.%df", pMeP->MPa[i].D);
									str.Format(/*"%.3f"*/dec1, val);
									if (m_cWaferMap.DataCol == jj + i) {
										str2.Format("Bow=%s", str);
										m_cWaferMap.strList.AddTail(str2);
									}
									break;
								case 6:
									val = pPatt->MP.Stats[jj + i].m_fWarp;
									dec1.Format("%%.%df", pMeP->MPa[i].D);
									str.Format(/*"%.3f"*/dec1, val);
									if (m_cWaferMap.DataCol == jj + i) {
										str2.Format("Warp=%s", str);
										m_cWaferMap.strList.AddTail(str2);
									}
									break;
								}
								break;
							default:
								str = "";
								break;
							}
							break;
						}
						m_cStats.SetItemText(idx, cnt++, str);
					}
				}
			}
		}
	}
	m_cWaferMap.Redraw();
}

void CViewContentDlg413::UpdateReportPoint(CRecipe413* pRcp, CMPoint* p) {
	if (!pRcp->IsValidMeSet(p)) {
		if (p->magic > 9) {
			return;
		}
	}

	// Patch [9/24/2012 Administrator]
	if (p->magic == 9) {
		p->MeSet = 1;
	}
	int cnt = m_cReport.GetItemCount();
	CString str;
	str.Format("%d", p->Co.n);
	int idx = m_cReport.InsertItem(cnt, str);
	m_cReport.SetItemText(idx, 1, p->GetXCoorStr());
	m_cReport.SetItemText(idx, 2, p->GetYCoorStr());
	CData* d = p->GetData(0, FALSE);
	if (!d) {
		return;
	}
	short MeSetX = MaXPA * (p->MeSet - 1);
	CMeParam* Me = &pRcp->MeParam[p->MeSet - 1];
	for (int j = 0; j < MaXPA; j++) {
		if (Me->MPa[j].Prb > 0) {
			for (int i = 3; i < nCjName; i++) {
				if (Me->MPa[j].Name.GetLength() > 0) {
					if (dwCjName[i] == Me->MPa[j].Name) {
						float fdata = d->Get(MeSetX + j);
						// [06262024 ZHIMING
						if (Me->MPa[j].Prb == MParam::ROUGHPRB) {
							fdata /= p413App->Global.umUnitInRoughness ? 10000.0f : 1.0f;
						}
						// ]
						if (fdata != BADDATANEG) {
							CString dec1;
							dec1.Format("%%.%df", Me->MPa[j].D);
							str.Format(/*"%.3f"*/dec1, fdata);
						}
						else {
							str = "N/A";
						}
						m_cReport.SetItemText(idx, i, str);
						break;
					}
				}
			}
		}
	}
}

CRecipe413* CViewContentDlg413::GetCurrentRecipe() {
	CNCas* pCas = CasMgr.GetCurCas();
	return pCas->GetRecipe413();
}

void CViewContentDlg413::OnEnlarge() {
	p413App->Enlarge(GetCurrentRecipe(), &m_cWaferMap);
}

void CViewContentDlg413::OnOptions() {
	CWaferViewOptions dlg;

	dlg.pWaferMap = &m_cWaferMap;
	dlg.DoModal();
}

void CViewContentDlg413::OnExport() {
	CFile fp;
	CString filename;
	filename = ViewDir + ViewName;
	int bExt = filename.Find("\\C2C");
	CasMgr.SaveAsTextFile(filename, (bExt == -1), FALSE);
}

CString CViewContentDlg413::GetReportPointStr(int cnt, CRecipe413* pRcp, CMPoint* p) {
	CString str;
	CString total;
	str.Format("%d,", cnt + 1);
	total += str;
	total += p->GetXCoorStr() + ",";
	total += p->GetYCoorStr();
	CData* d = p->GetData(0, FALSE);

	short MeSetX = MaXPA * (p->MeSet - 1);
	CMeParam* Me = &pRcp->MeParam[p->MeSet - 1];
	for (int j = 0; j < MaXPA; j++) {
		if (Me->MPa[j].Prb > 0) {
			float fdata = d->Get(MeSetX + j);
			// [06262024 ZHIMING
			if (Me->MPa[j].Prb == MParam::ROUGHPRB) {
				fdata /= p413App->Global.umUnitInRoughness ? 10000.0f : 1.0f;
			}
			// ]
			if (fdata != BADDATANEG) {
				CString dec1;
				dec1.Format(",%%.%df", Me->MPa[j].D);
				str.Format(/*",%.3f"*/dec1, fdata);
			}
			else {
				str = "N/A";
			}
			total += str;
		}
	}
	total += "\n";

	return total;
}

void CViewContentDlg413::OnSavebmp() {
	CFile fp;
	CFileDialog fd(FALSE, "BMP", NULL,
		OFN_CREATEPROMPT | OFN_OVERWRITEPROMPT | OFN_HIDEREADONLY,
		"Bitmap file|*.BMP|");
	if (fd.DoModal() == IDOK) {
		CString path = fd.GetPathName();
		if (fp.Open(path, CFile::modeCreate | CFile::modeWrite)) {
			CRect rc;
			rc.SetRect(0, 0, 1400, 1050);
			m_cWaferMap.SaveBitmap(fp, rc);
			fp.Close();
		}
	}
}

void CViewContentDlg413::OnProfileview() {
	m_cWaferMap.DataCol = 0; //20240726 
	m_cWaferMap.m_nImageType = 2;
	m_cWaferMap.Redraw();
}

void CViewContentDlg413::OnWaferview() {
	m_cWaferMap.DataCol = 0; //20240726 
	m_cWaferMap.m_nImageType = 0;
	m_cWaferMap.dmMode = CWaferMap::dmUSER;
	m_cWaferMap.Redraw();
}

void CViewContentDlg413::On2dview() {
	CRecipe413* pRcp = GetCurrentRecipe();
	pRcp->Desc.MapCol = 0;
	m_cWaferMap.DataCol = 0; //20240726 
	m_cWaferMap.m_nImageType = 1;
	m_cWaferMap.Redraw();
}
//20221108

void CViewContentDlg413::OnBnClicked3dview()
{
	CRecipe413* pRcp = GetCurrentRecipe();
	pRcp->Desc.MapCol = 0;
	m_cWaferMap.DataCol = 0; //20240726 
	m_cWaferMap.m_nImageType = 3;
	m_cWaferMap.Redraw();
}

void CViewContentDlg413::OnColumnclickReport(NMHDR* pNMHDR, LRESULT* pResult) {
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	short start = 0;
	CRecipe413* pRcp = GetCurrentRecipe();
	m_cWaferMap.MapCol = pNMListView->iSubItem - 3;
	m_cWaferMap.DataCol = pRcp->MeParam[0].GetDataCol(m_cWaferMap.MapCol, start);
	if (m_cWaferMap.DataCol == -1) {
		m_cWaferMap.DataCol = pRcp->MeParam[1].GetDataCol(m_cWaferMap.MapCol, start) + MaXPA;
		if (m_cWaferMap.DataCol == -1) {
			m_cWaferMap.DataCol = pRcp->MeParam[2].GetDataCol(m_cWaferMap.MapCol, start) + 2 * MaXPA;
			if (m_cWaferMap.DataCol == -1) {
				m_cWaferMap.DataCol = pRcp->MeParam[3].GetDataCol(m_cWaferMap.MapCol, start) + 3 * MaXPA;
				if (m_cWaferMap.DataCol == -1) {
					m_cWaferMap.DataCol = pRcp->MeParam[4].GetDataCol(m_cWaferMap.MapCol, start) + 4 * MaXPA;
					if (m_cWaferMap.DataCol == -1) {
						m_cWaferMap.DataCol = pRcp->MeParam[5].GetDataCol(m_cWaferMap.MapCol, start) + 5 * MaXPA;
						if (m_cWaferMap.DataCol == -1) {
							m_cWaferMap.DataCol = pRcp->MeParam[6].GetDataCol(m_cWaferMap.MapCol, start) + 6 * MaXPA;
							if (m_cWaferMap.DataCol == -1) {
								m_cWaferMap.DataCol = pRcp->MeParam[7].GetDataCol(m_cWaferMap.MapCol, start) + 7 * MaXPA;
								if (m_cWaferMap.DataCol == -1) {
									m_cWaferMap.DataCol = pRcp->MeParam[8].GetDataCol(m_cWaferMap.MapCol, start) + 8 * MaXPA;
								}
							}
						}
					}
				}
			}
		}
	}
	if (m_cWaferMap.DataCol != -1) {
		m_cWaferMap.Title = dwCjName[m_cWaferMap.MapCol + 3];
	}
	else {
		m_cWaferMap.Title = "";
	}
	UpdateReport(m_cWaferMap);

	*pResult = 0;
}

void CViewContentDlg413::OnColumnclickStats(NMHDR* pNMHDR, LRESULT* pResult) {
	NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;

	CRecipe413* pRcp = GetCurrentRecipe();

	short start = 0;
	m_cWaferMap.MapCol = pNMListView->iSubItem - 1;
	m_cWaferMap.DataCol = pRcp->MeParam[0].GetDataCol(m_cWaferMap.MapCol, start);
	if (m_cWaferMap.DataCol == -1) {
		m_cWaferMap.DataCol = pRcp->MeParam[1].GetDataCol(m_cWaferMap.MapCol, start) + MaXPA;
		if (m_cWaferMap.DataCol == -1) {
			m_cWaferMap.DataCol = pRcp->MeParam[2].GetDataCol(m_cWaferMap.MapCol, start) + 2 * MaXPA;
			if (m_cWaferMap.DataCol == -1) {
				m_cWaferMap.DataCol = pRcp->MeParam[3].GetDataCol(m_cWaferMap.MapCol, start) + 3 * MaXPA;
				if (m_cWaferMap.DataCol == -1) {
					m_cWaferMap.DataCol = pRcp->MeParam[4].GetDataCol(m_cWaferMap.MapCol, start) + 4 * MaXPA;
					if (m_cWaferMap.DataCol == -1) {
						m_cWaferMap.DataCol = pRcp->MeParam[5].GetDataCol(m_cWaferMap.MapCol, start) + 5 * MaXPA;
						if (m_cWaferMap.DataCol == -1) {
							m_cWaferMap.DataCol = pRcp->MeParam[6].GetDataCol(m_cWaferMap.MapCol, start) + 6 * MaXPA;
							if (m_cWaferMap.DataCol == -1) {
								m_cWaferMap.DataCol = pRcp->MeParam[7].GetDataCol(m_cWaferMap.MapCol, start) + 7 * MaXPA;
								if (m_cWaferMap.DataCol == -1) {
									m_cWaferMap.DataCol = pRcp->MeParam[8].GetDataCol(m_cWaferMap.MapCol, start) + 8 * MaXPA;
								}
							}
						}
					}
				}
			}
		}
	}
	if (m_cWaferMap.DataCol != -1) {
		m_cWaferMap.Title = dwCjName[m_cWaferMap.MapCol + 3];
	}
	else {
		m_cWaferMap.Title = "";
	}
	UpdateReport(m_cWaferMap);

	*pResult = 0;
}

CPtrList* CViewContentDlg413::GetMPList() {
	CRecipe413* pRcp = GetCurrentRecipe();
	if (pRcp) {
		CPattern* pPatt = &pRcp->Patt;
		if (pPatt) {
			return &pPatt->MP.MPLst;
		}
	}
	return NULL;
}

void CViewContentDlg413::OnBow() {
	GenerateBowA();
	UpdateReport(m_cWaferMap);
}

void CViewContentDlg413::GenerateBowA() {
	CRecipe413* pRcp = GetCurrentRecipe();
	CPattern* pPatt = &pRcp->Patt;
	for (int j = 0; j < MAXMEPASET; j++) {
		CMeParam* pMeP = &pRcp->MeParam[j];
		for (int i = 0; i < MaXPA; i++) {
			if (pMeP->MPa[i].Prb > 0) {
				short idx = j * MaXPA + i;
				if (pMeP->MPa[i].IsEchoBowWarpMeasurement() || pMeP->MPa[i].IsConfocalWarpMeasurement()) {	//11252022 ZHIMING
					short n = 0;
					do {
						pPatt->MP.NormalizeWaferHeight(idx);
						pPatt->MP.CalcStat(j, i, pMeP->MPa[i], TRUE);
						n++;
						if (n > 16)  // prevent endless loop [3/11/2011 FSMT]
						{
							break;
						}
					} while (pPatt->MP.Stats[idx].m_fMin != 0);
				}
				else {
					pPatt->MP.CalcStat(j, i, pMeP->MPa[i], TRUE);
				}
			}
		}
	}
}

void CViewContentDlg413::GenerateBowB() {
	CPtrList* pMPList = GetMPList();
	if (!pMPList) {
		return;
	}

	int i, j;
	CMaxMinPa MM;
	CRecipe413* pRcp = GetCurrentRecipe();

	// Calculate Max and Min [7/25/2010 Yuen]
	POSITION opos;
	POSITION pos = pMPList->GetHeadPosition();
	while (pos) {
		opos = pos;
		BOOL bDel = FALSE;
		CMPoint* p = (CMPoint*)pMPList->GetNext(pos);
		if (p) {
			CData* d = p->GetData(0, FALSE);
			for (i = 0; i < MAXMEPASET; i++) {
				int ii = i * MaXPA;
				CMeParam* Me = &pRcp->MeParam[i];
				for (j = 0; j < MaXPA; j++) {
					if (Me->MPa[j].IsEchoBowWarpMeasurement() || Me->MPa[j].IsConfocalWarpMeasurement()) {	//11252022 ZHIMING
						if (d->Get(i * MaXPA + j) < 0) {
							bDel = TRUE;
						}
						else {
							MM.MM[ii + j].SetMM(d->Get(i * MaXPA + j));
						}
					}
				}
			}
			if (bDel) {
				pMPList->RemoveAt(opos);
				delete p;
			}
		}
	}

	// Offset values [7/25/2010 Yuen]
	pos = pMPList->GetHeadPosition();
	while (pos) {
		CMPoint* p = (CMPoint*)pMPList->GetNext(pos);
		if (p) {
			CData* d = p->GetData(0, FALSE);
			for (i = 0; i < MAXMEPASET; i++) {
				int ii = i * MaXPA;
				CMeParam* Me = &pRcp->MeParam[i];
				for (j = 0; j < MaXPA; j++) {
					// Top probe, reverse value [7/25/2010 Yuen]
					if (Me->MPa[j].IsEchoBowWarpMeasurement() || Me->MPa[j].IsConfocalWarpMeasurement()) {	//11252022 ZHIMING
						float fData = d->Get(i * MaXPA + j);
						if (fData != BADDATANEG) {
							d->Set(i * MaXPA + j, fData - MM.MM[ii + j].fMin);
						}
						else {
							d->Set(i * MaXPA + j, BADDATANEG);
						}
					}
				}
			}
		}
	}
	CPattern* pPatt = &pRcp->Patt;
	for (j = 0; j < MAXMEPASET; j++) {
		CMeParam* pMeP = &pRcp->MeParam[j];
		for (i = 0; i < MaXPA; i++) {
			if (pMeP->MPa[i].Prb > 0) {
				//short idx = j*MaXPA+i;
				pPatt->MP.CalcStat(/*idx,*/j, i, pMeP->MPa[i]/*.IsProbeToSurface()*/, TRUE);
			}
		}
	}
}

void CViewContentDlg413::OnGensecsreport() {
	GenSECSReport(1);
}

void CViewContentDlg413::OnGensecsreport2() {
	GenSECSReport(1);
}

void CViewContentDlg413::GenSECSReport(short which) {
	int cnt = 0;
	CPtrList* pMPList = GetMPList();
	if (pMPList) {
		CRecipe413* pRcp = GetCurrentRecipe();
		// Getting ready to measure [7/12/2010 128 NT]
		POSITION pos = pMPList->GetHeadPosition();
		while (pos) {
			CMPoint* mp = (CMPoint*)pMPList->GetNext(pos);
			if (mp) {
				CMeParam* Me = &pRcp->MeParam[mp->MeSet - 1];
				pGDev->pOLnClt->GEMEventData(which, mp, Me);
				cnt++;
			}
			if (cnt > 3) {
				break;
			}
		}
	}
}

void CViewContentDlg413::OnReload() {}

void CViewContentDlg413::OnBow2() {
	GenerateBowB();
	UpdateReport(m_cWaferMap);
}

void CViewContentDlg413::RecalculateStats() {
	GenerateBowA();
}

void CViewContentDlg413::OnSwitchview() {
	switch (Show) {
	case 0:
		Show = 1;
		m_cWaferMap.m_nImageType = 0;
		m_cWaferMap.dmMode = CWaferMap::dmUSER;
		break;
	case 1:
		Show = 2;
		m_cWaferMap.m_nImageType = 1;
		m_cWaferMap.MapCol = 0;
		m_cWaferMap.DataCol = 0;
		m_cWaferMap.dmMode = CWaferMap::dmUSER;
		break;
	default:
		Show = 0;
		m_cWaferMap.m_nImageType = 0;
		m_cWaferMap.DataCol = 0; //20240726 
		m_cWaferMap.dmMode = CWaferMap::dmENGINNER;
		break;
	}
	m_cWaferMap.Redraw();
}

void CViewContentDlg413::OnCoordinateview() {
	m_cWaferMap.m_nImageType = 0;
	m_cWaferMap.dmMode = CWaferMap::dmENGINNER;
	m_cWaferMap.Redraw();
}

void CViewContentDlg413::OnViewbaseline() {
	CViewBaseline dlg;

	dlg.DoModal();
}

void CViewContentDlg413::OnBaselineview() {
	CRecipe413* pRcp = GetCurrentRecipe();
	pRcp->Desc.MapCol = 0;
	m_cWaferMap.DataCol = 999;
	m_cWaferMap.m_nImageType = 0; //20240726
	m_cWaferMap.Redraw();
}

void CViewContentDlg413::OnExport2() {
	CFile fp;
	CString filename;
	filename = ViewDir + ViewName;
	int bExt = filename.Find("\\C2C");
	CasMgr.SaveAsTextFile(filename, (bExt == -1), TRUE);
}

void CViewContentDlg413::OnMakebline() {
	CRecipe413* pRcp = GetCurrentRecipe();
	if (pRcp) {
		pRcp->SaveBaseline();
		m_cWaferMap.Redraw();
		UpdateReport(m_cWaferMap);
	}
}

void CViewContentDlg413::OnBlcorrect() {
	CRecipe413* pRcp = GetCurrentRecipe();
	if (pRcp) {
		pRcp->BaselineCorrectSelf();
		m_cWaferMap.Redraw();
		UpdateReport(m_cWaferMap);
	}
}

void CViewContentDlg413::OnBlrecover() {
	CRecipe413* pRcp = GetCurrentRecipe();
	if (pRcp) {
		pRcp->RemoveBaseLineSelf();
		m_cWaferMap.Redraw();
		UpdateReport(m_cWaferMap);
	}
}

float v = 0;
short off = 0;

void CViewContentDlg413::OnXxx() {
	if (CKeyPad::Edit(v) == TRUE) {
		CHslRgb H;
		for (int i = 0; i < FILL_LEVEL; i++) {
			H.RgB1(i / float(FILL_LEVEL + FILL_LEVEL / 6 + off) + v, 1.0f, 0.5f);
			m_cWaferMap.m_crFill[FILL_LEVEL - i - 1] = RGB(H.R, H.G, H.B);
		}
		m_cWaferMap.Redraw();
	}
}

void CViewContentDlg413::OnXxx2() {
	if (CKeyPad::Edit(off) == TRUE) {
		CHslRgb H;
		for (int i = 0; i < FILL_LEVEL; i++) {
			H.RgB1(i / float(FILL_LEVEL + FILL_LEVEL / 6 + off) + v, 1.0f, 0.5f);
			m_cWaferMap.m_crFill[FILL_LEVEL - i - 1] = RGB(H.R, H.G, H.B);
		}
		m_cWaferMap.Redraw();
	}
}

////04132023/yukchiu
//void CViewContentDlg413::OnBnClicked3dview()
//{
//	CRecipe413* pRcp = GetCurrentRecipe();
//	pRcp->Desc.MapCol = 0;
//	if (m_cWaferMap.DataCol == 999) {				//08102023/yukchiu / fix baseline view switch to 3D view crash error
//		short start = 0;
//		m_cWaferMap.DataCol = pRcp->MeParam[0].GetDataCol(m_cWaferMap.MapCol, start);
//	}												//======
//	m_cWaferMap.m_nImageType = 3;
//	m_cWaferMap.Redraw();
//}


void CViewContentDlg413::OnBnClickedRoughnessUnitUm()
{
	p413App->Global.umUnitInRoughness = !p413App->Global.umUnitInRoughness;
	UpdateReport(m_cWaferMap);
}
