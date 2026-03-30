#pragma once
#include "afxdialogex.h"

// CWMap3DDlg dialog

class CWMapView;
class CRecipe413;

class CWMap3DDlg : public CDialog
{
	CWMapView* pView = nullptr;
	CRecipe413* pRcp = nullptr;
	int nDataIdx = 0;
	DECLARE_DYNAMIC(CWMap3DDlg)

public:
	void SetParam(CRecipe413* recipe, int dataIdx) {
		pRcp = recipe; nDataIdx = dataIdx;
	}
	CWMap3DDlg(CWnd* pParent = nullptr);   // standard constructor
	virtual ~CWMap3DDlg();

	enum { IDD = IDD_WAFERMAP3D_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
};
