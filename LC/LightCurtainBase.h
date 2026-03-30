#pragma once
class CLightCurtainBase
{

public:

	BOOL bInit;

	CLightCurtainBase();
	virtual ~CLightCurtainBase();
	virtual BOOL Init();

	virtual BOOL Open(int nPort, DWORD dwBaud, BYTE byData, BYTE byParity, BYTE byStop);
	//virtual BOOL Create();
	//virtual void Close();
	//virtual void Delete();
	virtual BOOL GetOpen();
	virtual int	 GetError();
	virtual void ErrorReset();
	//Get
	virtual BOOL GetEnabled();
	virtual BOOL GetSensorTripped();
	virtual BOOL GetValid();
	//virtual BOOL GetLogging();
	//Set
	virtual void SetEnable();
	virtual void SetDisable();
	virtual void SetReset();
	virtual void SetValid(BOOL aOn);
	//virtual void SetLogging(BOOL aOn);
};

