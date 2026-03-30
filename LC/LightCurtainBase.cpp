#include "stdafx.h"
#include "LightCurtainBase.h"


CLightCurtainBase::CLightCurtainBase() {
	bInit = FALSE;
}

CLightCurtainBase::~CLightCurtainBase() {}

BOOL CLightCurtainBase::Init()
{
	return TRUE;
}

BOOL CLightCurtainBase::Open(int nPort, DWORD dwBaud, BYTE byData, BYTE byParity, BYTE byStop)
{
	return TRUE;
}


BOOL CLightCurtainBase::GetOpen()
{
	return TRUE;
}

int	 CLightCurtainBase::GetError()
{
	return 0;
}

void CLightCurtainBase::ErrorReset()
{
	;
}

BOOL CLightCurtainBase::GetEnabled()
{
	return TRUE;
}

BOOL CLightCurtainBase::GetSensorTripped()
{
	return TRUE;
}

BOOL CLightCurtainBase::GetValid()
{
	return TRUE;
}


void CLightCurtainBase::SetEnable()
{
	;
}

void CLightCurtainBase::SetDisable()
{
	;
}

void CLightCurtainBase::SetReset()
{
	;
}

void CLightCurtainBase::SetValid(BOOL aOn)
{
	;
}
