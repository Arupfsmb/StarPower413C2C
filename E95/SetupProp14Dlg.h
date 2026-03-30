#pragma once

#include "SetupPropComm.h"
#include "ChartWnd.h"
#include "CWL.h"
#include "..\SRC\ResizableDialog.h"
#include <thread>

/////////////////////////////////////////////////////////////////////////////
// CSetupProp81Dlg dialog

class CCoor;
class CMPoint;
class CInfoPanelMain;

class CSetupProp14Dlg : public CResizableDialog, public CSetupPropComm {
public:
	CSetupProp14Dlg(CWnd* pParent = NULL);   // standard constructor
	~CSetupProp14Dlg();

	enum { IDD = IDD_SETUPPROP14 };
	CListCtrl	m_cList;
	CListCtrl	m_cPoint;
	CStatic	m_cMessage;
	CChartWnd	m_cProfile;
	//}}AFX_DATA
public:
	BOOL iRun;

	BOOL bRun;
	thread displacementIntensityPlot;
	void LocalToRecipe();
	void RecipeToLocal();

	void SetupColumnPos();
	void SetupColumnMessage();
	void Renumber();
	void Addzposition(CMPoint* pMP);
	void UpdatePoint(CCoor* p);
	void RelocateToTop(CCoor* p);
	void RelocateToBack(CCoor* p);
	short sign(long value);

	void plotIntensity(CChartWnd* pProfile);//Tushar
	CCWLBase* pCWL;//Tushar
	CWaferMap	m_cWaferMap;//Tushar
	float m_ZPos;

public:
	virtual BOOL DestroyWindow();
protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	virtual void PostNcDestroy();

protected:
	virtual BOOL OnInitDialog();
	afx_msg void OnSaverecipe();
	afx_msg void OnMotioncontrol();
	afx_msg void OnDblclkList1(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnRclickList1(NMHDR* pNMHDR, LRESULT* pResult);
	long OnTabSelected(WPARAM wP, LPARAM lP);
	long OnTabDeselected(WPARAM wP, LPARAM lP);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedMeasureCwl();
	afx_msg void OnBnClickedCalibrateCwl();

	void GetConfocalTotalThickness();
	afx_msg void ChOneDisplamentModeBtn();
	afx_msg void ChTwoDisplacementMode();
	afx_msg void ChOneIntensityBtn();
	afx_msg void ChTwoIntensityBtn();
	afx_msg void OnBnClickedConfocalZHeight();
	afx_msg void OnKillfocusConfocalZPosEdit();
	afx_msg void SetChannelOneZeroBtn();
	afx_msg void SetChannelTwoZeroBtn();
	afx_msg void OnBnClickedResponse();
	afx_msg void OnBnClickedPresence();
	//[03092024
	CEdit m_Buf;
	CEdit m_Offset;
	afx_msg void OnBnClickedInsert();
	CString sBufSize;
	CString sOffset;
	float offset = 0, bufSize = 0;
	//]
};
