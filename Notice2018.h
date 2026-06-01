
// Notice2018.h : PROJECT_NAME 응용 프로그램에 대한 주 헤더 파일입니다.
//

#pragma once

#ifndef __AFXWIN_H__
	#error "PCH에 대해 이 파일을 포함하기 전에 'stdafx.h'를 포함합니다."
#endif

#include "NoticeData.h"
#include "resource.h"		// 주 기호입니다.



// CNotice2018App:
// 이 클래스의 구현에 대해서는 Notice2018.cpp을 참조하십시오.
//

class CNotice2018App : public CWinApp
{
public:
	CNotice2018App();

private:
	CStatus* m_pStatus;
	CHDdaVinci* m_pHDdaVinci;

public:
	CHDdaVinci* GetHDdaVinci(void) { return m_pHDdaVinci; }
	CStatus* GetStatus(void) { return m_pStatus; }
	void SetStatus(CStatus* pStatus) { m_pStatus = pStatus; }
	void LoadSetting(void);
	void SaveSetting(void);

	static BOOL CALLBACK searcher(HWND hWnd, LPARAM lParam);


// 재정의입니다.
public:
	virtual BOOL InitInstance();

// 구현입니다.

	DECLARE_MESSAGE_MAP()
	virtual int ExitInstance();
};

extern CNotice2018App theApp;

extern CString GetBaseDir();
extern CString GetDataDir();
extern CString GetLogDir();
extern CString GetMirDir();
//extern CString GetMirLiveDir();
//extern CString GetMir2Dir();
extern CString GetMirLeftUpLogoDir();
extern CString GetMirKBSLogoDir();
extern CString GetImageDir();