#include "stdafx.h"

#include "e95.h"
#include "SetupProp81Dlg.h"

#include <MATH.H>
#include <fstream>
#include <cstdlib>
#include "XTabCtrl.h"

#include "GlobalUIContainer.h"
#include "413App.h"

#include "MPoint.h"
#include "SelectMeasurementDlg.h"

#include "..\SYS\CUMMsg.h"
#include "InfoPanelSetup.h"
#include "SetupProp3Dlg.h"
#include "..\413\MotorS2.h"
#include "GlobalDeviceContainer.h"

#include "Pattern.h"
#include "CMPList.h"

#include "ViewData.h"

#include "SetupProp14Dlg.h"
#include "CWL.h"
#include "InputCalibWaferThickness.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool isOk = false;

CSetupProp14Dlg::CSetupProp14Dlg(CWnd* pParent /*=NULL*/)
	: CResizableDialog(CSetupProp14Dlg::IDD, pParent) {
	//{{AFX_DATA_INIT(CSetupProp14Dlg)
	g = NULL;
	pRcp = NULL;
	bRun = FALSE;
	iRun = FALSE;
	m_ZPos = 16.0f;
}

CSetupProp14Dlg::~CSetupProp14Dlg() {

	iRun = FALSE;

}

void CSetupProp14Dlg::DoDataExchange(CDataExchange* pDX) {
	CResizableDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSetupProp14Dlg)
	DDX_Control(pDX, IDC_MESSAGE3, m_cList);
	DDX_Control(pDX, IDC_LIST1, m_cPoint);
	DDX_Control(pDX, IDC_MESSAGE, m_cMessage);
	DDX_Control(pDX, IDC_PROFILE, m_cProfile);
	DDX_Text(pDX, IDC_CONFOCAL_Z_POS_EDIT, m_ZPos);
	DDV_MinMaxFloat(pDX, m_ZPos, 0.f, 30.f);
	DDX_Control(pDX, IDC_WAFERMAP, m_cWaferMap);//Tushar 
												//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_BUFSIZE, m_Buf);
	DDX_Control(pDX, IDC_OFFSET, m_Offset);
}

BEGIN_MESSAGE_MAP(CSetupProp14Dlg, CResizableDialog)
	//{{AFX_MSG_MAP(CSetupProp14Dlg)
	ON_BN_CLICKED(IDC_SAVERECIPE, OnSaverecipe)
	ON_BN_CLICKED(IDC_MOTIONCONTROL1, OnMotioncontrol)
	ON_NOTIFY(NM_DBLCLK, IDC_LIST1, OnDblclkList1)
	ON_NOTIFY(NM_RCLICK, IDC_LIST1, OnRclickList1)
	ON_MESSAGE(WM_XTABSELECTED, OnTabSelected)
	ON_MESSAGE(WM_XTABDESELECTED, OnTabDeselected)
	ON_BN_CLICKED(IDC_MEASURE_CWL, &CSetupProp14Dlg::OnBnClickedMeasureCwl)
	ON_BN_CLICKED(IDC_CALIBRATE_CWL, &CSetupProp14Dlg::OnBnClickedCalibrateCwl)
	ON_BN_CLICKED(IDC_CH1DIS, &CSetupProp14Dlg::ChOneDisplamentModeBtn)
	ON_BN_CLICKED(IDC_CH2DIS, &CSetupProp14Dlg::ChTwoDisplacementMode)
	ON_BN_CLICKED(IDC_CH1INTENSITY, &CSetupProp14Dlg::ChOneIntensityBtn)
	ON_BN_CLICKED(IDC_CH2INTENSITY, &CSetupProp14Dlg::ChTwoIntensityBtn)
	ON_BN_CLICKED(IDC_CONFOCAL_Z_HEIGHT, &CSetupProp14Dlg::OnBnClickedConfocalZHeight)
	ON_EN_KILLFOCUS(IDC_CONFOCAL_Z_POS_EDIT, &CSetupProp14Dlg::OnKillfocusConfocalZPosEdit)
	ON_BN_CLICKED(IDC_CH1ZERO, &CSetupProp14Dlg::SetChannelOneZeroBtn)
	ON_BN_CLICKED(IDC_CH2ZERO, &CSetupProp14Dlg::SetChannelTwoZeroBtn)
	ON_BN_CLICKED(IDC_RESPONSE, &CSetupProp14Dlg::OnBnClickedResponse)
	ON_BN_CLICKED(IDC_PRESENCE, &CSetupProp14Dlg::OnBnClickedPresence)
	ON_BN_CLICKED(IDC_INSERT, &CSetupProp14Dlg::OnBnClickedInsert)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSetupProp14Dlg message handlers
long CSetupProp14Dlg::OnTabDeselected(WPARAM wP, LPARAM lP) {
	if (bTabSelected) {
		iRun = FALSE;
		isOk = false;
		LocalToRecipe();
		bTabSelected = FALSE;
		if (displacementIntensityPlot.joinable())
			displacementIntensityPlot.detach();
		
	}

	return 0;
}

void CSetupProp14Dlg::LocalToRecipe() {
	UpdateData(TRUE);
	pRcp->fThinFilmZ = m_ZPos;
}

long CSetupProp14Dlg::OnTabSelected(WPARAM wP, LPARAM lP) {
	g = &p413App->Global;
	pRcp = &g->RcpSetup;

	CString msg;
	msg.Format("Setup\n%s", (char*)lP);
	pUDev->SetCurrentView(msg);

	if (!bTabSelected) {
		g->ActiveCamera = CCamBase::CWL;
		RecipeToLocal();
		bTabSelected = TRUE;
	}

	return 0;
}

void CSetupProp14Dlg::PostNcDestroy() {
	iRun = FALSE;
	isOk = false;

	CResizableDialog::PostNcDestroy();
	delete this;
}

BOOL CSetupProp14Dlg::DestroyWindow() {
	iRun = FALSE;
	if (displacementIntensityPlot.joinable()) {
		displacementIntensityPlot.detach();
	}


	return CResizableDialog::DestroyWindow();
}

BOOL CSetupProp14Dlg::OnInitDialog() {
	CResizableDialog::OnInitDialog();

	hWndPC = m_hWnd;

	AddAnchor(IDC_MEASURE_CWL, TOP_RIGHT);
	AddAnchor(IDC_SAVERECIPE, TOP_RIGHT);
	AddAnchor(IDC_LIST1, TOP_LEFT, BOTTOM_LEFT);
	AddAnchor(IDC_MESSAGE3, TOP_LEFT, BOTTOM_LEFT);
	AddAnchor(IDC_MOTIONCONTROL1, TOP_RIGHT);

	g = &p413App->Global;
	pRcp = &g->RcpSetup;
	// Tushar
	m_cWaferMap.pRcp = pRcp;
	m_cWaferMap.bSiteView = FALSE;
	m_cWaferMap.pParent = this;
	//

	SetupColumnPos();
	SetupColumnMessage();

	// [01242024 ZHIMING
	GetDlgItem(IDC_CH2DIS)->EnableWindow(g->bDualConfocal);
	GetDlgItem(IDC_CH2INTENSITY)->EnableWindow(g->bDualConfocal);
	GetDlgItem(IDC_CALIBRATE_CWL)->EnableWindow(g->bDualConfocal);
	//[20240122 Tushar
	GetDlgItem(IDC_CH2ZERO)->EnableWindow(g->bDualConfocal);
	// ]
	//[ 03092024
	bufSize = 200.00;
	offset = 1;
	//]
	UpdateData(FALSE);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

void CSetupProp14Dlg::SetupColumnPos() {
	char* dwCjName[] =
	{
		"#", "Position", "Me", "Pat"
	};
	int nSize[] = { 32, 160, 32, 32 };
	LV_COLUMN nListColumn;
	for (int i = 0; i < sizeof(nSize) / sizeof(int); i++) {
		nListColumn.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT | LVCF_SUBITEM;
		nListColumn.fmt = LVCFMT_LEFT;
		nListColumn.cx = nSize[i];
		nListColumn.iSubItem = 0;
		nListColumn.pszText = dwCjName[i];
		m_cPoint.InsertColumn(i, &nListColumn);
	}
	m_cPoint.SetExtendedStyle(LVS_EX_GRIDLINES | LVS_EX_FULLROWSELECT);
}

void CSetupProp14Dlg::SetupColumnMessage() {
	int idx = 0;

	// Insert a column. This override is the most convenient.
	m_cList.InsertColumn(idx, _T("Time       "), LVCFMT_LEFT);
	m_cList.SetColumnWidth(idx++, 96);

	// The other InsertColumn() override requires an initialized
	// LVCOLUMN structure.
	LVCOLUMN col;
	col.mask = LVCF_FMT | LVCF_TEXT;
	col.fmt = LVCFMT_LEFT;
	col.pszText = _T("Message");
	m_cList.InsertColumn(idx, &col);
	m_cList.SetColumnWidth(idx++, LVSCW_AUTOSIZE_USEHEADER);
}

void CSetupProp14Dlg::OnMotioncontrol() {
	ShowMotionControl(this);
}

void CSetupProp14Dlg::OnSaverecipe() {
	LocalToRecipe();
	RecipeIO();
}

void CSetupProp14Dlg::RecipeToLocal() {
	pRcp->UpdateControl(m_cPoint);
	MParam* mp = &pRcp->MeParam[0].MPa[0];
	m_ZPos = pRcp->fThinFilmZ;
	UpdateData(FALSE);
	m_cWaferMap.Redraw();
}

void CSetupProp14Dlg::OnDblclkList1(NMHDR* pNMHDR, LRESULT* pResult) {
}

void CSetupProp14Dlg::OnRclickList1(NMHDR* pNMHDR, LRESULT* pResult) {
	int nSel = m_cPoint.GetNextItem(-1, LVNI_ALL | LVNI_SELECTED);

	CMPoint* pMP = FindMPoint(nSel);

	if (pMP) {
		//DoSelectMeasurment(pMP, nSel, m_cList, NULL);
		DoSelectMeasurment(pMP, nSel, m_cList, &m_cWaferMap);
	}

	*pResult = 0;
}

void CSetupProp14Dlg::Renumber() {
	pRcp->Renumber();
	pRcp->UpdateControl(m_cPoint);
}

void CSetupProp14Dlg::RelocateToBack(CCoor* p) {
	if (RelocateToBackB(p)) {
		Renumber();
	}
}

void CSetupProp14Dlg::RelocateToTop(CCoor* p) {
	if (RelocateToTopB(p)) {
		Renumber();
	}
}

void CSetupProp14Dlg::UpdatePoint(CCoor* p) {
	if (UpdatePointB(p)) {
		pRcp->UpdateControl(m_cPoint);
		m_cWaferMap.Redraw();//tushar
	}
}

void CSetupProp14Dlg::Addzposition(CMPoint* pMP) {
	if (AddZPositionB(pMP)) {
		pRcp->UpdateControl(m_cPoint);
	}
}

short CSetupProp14Dlg::sign(long value)
{
	if (value < 0)
		return -1;
	return 1;
}

//[ 18012024 Tushar
void CSetupProp14Dlg::OnBnClickedMeasureCwl()
{
	// Tushar

	plotIntensity(&m_cProfile);
}

void CSetupProp14Dlg::plotIntensity(CChartWnd* pProfile) {
	if (iRun == TRUE) {	
		isOk = false;
		iRun = FALSE;
		displacementIntensityPlot.detach();//
		return;
	}
	else {
		iRun = TRUE;
		isOk = true;
	}
	auto func = [=]() {
		while (isOk==true)
		{
			if (!iRun)
			{
				iRun = FALSE;
				break;
			}
			//short* pBuf = new short[201];
			//for (int i = 0; i < 200; i++)
			//{
			//	pBuf[i] = 0;
			//}
			//pBuf[200] = 100;
			////Tushar
			//short* pBuf2 = new short[201];
			//for (int i = 0; i < 200; i++)
			//{
			//	pBuf2[i] = 0;
			//}
			//pBuf2[200] = 100;
			////
			//[03092024
			int tempSize = (int)bufSize;
			short* pBuf = new short[tempSize + 1];
			for (int i = 0; i < tempSize; i++)
			{
				pBuf[i] = 0;
			}
			pBuf[tempSize] = 100;
			//Tushar
			short* pBuf2 = new short[tempSize + 1];
			for (int i = 0; i < tempSize; i++)
			{
				pBuf2[i] = 0;
			}
			pBuf2[tempSize] = 100;
			//

			double displacement[2];
			double intensity[2];

			GetConfocalTotalThickness();
			p413App->pCWL->GetMeasuredValueMFO(0, 1, displacement[0]);
			p413App->pCWL->GetMeasuredValueMFO(0, 2, displacement[1]);
			p413App->pCWL->GetMeasuredValueMFO(1, 1, intensity[0]);
			p413App->pCWL->GetMeasuredValueMFO(1, 2, intensity[1]);

			//Tushar
			if (isOk) {


				if (g->bDualConfocal) {
					if (displacement[0] < 1e-3) {
						// micro meter data
						pBuf[(int)(100 + ((-1) * displacement[0] * offset))] = intensity[0];
					}
					else if (displacement[0] < 1e-6) {
						// nano data
						pBuf[(int)(100 + ((-1) * displacement[0] * offset))] = intensity[0];
					}
					else {
						pBuf[(int)(100 + ((-1) * displacement[0] * offset))] = intensity[0];//check
					}

					if (displacement[1] < 1e-3) {
						pBuf2[(int)(100 + ((-1) * displacement[1] * offset))] = intensity[1];
					}
					else if (displacement[1] < 1e-6) {
						pBuf2[(int)(100 + ((-1) * displacement[1] * offset))] = intensity[1];
					}
					else {
						pBuf2[(int)(100 + ((-1) * displacement[1] * offset))] = intensity[1];
					}

				}
				else {
					if (displacement[0] < 1e-3) {
						pBuf[(int)(100 + ((-1) * displacement[0] * offset))] = intensity[0];
					}
					else if (displacement[0] < 1e-6) {
						pBuf[(int)(100 + ((-1) * displacement[0] * offset))] = intensity[0];
					}
					else {
						pBuf[(int)(100 + ((-1) * displacement[0] * offset))] = intensity[0];
					}
				}
				//]

				//int len = 201;//03092024
				int len = tempSize + 1;//03092024
				short* pDspBuf = new short[len + 1];
				memcpy(pDspBuf, pBuf, len * sizeof(short));
				
				//Tushar
				short* pDspBuf2 = new short[len + 1];
				memcpy(pDspBuf2, pBuf2, len * sizeof(short));
				if (g->bDualConfocal) {
					pProfile->Set2(pDspBuf, pDspBuf2, len);
					pProfile->Invalidate();
				}
				else {
					pProfile->Set(pDspBuf, len);
					//[[04012026
					delete[] pDspBuf2;
					pDspBuf2 = nullptr;
					//]]

					pProfile->Invalidate();
				}
				//
			}
			//[[04012026
			delete[] pBuf;
			pBuf = nullptr;

			delete[] pBuf2;
			pBuf2 = nullptr;
			//]]
			Sleep(150);

		}
	};

	displacementIntensityPlot = thread(func);
	if (iRun == FALSE) {
		displacementIntensityPlot.detach();
	}
}

void CSetupProp14Dlg::OnBnClickedCalibrateCwl()
{
	p413App->GotoXYS(g->DPPos.X, g->DPPos.Y, CCamBase::CWL);
	p413App->pMtr->MoveThinFilmZ(m_ZPos);
	CInputCalibWaferThickness dlg;
	dlg.m_CalibThickness = g->fConfocalConstantK;
	if (dlg.DoModal() == IDOK) {
		g->fConfocalConstantK = dlg.m_CalibThickness;
		p413App->pCWL->SetCALKValue(g->fConfocalConstantK / 1000.0);
		DosUtil.SetConfocalK(g->fConfocalConstantK);
	}
}

void CSetupProp14Dlg::GetConfocalTotalThickness() {
	double chOneVal = 0.0, chTwoVal = 0.0;
	p413App->pCWL->GetMeasuredValueMRO(1, chOneVal);
	p413App->pCWL->GetMeasuredValueMRO(2, chTwoVal);
	chOneVal *= 1000;
	chTwoVal *= 1000;
	float temp = chOneVal + chTwoVal + DosUtil.GetConfocalK();
	CString val, ch1, ch2;
	val.Format(_T("%f"), temp);
	ch1.Format(_T("%f"), chOneVal);
	ch2.Format(_T("%f"), chTwoVal);
	CString thicknessVal = "Thickness: " +val +",  " + "Channel 1: " + ch1 + ",  " + "Channel 2: " + ch2;
	m_cMessage.SetWindowText(thicknessVal);
}


void CSetupProp14Dlg::ChOneDisplamentModeBtn()
{
	p413App->pCWL->SetDisplacementMode(1);
}


void CSetupProp14Dlg::ChTwoDisplacementMode()
{
	p413App->pCWL->SetDisplacementMode(2);
}

// Auto Intensity
// 0 --> OFF Mode
// 1 --> ON Mode
// Setpoint Value for reference = 50 

void CSetupProp14Dlg::ChOneIntensityBtn()
{
	p413App->pCWL->SetAutoIntensity(1,1);
	p413App->pCWL->SetAutoTunningSetpoint(1, 50);
}

void CSetupProp14Dlg::ChTwoIntensityBtn()
{
	p413App->pCWL->SetAutoIntensity(2, 1);
	p413App->pCWL->SetAutoTunningSetpoint(2, 50);
}

void CSetupProp14Dlg::SetChannelOneZeroBtn()
{
	p413App->pCWL->SetZero(1);
}


void CSetupProp14Dlg::SetChannelTwoZeroBtn()
{
	p413App->pCWL->SetZero(2);
}
//]

void CSetupProp14Dlg::OnBnClickedConfocalZHeight()
{
	if (p413App->pMtr) p413App->pMtr->GetThinFilmZPosDev(m_ZPos);
	pRcp->fThinFilmZ = m_ZPos;
	UpdateData(FALSE);
}

void CSetupProp14Dlg::OnKillfocusConfocalZPosEdit()
{
	UpdateData(TRUE);
	pRcp->fThinFilmZ = m_ZPos;
}


void CSetupProp14Dlg::OnBnClickedResponse()
{
	pGDev->justTest();
}

void CSetupProp14Dlg::OnBnClickedPresence()
{
	
}


//[03092024

void CSetupProp14Dlg::OnBnClickedInsert()
{
	m_Buf.GetWindowText(sBufSize);
	m_Offset.GetWindowText(sOffset);

	bufSize = _ttof(sBufSize);
	offset = _ttof(sOffset);
}
//]