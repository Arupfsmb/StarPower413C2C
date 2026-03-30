#pragma once

#include "CWLBase.h"

class CCWL : public CCWLBase
{
	CCriticalSection	CS;
	WSADATA				WinSockData;
	SOCKET				TCPClientSocket;
	SOCKADDR_IN			TCPServerAdd;
	int					iSend;
	int					iRecv;
	bool				bConnected;

public:

	CCWL();

	void DisplayError();

	bool Connect(CString address);

	bool Disconnect() {
		closesocket(TCPClientSocket);
		bConnected = false;
	
		return true;
	}

	bool Send(CString str);
	CString Receive();

	bool SendAndResponse(CMD str);

	bool SendAndResponse(CString str);

	bool ProcessResponse(CString str);

	bool GetMeasuredValueMRO(int nChan, double& dVal);

	bool GetMeasuredValueMSO(int nChan, double& dVal);

	bool GetMeasuredValueMFO(int nCmd, int nChan, double& dVal) {
		if (!bConnected) return false;

		if (!SendAndResponse(CmdCompose(MFO, nCmd, nChan))) {
			DisplayError();
			return false;
		}
		else {
			dVal = atof(_ResultArray[0].GetBuffer(0));
			return true;
		}
	}

	bool GetMeasuredValueMCO() {
		if (!bConnected) return false;

		if (!SendAndResponse(CmdCompose(MCO))) {
			DisplayError();
			return false;
		}
		return true;
	}

	bool SetMSOFormat(int n);

	bool GetMSOFormat(int& n);

	bool SetZero(int nChan);

	bool SetCALKValue(float n);						// 10132022 / yukchiu

	bool GetCALKValue(float& n);					// 10132022 / yukchiu
	/*
	* to do continuous data acquisition
	* CSD,1 means using serial
	* CSD,2 means using ethernet
	*/
	bool StartContinuousMode();
	bool StopContinuousMode();
	/*
	* consist of multiple data
	*/
	bool GetContinuousData(std::vector<std::vector<CString>>& _ContinuousArray);
	/*
	* consist of only one data by MCO
	*/
	bool GetContinuousMCOData(std::vector<std::vector<CString>>& _ContinuousArray);

	// [ FSMB
	bool CCWL::GetDataSavingQuantity(int& n);
	bool CCWL::GetDataSavingInterval(int& n);
	bool CCWL::GetDataSavingFuncStatus(int& n);
	bool CCWL::GetDataSavingCirculationStatus(int& n);
	std::vector<CString> CCWL::OutputSavedData();
	std::vector<CString> CCWL::OutputSavedData(CHANNEL ch);
	std::vector<CString> CCWL::OutputSavedData(int _startIndex, int _endIndex);
	std::vector<CString> CCWL::OutputEncoderData();
	std::vector<CString> CCWL::OutputEncoderData(AXIS_ASSIGNED _axis);
	bool CCWL::ClearSavedData();
	bool CCWL::GetDataSavedIndex(int& n);

	void howToUseAbove() {
		std::vector<CString> out;
		int data;
		GetDataSavingQuantity(data);
		GetDataSavingInterval(data);
		GetDataSavingFuncStatus(data);
		GetDataSavingCirculationStatus(data);
		GetDataSavedIndex(data);
		out = OutputSavedData();
		out = OutputSavedData(CHANNEL::CH3);
		out = OutputSavedData(1, 3);
		out = OutputEncoderData();
		out = OutputEncoderData(AXIS_ASSIGNED::X);
		ClearSavedData();
	}
	// ]

	//Tushar //20231227
	bool SetTRGINTFormat();
	bool SetKValue(double k);
	bool GetContinuousMROData(double& data);
	bool SetDisplacementMode(int nChannel);
	bool SetAutoIntensity(int nChannnel, int mode);
	bool SetAutoTunningSetpoint(int nChannnel, int value);
};