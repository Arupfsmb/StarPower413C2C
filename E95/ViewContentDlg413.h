#pragma once
// ViewContentDlg413.h : header file
//

#include "WaferMap.h"
#include "ViewContentDlgBase.h"

#include "..\128\CAS\CasMgr.h"
//#include "WMap3DDlg.h"					//04142023/yukchiu

/////////////////////////////////////////////////////////////////////////////
// CViewContentDlg413 dialog

class CInfoPanelView;
class CRecipe413;
class CMPoint;

class CViewContentDlg413 : public CViewContentDlgBase {
	// Construction
public:
	void RefreshDialog();
	CViewContentDlg413(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CViewContentDlg413)
	enum { IDD = IDD_VIEWCONTENTDLG413 };
	CListCtrl	m_cStats;
	CListCtrl	m_cReport;
	CWaferMap	m_cWaferMap;
	//CWMap3DDlg	m_cWaferMap_3d;			//04142023/yukchiu
	//}}AFX_DATA

	short Show;
	short nCjName;
	CString dwCjName[MAXMEPASET * MaXPA];

	CCasMgr CasMgr;

	// Overrides
		// ClassWizard generated virtual function overrides
		//{{AFX_VIRTUAL(CViewContentDlg413)
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Attributes
public:
	void RecalculateStats();
	void GenerateBowA();
	void GenerateBowB();
	void GenSECSReport(short which);
	CPtrList* GetMPList();
	//	void ExportData(CFile &fp);
	CRecipe413* GetCurrentRecipe();
	CString GetReportPointStr(int cnt, CRecipe413* pRcp, CMPoint* p);
	void UpdateReportPoint(CRecipe413* pRcp, CMPoint* p);
	void UpdateReport(CWaferMap& m_cWaferMap);
	void SetupReportHeader();

	// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CViewContentDlg413)
	afx_msg void OnClosetab();
	virtual BOOL OnInitDialog();
	afx_msg void OnEnlarge();
	afx_msg void OnWaferview();
	afx_msg void On2dview();
	afx_msg void OnOptions();
	afx_msg void OnExport();
	afx_msg void OnSavebmp();
	afx_msg void OnProfileview();
	afx_msg void OnColumnclickReport(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnBow();
	afx_msg void OnGensecsreport();
	afx_msg void OnGensecsreport2();
	afx_msg void OnColumnclickStats(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnReload();
	afx_msg void OnBow2();
	afx_msg void OnSwitchview();
	afx_msg void OnCoordinateview();
	afx_msg void OnViewbaseline();
	afx_msg void OnBaselineview();
	afx_msg void OnExport2();
	afx_msg void OnMakebline();
	afx_msg void OnBlcorrect();
	afx_msg void OnBlrecover();
	afx_msg void OnXxx();
	afx_msg void OnXxx2();
	//}}AFX_MSG
	long OnTabSelected(WPARAM wP, LPARAM lP);
	DECLARE_MESSAGE_MAP()
public:
	//04132023/yukchiu
	afx_msg void OnBnClicked3dview();
	// [06262024 ZHIMING
	CButton cRoughnessUnit;
	afx_msg void OnBnClickedRoughnessUnitUm();
	// ]
};
