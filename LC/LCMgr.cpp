#include "stdafx.h"
#include "LCMgr.h"
#include "FSMLightCurtain.h"
#include "SRC/DOSUtil.h"
#include "../Src/Arams.h"
#include "GlobalDeviceContainer.h"
#include "GlobalUIContainer.h"

CLCMgr* pLCMgr = NULL;


CLCMgr::CLCMgr() {

	if (DosUtil.GetLightCurtainPort() != 0) {
		pLightCurtain = new CFSMLightCurtain;
		if (pLightCurtain) {
			pLightCurtain->Init();
			//pTwr->SetConditionAllOff();
			//Set_Idle();  //012324 Masum Added for THEIL 413SA Signal Tower
		}
	}
	else {
		pLightCurtain = new CLightCurtainBase;
	}


	DWORD dwThreadID;
	m_bLCThreadSts = TRUE;
	m_hThreadLC = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)CheckLightCurtain, this, 0, &dwThreadID);
	SetThreadPriority(m_hThreadLC, THREAD_PRIORITY_LOWEST);
	if (!m_hThreadLC) {
		ASSERT(0);
	}


}

CLCMgr::~CLCMgr() {
	m_bLCThreadSts = FALSE;
	DosUtil.Yld(500);
	if (pLightCurtain) {
		delete pLightCurtain;
		pLightCurtain = NULL;
	}
}



UINT CheckLightCurtain(CLCMgr* pFrm)
{
	char chRecv[64] = { 0 };
	char chSend[64] = { 0 };

	while (pFrm->m_bLCThreadSts)
	{
		if (pFrm->pLightCurtain->GetValid() && pFrm->pLightCurtain->GetEnabled() &&
			pFrm->pLightCurtain->GetSensorTripped() && pFrm->pLightCurtain->bInit)
		{
			//pFrm->pLightCurtain->SetValid(FALSE);
			//pGDev->SetAlarm(CAlrmList::E84LIGHTCURTAININTL);
			//::PostMessage(pFrm->m_hWnd, ID_COM_E84LIGHTCURTAINTRIP, NULL, NULL);

		}
		DosUtil.Yld(500);
	}
	pFrm->m_hThreadLC = NULL;
	return 0L;
}

CLPObj::ACCESSMODE CLCMgr::GetLPAccessMode(short port) {
	return CLPObj::ACCESSMODE(0);
}

PrcsMgrServices::LPBSTATE CLCMgr::GetLPBState(short port) {
	return pGDev->GetLPState(port);
}

SArams::ARAMSSTATE CLCMgr::GetOpMode() {
	return pGDev->GetARAMSState();
}

