#pragma once

#include "SYS/Var.h"

class CDirSys {
	CString rDir;
public:
	void ExtractFileName(CString& name);
	BOOL MakeCurTxtPath(CString& curPath);
	BOOL IsFileEntryExist(CString& filename);
	BOOL GetC2CFileName(CString& filename, BOOL bCurDir);
	BOOL GetTxTFileName(CString& filename);
	CString ExtractFilePath(CString& fullname);
	BOOL MakeCurC2CPath(CString& curPath);
	CString GetRootDir();
	BOOL LocateFile(CString& filename);
	void ChgExt(CString& filename, CString ext);
	void SetRootDir(CString str);
	BOOL GotoDirec(CString fullpath);
	CDirSys();
	virtual ~CDirSys();
};
