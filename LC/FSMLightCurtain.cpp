#include "stdafx.h"
#include "FSMLightCurtain.h"
#include "..\src\comm.h"
#include "SRC/DOSUtil.h"
CFSMLightCurtain* pFSMLightCurtain = NULL;

CFSMLightCurtain::CFSMLightCurtain()
{
	//pCom = NULL;
	Port = 0;
	
	pFSMLightCurtain = this;
}

CFSMLightCurtain::~CFSMLightCurtain()
{
	Close();
	Delete();
	pFSMLightCurtain = NULL;
}


BOOL CFSMLightCurtain::Init()
{
	bInit = FALSE;
	Port = DosUtil.GetLightCurtainPort();
	Create();
	if (Open(unsigned char(Port), CBR_9600, 8, NOPARITY, ONESTOPBIT)) {
		bInit = TRUE;
	}
	SetDisable();
	SetValid(FALSE);
	SetLogging(TRUE);
	return bInit;
}

BOOL CFSMLightCurtain::Create()
{
	return fLC_Create();
}

BOOL CFSMLightCurtain::Open(int nPort, DWORD dwBaud, BYTE byData, BYTE byParity, BYTE byStop)
{
	return fLC_Open(nPort, dwBaud, byData, byParity, byStop);
}

void CFSMLightCurtain::Close()
{
	if (bInit)
		fLC_Close();
}

void CFSMLightCurtain::Delete()
{
	if (bInit)
		fLC_Delete();
}

BOOL CFSMLightCurtain::GetOpen()
{
	if (bInit)
		return fLC_GetOpen();
	else
		return FALSE;
}

int	 CFSMLightCurtain::GetError()
{
	if (bInit)
		return fLC_GetError();
	else
		return FALSE;
}

void CFSMLightCurtain::ErrorReset()
{
	if (bInit)
		fLC_ErrorReset();
}

BOOL CFSMLightCurtain::GetEnabled()
{
	if (bInit)
		return fLC_GetEnabled();
	else
		return FALSE;
}

BOOL CFSMLightCurtain::GetSensorTripped()
{
	if (bInit)
		return fLC_GetSensorTripped();
	else
		return FALSE;
}

BOOL CFSMLightCurtain::GetValid()
{
	if (bInit)
		return fLC_GetValid();
	else
		return FALSE;
}

BOOL CFSMLightCurtain::GetLogging()
{
	if (bInit)
		return GetLogging();
	else
		return FALSE;
}

void CFSMLightCurtain::SetEnable()
{
	if (bInit)
		fLC_SetEnable();
}

void CFSMLightCurtain::SetDisable()
{
	if (bInit)
		fLC_SetDisable();
}

void CFSMLightCurtain::SetReset()
{
	if (bInit)
		fLC_SetReset();
}

void CFSMLightCurtain::SetValid(BOOL aOn)
{
	if (bInit)
		fLC_SetValid(aOn);
}

void CFSMLightCurtain::SetLogging(BOOL aOn)
{
	if (bInit)
		fLC_SetLogging(aOn);
}

