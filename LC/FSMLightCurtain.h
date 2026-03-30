#pragma once
#include "LightCurtainBase.h"
class CComm;

#ifndef DLLIMPORT
#define DLLIMPORT extern "C" __declspec(dllimport)
#endif

DLLIMPORT BOOL fLC_Create();
DLLIMPORT BOOL fLC_Open(int nPort, DWORD dwBaud, BYTE byData, BYTE byParity, BYTE byStop);
DLLIMPORT void fLC_Close();
DLLIMPORT void fLC_Delete();
DLLIMPORT BOOL fLC_GetOpen();
DLLIMPORT int fLC_GetError();
DLLIMPORT void fLC_ErrorReset();
DLLIMPORT BOOL fLC_OnOff();

//get
DLLIMPORT BOOL fLC_GetSensorTripped();
DLLIMPORT BOOL fLC_GetEnabled();
DLLIMPORT BOOL fLC_GetValid();
DLLIMPORT BOOL fLC_GetLogging();


//Set
DLLIMPORT void fLC_SetEnable();
DLLIMPORT void fLC_SetDisable();
DLLIMPORT void fLC_SetReset();
DLLIMPORT void fLC_SetValid(BOOL aOn);
DLLIMPORT void fLC_SetLogging(BOOL aOn);



class CFSMLightCurtain :
    public CLightCurtainBase
{
public:

	 BOOL Init();
	 BOOL Open(int nPort, DWORD dwBaud, BYTE byData, BYTE byParity, BYTE byStop);
	 BOOL Create();
	 void Close();
	 void Delete();
	 BOOL GetOpen();
	 int  GetError();
	 void ErrorReset();
	//Get
	 BOOL GetEnabled();
	 BOOL GetSensorTripped();
	 BOOL GetValid();
	 BOOL GetLogging();
	//Set
	 void SetEnable();
	 void SetDisable();
	 void SetReset();
	 void SetValid(BOOL aOn);
	 void SetLogging(BOOL aOn);


	 CFSMLightCurtain();
	virtual ~CFSMLightCurtain();

private:
	
	int Port;

};
extern CFSMLightCurtain* pFSMLightCurtain;
