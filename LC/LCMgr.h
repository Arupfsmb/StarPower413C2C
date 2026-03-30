#pragma once

#include "IPC/SArams.h"
#include "IPC/Smol.h"
#include "LPObj.h"


class CLightCurtainBase;

class CLCMgr
{
public:

	CLCMgr::CLCMgr();
	CLCMgr::~CLCMgr();

	CLightCurtainBase* pLightCurtain;

	SArams::ARAMSSTATE GetOpMode();
	CLPObj::ACCESSMODE GetLPAccessMode(short port);
	PrcsMgrServices::LPBSTATE GetLPBState(short port);

	HWND m_hWnd;
	HANDLE	m_hThreadLC;
	BOOL	m_bLCThreadSts;


};
UINT CheckLightCurtain(CLCMgr* pFrm);
extern CLCMgr* pLCMgr;
