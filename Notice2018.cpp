
// Notice2018.cpp : 응용 프로그램에 대한 클래스 동작을 정의합니다.
//

#include "pch.h"
#include "Notice2018.h"
#include "Notice2018Dlg.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// CNotice2018App

BEGIN_MESSAGE_MAP(CNotice2018App, CWinApp)
	ON_COMMAND(ID_HELP, &CWinApp::OnHelp)
END_MESSAGE_MAP()


// CNotice2018App 생성

CNotice2018App::CNotice2018App()
{
	// 다시 시작 관리자 지원
//	m_dwRestartManagerSupportFlags = AFX_RESTART_MANAGER_SUPPORT_RESTART;

	// TODO: 여기에 생성 코드를 추가합니다.
	// InitInstance에 모든 중요한 초기화 작업을 배치합니다.
	//m_pStatus = new CStatus;
}


// 유일한 CNotice2018App 개체입니다.

CNotice2018App theApp;


// CNotice2018App 초기화


BOOL CALLBACK CNotice2018App::searcher(HWND hWnd, LPARAM lParam)
{
#ifndef  _WIN64
	DWORD result;
	LRESULT ok = ::SendMessageTimeout(hWnd,
		WM_ARE_YOU_ME,
		0, 0,
		SMTO_BLOCK | SMTO_ABORTIFHUNG,
		200,
		&result);
	if (ok == 0)
		return TRUE; // ignore this and continue
	if (result == WM_ARE_YOU_ME)
	{ /* found it */
		HWND * target = (HWND *)lParam;
		*target = hWnd;
		return FALSE; // stop search
	} /* found it */
	return TRUE; // continue search
#else
	DWORD_PTR result;
	LRESULT ok = ::SendMessageTimeout(hWnd,
		WM_ARE_YOU_ME,
		0, 0,
		SMTO_BLOCK | SMTO_ABORTIFHUNG,
		200,
		&result);
	if (ok == 0)
		return TRUE; // ignore this and continue
	if (result == WM_ARE_YOU_ME)
	{ /* found it */
		HWND * target = (HWND *)lParam;
		*target = hWnd;
		return FALSE; // stop search
	} /* found it */
	return TRUE; // continue search
#endif
} // CMyApp::searcher


BOOL CNotice2018App::InitInstance()
{

	bool bAlreadyRunning = false;

	HANDLE hMutexOneInstance = ::CreateMutex(NULL, FALSE, createExclusionName(_T("{AD2C73BD-D211-406a-9822-B4117F148672}")));

	// what changes for the alternative solutions
	// is the UID in the above call
	// which will be replaced by a call on
	// createExclusionName

	bAlreadyRunning = (::GetLastError() == ERROR_ALREADY_EXISTS ||
		::GetLastError() == ERROR_ACCESS_DENIED);
	// The call fails with ERROR_ACCESS_DENIED if the Mutex was 
	// created in a different users session because of passing
	// NULL for the SECURITY_ATTRIBUTES on Mutex creation);

	if (bAlreadyRunning)
	{ /* kill this */


		HWND hOther = NULL;
		EnumWindows(searcher, (LPARAM)&hOther);

		if (hOther != NULL)
		{ /* pop up */
			
			AfxMessageBox(_T("Mir관련 소프트웨어가 이미 실행중입니다."), MB_ICONSTOP); 
			::SetForegroundWindow(hOther);
			::ShowWindow(hOther, SW_SHOW);

			if (IsIconic(hOther))
			{ /* restore */
				::ShowWindow(hOther, SW_RESTORE);
			} /* restore */
		} /* pop up */

		return FALSE; // terminates the creation
	} /* kill this */


	// 응용 프로그램 매니페스트가 ComCtl32.dll 버전 6 이상을 사용하여 비주얼 스타일을
	// 사용하도록 지정하는 경우, Windows XP 상에서 반드시 InitCommonControlsEx()가 필요합니다.
	// InitCommonControlsEx()를 사용하지 않으면 창을 만들 수 없습니다.
	INITCOMMONCONTROLSEX InitCtrls;
	InitCtrls.dwSize = sizeof(InitCtrls);
	// 응용 프로그램에서 사용할 모든 공용 컨트롤 클래스를 포함하도록
	// 이 항목을 설정하십시오.
	InitCtrls.dwICC = ICC_WIN95_CLASSES;
	InitCommonControlsEx(&InitCtrls);



	CWinApp::InitInstance();


	AfxEnableControlContainer();

//	if (!AfxInitRichEdit2())
//	{
//		return FALSE;
//	}

	// 대화 상자에 셸 트리 뷰 또는
	// 셸 목록 뷰 컨트롤이 포함되어 있는 경우 셸 관리자를 만듭니다.
//	CShellManager *pShellManager = new CShellManager;

	// MFC 컨트롤의 테마를 사용하기 위해 "Windows 원형" 비주얼 관리자 활성화
//	CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));

	// 표준 초기화
	// 이들 기능을 사용하지 않고 최종 실행 파일의 크기를 줄이려면
	// 아래에서 필요 없는 특정 초기화
	// 루틴을 제거해야 합니다.
	// 해당 설정이 저장된 레지스트리 키를 변경하십시오.
	// TODO: 이 문자열을 회사 또는 조직의 이름과 같은
	// 적절한 내용으로 수정해야 합니다.
	SetRegistryKey(_T("Notice2019"));

#ifdef _UHD_
	m_pHDdaVinci = new CHDdaVinci(3);  // UHD 해상도
	m_pStatus = new CStatus();
#else
#ifdef _MEASURE_MODE_
	_MEASURE_START_(0, _T("HDdaVinci Start"))
		CCGXFrameworkEdit::_useQuicktime = 0;// do not use QuickTime
	m_pHDdaVinci = new CHDdaVinci;
	_MEASURE_END_(0, _T("HDdaVinci End"))
		_MEASURE_START_(1, _T("Status Start"))
		m_pStatus = new CStatus;
	_MEASURE_END_(1, _T("Status"))
#else
	CCGXFrameworkEdit::_useQuicktime = 0;
	m_pHDdaVinci = new CHDdaVinci;
	m_pStatus = new CStatus;
#endif
#endif

	CNotice2018Dlg dlg;
	m_pMainWnd = &dlg;

	LoadSetting();


	INT_PTR nResponse = dlg.DoModal();
	if (nResponse == IDOK)
	{
		// TODO: 여기에 [확인]을 클릭하여 대화 상자가 없어질 때 처리할
		//  코드를 배치합니다.
	}
	else if (nResponse == IDCANCEL)
	{
		// TODO: 여기에 [취소]를 클릭하여 대화 상자가 없어질 때 처리할
		//  코드를 배치합니다.
	}
	else if (nResponse == -1)
	{
#ifdef _DEBUG
		TRACE(/*traceAppMsg, 0,*/ _T("경고: 대화 상자를 만들지 못했으므로 응용 프로그램이 예기치 않게 종료됩니다.\n"));
		TRACE(/*traceAppMsg, 0,*/ _T("경고: 대화 상자에서 MFC 컨트롤을 사용하는 경우 #define _AFX_NO_MFC_CONTROLS_IN_DIALOGS를 수행할 수 없습니다.\n"));
#endif
	}


	// 위에서 만든 셸 관리자를 삭제합니다.
 	//if (pShellManager != NULL)
 	//{
 	//	delete pShellManager;
 	//}

	// 대화 상자가 닫혔으므로 응용 프로그램의 메시지 펌프를 시작하지 않고  응용 프로그램을 끝낼 수 있도록 FALSE를
	// 반환합니다.
	return FALSE;
}

int CNotice2018App::ExitInstance()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	SAFE_DELETE(m_pHDdaVinci);
	SAFE_DELETE(m_pStatus);

	return CWinApp::ExitInstance();
}


CString	GetBaseDir()
{
	TCHAR szBasePath[_MAX_PATH];

	VERIFY(::GetModuleFileName(
		AfxGetApp()->m_hInstance, szBasePath, _MAX_PATH));

	CString strBasePath(szBasePath);

	int nIndex = strBasePath.ReverseFind(_T('\\'));

	if (nIndex > 0)
	{
		strBasePath = strBasePath.Left(nIndex);

		nIndex = strBasePath.ReverseFind(_T('\\'));

		if (nIndex > 0)
		{
			strBasePath = strBasePath.Left(nIndex);
		}
		else
		{
			strBasePath.Empty();
		}
	}
	else {
		strBasePath.Empty();
	}
	return strBasePath;
};


void CNotice2018App::LoadSetting()
{
	CString strTitle = CString(_PROGRAM_TITLE_);

	CNotice2018Dlg* pDlg = reinterpret_cast<CNotice2018Dlg*>(m_pMainWnd);

	for (int i = 0; i < _MAX_RECENT_FILES_NUM_; i++)
	{
		m_pStatus->m_strRecentFileName[i] = GetProfileString(_T("Files"), _T("Recent") + GETSTR(i), m_pStatus->m_strRecentFileName[i]);
	}

	m_pStatus->m_bUseOffset = GetProfileInt(_T("Pos"), _T("UseOffset"), m_pStatus->m_bUseOffset);
	m_pStatus->m_nPosOffsetX = GetProfileInt(_T("Pos"), _T("OffsetX"), m_pStatus->m_nPosOffsetX);
	m_pStatus->m_nPosOffsetY = GetProfileInt(_T("Pos"), _T("OffsetY"), m_pStatus->m_nPosOffsetY);

	m_pStatus->m_strKBSLogoFileName = GetProfileString(_T("KBS_LOGO"), _T("File"), m_pStatus->m_strKBSLogoFileName);
}

void CNotice2018App::SaveSetting()
{
	CNotice2018Dlg* pDlg = reinterpret_cast<CNotice2018Dlg*>(m_pMainWnd);

	for (int i = 0; i < _MAX_RECENT_FILES_NUM_; i++)
	{
		WriteProfileString(_T("Files"), _T("Recent") + GETSTR(i), m_pStatus->m_strRecentFileName[i]);
	}

	WriteProfileInt(_T("Pos"), _T("UseOffset"), m_pStatus->m_bUseOffset);
	WriteProfileInt(_T("Pos"), _T("OffsetX"), m_pStatus->m_nPosOffsetX);
	WriteProfileInt(_T("Pos"), _T("OffsetY"), m_pStatus->m_nPosOffsetY);
	WriteProfileString(_T("KBS_LOGO"), _T("File"), m_pStatus->m_strKBSLogoFileName);
}

CString GetDataDir()   { return GetBaseDir() + TEXT("\\Data\\"); };
CString GetLogDir()    { return GetBaseDir() + TEXT("\\Logs\\"); };
CString GetMirDir()
{
#ifdef _UHD_
	return GetBaseDir() + TEXT("\\Mir_UD\\");
#else
	return GetBaseDir() + TEXT("\\Mir\\");
#endif

};
CString GetMirLeftUpLogoDir()
{
#ifdef _UHD_
	return GetBaseDir() + TEXT("\\Mir_LeftUpLogo_UD\\");
#else
	return GetBaseDir() + TEXT("\\Mir_LeftUpLogo\\");
#endif
};

CString GetMirKBSLogoDir()
{
#ifdef _UHD_
	return GetBaseDir() + TEXT("\\Mir_KBSLogo_UD\\");
#else
	return GetBaseDir() + TEXT("\\Mir_KBSLogo\\");
#endif
};

CString GetImageDir() { return GetBaseDir() + TEXT("\\Resource\\Image\\"); };
