#pragma once
// EnlargeDlg.h : header file
//

#include "WaferMap.h"

/////////////////////////////////////////////////////////////////////////////
// CEnlargeDlg dialog

class CEnlargeDlg : public CDialog {
	// Construction
public:
	CEnlargeDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CEnlargeDlg)
	enum { IDD = IDD_ENLARGE };
	CWaferMap	m_cWaferMap;
	//}}AFX_DATA

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CEnlargeDlg)
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CEnlargeDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSavebmp();
	afx_msg void OnSavebmp2();
	afx_msg void OnOptions();
	afx_msg void OnProfileview();
	afx_msg void On2dview();
	afx_msg void OnWaferview();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};