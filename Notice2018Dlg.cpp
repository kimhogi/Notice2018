// Notice2018Dlg.cpp : 구현 파일
//


#include "pch.h"
#include "Notice2018.h"
#include "Notice2018Dlg.h"
#include "afxdialogex.h"

#include <algorithm>
#include <set>
#include <Dbt.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

//using namespace libxl;

static UINT BASED_CODE	indicators[] = {
	ID_INDICATOR_FILENAME,
	ID_INDICATOR_ONAIR,
	ID_INDICATOR_ONAIR_ELAPSED,
	ID_INDICATOR_SUPER,
	ID_INDICATOR_MOUSE_POS,
	ID_INDICATOR_TIME,
	ID_INDICATOR_BUILD

};
// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
	enum { IDD = IDD_ABOUTBOX };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(CAboutDlg::IDD)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CNotice2018Dlg 대화 상자

CNotice2018Dlg::CNotice2018Dlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CNotice2018Dlg::IDD, pParent)
	, m_bLive(FALSE)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);

	m_pStatus = theApp.GetStatus();
	m_pHDdaVinci = theApp.GetHDdaVinci();
	m_btnSuperInOut.SetHDdaVinci(m_pHDdaVinci);

	m_pAliasStringList = new CStringList;
	m_pLayerAliasStringList = new CStringList;

	m_UnSelectButtonColor = RGB(0, 180, 0);
	m_SelectButtonColor = RGB(0xFF, 0x00, 0x00);

	m_bAutoDisplay = TRUE;

	m_nAgeSelect = AGE_ALL;

	m_nCurCounter = 1;
	m_nLeftUpCurCounter = 1;
	m_nLogCount = 0;

	m_strTempFileName = GetDataDir() + _T("임시파일.Nt3");

	m_bDispBlankString = FALSE;

	m_bPrevOnAir          = FALSE;
	m_bOnAirElapsedRunning = FALSE;
	m_bPrevSuperIn = FALSE;

	m_nAgePosX = -1;
	m_nAgePosY = -1;

	// Double Buffering Shadow 초기화
	m_bShadowReady = FALSE;
	m_nShadowPreparedRow = -1;
	m_hShadowCompleteEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
	m_bShadowCSSInProgress = FALSE;
	m_bShadowCancelled = FALSE;

//	m_strLeftUpSideFileName = _T("");

}

void CNotice2018Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);

	DDX_Control(pDX, IDC_BUTTON_SUPER, m_btnSuperInOut);
	DDX_Control(pDX, IDC_STATIC_FPG_PREVIEW, m_PreviewStatic);
	DDX_Control(pDX, IDC_CHECK_DISP_NOTICE, m_btnDispNotice);
	DDX_Control(pDX, IDC_CHECK_DISP_AGE, m_btnDispAge);
	DDX_Control(pDX, IDC_CHECK_DISP_LEFTUP, m_btnDispLeftUp);
	DDX_Control(pDX, IDC_CHECK_DISP_KBS_LOGO, m_btnDispKBSLogo);
	DDX_Control(pDX, IDC_BUTTON_APPLY, m_btnApply);
	DDX_Check(pDX, IDC_CHECK_DISP_NOTICE, m_pStatus->m_bDispState[DISP_NOTICE]);
	DDX_Check(pDX, IDC_CHECK_DISP_AGE, m_pStatus->m_bDispState[DISP_AGE]);
	DDX_Check(pDX, IDC_CHECK_DISP_LEFTUP, m_pStatus->m_bDispState[DISP_LEFTUPSIDE]);
	DDX_Check(pDX, IDC_CHECK_DISP_KBS_LOGO, m_pStatus->m_bDispState[DISP_KBS_LOGO]);
	DDX_Control(pDX, IDC_LIST_LOG, m_ListBoxLog);
	DDX_Radio(pDX, IDC_RADIO_AGE_ALL, m_nAgeSelect);
	DDX_Check(pDX, IDC_CHECK_AUTO_DISPLAY, m_bAutoDisplay);
	DDX_Text(pDX, IDC_EDIT_REPEAT_COUNT, m_pStatus->m_nRepeatCount);
	DDX_Text(pDX, IDC_STATIC_ITERATION, m_nCurCounter);
	DDX_Text(pDX, IDC_EDIT_LEFTUP_REPEAT_COUNT, m_pStatus->m_nLeftUpRepeatCount);
	DDX_Text(pDX, IDC_STATIC_LEFTUP_ITERATION, m_nLeftUpCurCounter);
	DDX_Check(pDX, IDC_CHECK_USE_OFFSET, m_pStatus->m_bUseOffset);
	DDX_Text(pDX, IDC_CHECK_DISP_LEFTUP, CFileUtils::ExtractFileName(m_pStatus->m_strLeftUpLogoFileName));
	DDX_Text(pDX, IDC_CHECK_DISP_KBS_LOGO, CFileUtils::ExtractFileName(m_pStatus->m_strKBSLogoFileName));
	DDX_Text(pDX, IDC_COMBO_TEMPLATE, CFileUtils::ExtractFileName(m_pStatus->m_strTemplateFileName));
	DDX_Text(pDX, IDC_BUTTON_LOAD_RECENT_FILE_1, CFileUtils::ExtractOnlyFileName(m_pStatus->m_strRecentFileName[0]));
	DDX_Text(pDX, IDC_BUTTON_LOAD_RECENT_FILE_2, CFileUtils::ExtractOnlyFileName(m_pStatus->m_strRecentFileName[1]));
	DDX_Text(pDX, IDC_BUTTON_LOAD_RECENT_FILE_3, CFileUtils::ExtractOnlyFileName(m_pStatus->m_strRecentFileName[2]));
	DDX_Text(pDX, IDC_BUTTON_LOAD_RECENT_FILE_4, CFileUtils::ExtractOnlyFileName(m_pStatus->m_strRecentFileName[3]));
	DDX_Text(pDX, IDC_BUTTON_LOAD_RECENT_FILE_5, CFileUtils::ExtractOnlyFileName(m_pStatus->m_strRecentFileName[4]));
	DDX_Text(pDX, IDC_BUTTON_LOAD_RECENT_FILE_6, CFileUtils::ExtractOnlyFileName(m_pStatus->m_strRecentFileName[5]));
	DDX_Text(pDX, IDC_BUTTON_LOAD_RECENT_FILE_7, CFileUtils::ExtractOnlyFileName(m_pStatus->m_strRecentFileName[6]));
	DDX_Text(pDX, IDC_BUTTON_LOAD_RECENT_FILE_8, CFileUtils::ExtractOnlyFileName(m_pStatus->m_strRecentFileName[7]));
	DDX_Text(pDX, IDC_BUTTON_LOAD_RECENT_FILE_9, CFileUtils::ExtractOnlyFileName(m_pStatus->m_strRecentFileName[8]));
	DDX_Text(pDX, IDC_BUTTON_LOAD_RECENT_FILE_10, CFileUtils::ExtractOnlyFileName(m_pStatus->m_strRecentFileName[9]));
	DDX_Control(pDX, IDC_BUTTON_LOAD_RECENT_FILE_1, m_btnRecentFiles[0]);
	DDX_Control(pDX, IDC_BUTTON_LOAD_RECENT_FILE_2, m_btnRecentFiles[1]);
	DDX_Control(pDX, IDC_BUTTON_LOAD_RECENT_FILE_3, m_btnRecentFiles[2]);
	DDX_Control(pDX, IDC_BUTTON_LOAD_RECENT_FILE_4, m_btnRecentFiles[3]);
	DDX_Control(pDX, IDC_BUTTON_LOAD_RECENT_FILE_5, m_btnRecentFiles[4]);
	DDX_Control(pDX, IDC_BUTTON_LOAD_RECENT_FILE_6, m_btnRecentFiles[5]);
	DDX_Control(pDX, IDC_BUTTON_LOAD_RECENT_FILE_7, m_btnRecentFiles[6]);
	DDX_Control(pDX, IDC_BUTTON_LOAD_RECENT_FILE_8, m_btnRecentFiles[7]);
	DDX_Control(pDX, IDC_BUTTON_LOAD_RECENT_FILE_9, m_btnRecentFiles[8]);
	DDX_Control(pDX, IDC_BUTTON_LOAD_RECENT_FILE_10, m_btnRecentFiles[9]);
	DDX_Text(pDX, IDC_EDIT_POS_X_OFFSET, m_pStatus->m_nPosOffsetX);
	DDX_Text(pDX, IDC_EDIT_POS_Y_OFFSET, m_pStatus->m_nPosOffsetY);
	DDX_Control(pDX, IDC_CHECK_USE_OFFSET, m_btnUseOffset);


}

BEGIN_MESSAGE_MAP(CNotice2018Dlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_MESSAGE(WM_SUPER_INOUT, OnSuperInOut)
	ON_MESSAGE(WM_HDDAVINCI_CLEAR, OnHDdaVinciClear)
	ON_MESSAGE(WM_UPDATEDATA,OnUpdateData)
	ON_MESSAGE(WM_NOTICE_LIST_PLAY_COMPLETE, OnNoticeListPlayComplete)
	ON_MESSAGE(WM_AGE_PLAY_COMPLETE, OnAgePlayComplete)

	ON_MESSAGE(WM_GRID_EDIT_FINISH, OnGridEditFinish)
	ON_MESSAGE(WM_GRID_LBUTTON_CLICKED,OnGridLButtonClicked)
	ON_REGISTERED_MESSAGE(WM_ARE_YOU_ME, OnAreYouMe)
	ON_WM_DESTROY()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BUTTON_SAVE, &CNotice2018Dlg::OnBnClickedButtonSave)
	ON_BN_CLICKED(IDC_BUTTON_SAVEAS, &CNotice2018Dlg::OnBnClickedButtonSaveas)
	ON_BN_CLICKED(IDC_BUTTON_LOAD, &CNotice2018Dlg::OnBnClickedButtonLoad)
	ON_BN_CLICKED(IDC_BUTTON_LOADRESENT, &CNotice2018Dlg::OnBnClickedButtonLoadresent)
	ON_CBN_SELCHANGE(IDC_COMBO_TEMPLATE, &CNotice2018Dlg::OnCbnSelchangeComboTemplate)
	ON_BN_CLICKED(IDC_BUTTON_RELOAD_SCROLL_TEMPLATE, &CNotice2018Dlg::OnBnClickedButtonReloadScrollTemplate)
	ON_BN_CLICKED(IDC_BUTTON_APPLY, &CNotice2018Dlg::OnBnClickedButtonApply)
	ON_BN_CLICKED(IDC_BUTTON_UP, &CNotice2018Dlg::OnBnClickedButtonUp)
	ON_BN_CLICKED(IDC_BUTTON_DOWN, &CNotice2018Dlg::OnBnClickedButtonDown)
	ON_BN_CLICKED(IDC_CHECK_DISP_NOTICE, &CNotice2018Dlg::OnBnClickedCheckDispNotice)
	ON_BN_CLICKED(IDC_BUTTON_FIX, &CNotice2018Dlg::OnBnClickedButtonFix)
	ON_BN_CLICKED(IDC_CHECK_DISP_AGE, &CNotice2018Dlg::OnBnClickedCheckDispAge)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR, &CNotice2018Dlg::OnBnClickedButtonClear)
	ON_BN_CLICKED(IDC_BUTTON_LOG_CLEAR, &CNotice2018Dlg::OnBnClickedButtonLogClear)
	ON_EN_CHANGE(IDC_EDIT_REPEAT_COUNT, &CNotice2018Dlg::OnEnChangeEditRepeatCount)
	ON_BN_CLICKED(IDC_BUTTON_COUNTUP, &CNotice2018Dlg::OnBnClickedButtonCountup)
	ON_BN_CLICKED(IDC_BUTTON_COUNTDOWN, &CNotice2018Dlg::OnBnClickedButtonCountdown)

	ON_BN_CLICKED(IDC_RADIO_AGE_ALL, &CNotice2018Dlg::OnBnClickedRadioAgeAll)
	ON_BN_CLICKED(IDC_RADIO_AGE_7, &CNotice2018Dlg::OnBnClickedRadioAge7)
	ON_BN_CLICKED(IDC_RADIO_AGE_12, &CNotice2018Dlg::OnBnClickedRadioAge12)
	ON_BN_CLICKED(IDC_RADIO_AGE_15, &CNotice2018Dlg::OnBnClickedRadioAge15)
	ON_BN_CLICKED(IDC_RADIO_AGE_19, &CNotice2018Dlg::OnBnClickedRadioAge19)
	ON_BN_CLICKED(IDC_CHECK_DISP_LEFTUP, &CNotice2018Dlg::OnBnClickedCheckDispLeftup)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_FPG, &CNotice2018Dlg::OnBnClickedButtonLoadFpg)
	ON_CBN_SELCHANGE(IDC_COMBO_TEMPLATE2, &CNotice2018Dlg::OnCbnSelchangeComboTemplate2)
	ON_BN_CLICKED(IDC_CHECK_AUTO_DISPLAY, &CNotice2018Dlg::OnBnClickedCheckAutoDisplay)
	ON_BN_CLICKED(IDC_BUTTON_LEFTUP_CLEAN, &CNotice2018Dlg::OnBnClickedButtonLeftupClean)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_RECENT_FILE_1, &CNotice2018Dlg::OnBnClickedButtonLoadRecentFile1)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_RECENT_FILE_2, &CNotice2018Dlg::OnBnClickedButtonLoadRecentFile2)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_RECENT_FILE_3, &CNotice2018Dlg::OnBnClickedButtonLoadRecentFile3)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_RECENT_FILE_4, &CNotice2018Dlg::OnBnClickedButtonLoadRecentFile4)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_RECENT_FILE_5, &CNotice2018Dlg::OnBnClickedButtonLoadRecentFile5)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_RECENT_FILE_6, &CNotice2018Dlg::OnBnClickedButtonLoadRecentFile6)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_RECENT_FILE_7, &CNotice2018Dlg::OnBnClickedButtonLoadRecentFile7)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_RECENT_FILE_8, &CNotice2018Dlg::OnBnClickedButtonLoadRecentFile8)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_RECENT_FILE_9, &CNotice2018Dlg::OnBnClickedButtonLoadRecentFile9)
	ON_BN_CLICKED(IDC_BUTTON_LOAD_RECENT_FILE_10, &CNotice2018Dlg::OnBnClickedButtonLoadRecentFile10)
	
	ON_EN_CHANGE(IDC_EDIT_LEFTUP_REPEAT_COUNT, &CNotice2018Dlg::OnEnChangeEditLeftupRepeatCount)
	ON_BN_CLICKED(IDC_BUTTON_LEFTUP_COUNTUP, &CNotice2018Dlg::OnBnClickedButtonLeftupCountup)
	ON_BN_CLICKED(IDC_BUTTON_LEFTUP_COUNTDOWN, &CNotice2018Dlg::OnBnClickedButtonLeftupCountdown)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_CHECK_DISP_KBS_LOGO, &CNotice2018Dlg::OnBnClickedCheckDispKbsLogo)
	ON_CBN_SELCHANGE(IDC_COMBO_KBS_LOGO_TEMPLATE, &CNotice2018Dlg::OnCbnSelchangeComboKbsLogoTemplate)
	ON_BN_CLICKED(IDC_BUTTON_RELOAD_KBS_LOGO_FPG, &CNotice2018Dlg::OnBnClickedButtonReloadKbsLogoFpg)
	ON_BN_CLICKED(IDC_CHECK_USE_OFFSET, &CNotice2018Dlg::OnBnClickedCheckUseOffset)
	ON_EN_CHANGE(IDC_EDIT_POS_X_OFFSET, &CNotice2018Dlg::OnEnChangeEditPosXOffset)
	ON_EN_CHANGE(IDC_EDIT_POS_Y_OFFSET, &CNotice2018Dlg::OnEnChangeEditPosYOffset)
	ON_BN_CLICKED(IDC_BUTTON_Y_OFFSET_UP, &CNotice2018Dlg::OnBnClickedButtonYOffsetUp)
	ON_BN_CLICKED(IDC_BUTTON_Y_OFFSET_DOWN, &CNotice2018Dlg::OnBnClickedButtonYOffsetDown)
	ON_BN_CLICKED(IDC_BUTTON_X_OFFSET_LEFT, &CNotice2018Dlg::OnBnClickedButtonXOffsetLeft)
	ON_BN_CLICKED(IDC_BUTTON_Y_OFFSET_RIGHT, &CNotice2018Dlg::OnBnClickedButtonYOffsetRight)
	ON_WM_MOUSEMOVE()
	ON_BN_CLICKED(IDC_BUTTON_OPEN_LOG_FILE, &CNotice2018Dlg::OnBnClickedButtonOpenLogFile)
	ON_BN_CLICKED(IDC_BUTTON_OPEN_LOG_FOLDER, &CNotice2018Dlg::OnBnClickedButtonOpenLogFolder)
END_MESSAGE_MAP()


// CNotice2018Dlg 메시지 처리기

BOOL CNotice2018Dlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != NULL)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.


#ifdef _FAST_TEST_
	PrintLog(_T("FAST TEST MODE START!!!"), TRUE);
#endif

	SetTimer(ID_TIMER_TIME, 800, NULL);
 
	InitControls();

	OnBnClickedButtonReloadScrollTemplate();
	OnBnClickedButtonLoadFpg();
	OnBnClickedButtonReloadKbsLogoFpg();

	PrintLog(_T("우상단 프로그램 시작"));
	UpdateData(FALSE);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CNotice2018Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CNotice2018Dlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

LRESULT CNotice2018Dlg::OnAreYouMe(WPARAM, LPARAM)
{
	return WM_ARE_YOU_ME;
}

LRESULT CNotice2018Dlg::OnSuperInOut(WPARAM wParam, LPARAM lParam)
{
	m_btnSuperInOut.SuperIn(TRUE);
	
//	m_btnSuperInOut.Toggle();
	return 0;
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CNotice2018Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

void CNotice2018Dlg::InitControls(void)
{
	InitStatusBar();

	SetUpGrids();

	m_pHDdaVinci->InitCanvas(GetDlgItem(IDC_STATIC_FPG_PREVIEW)->GetSafeHwnd(), 0);

	m_PreviewStatic.SetCanvas(m_pHDdaVinci->GetCanvas());

	m_btnSuperInOut.SuperIn(TRUE);

	GetAgePos();   // 나이 표출 위치를 구해놓는다.

	m_btnDispNotice.SetFlat(FALSE);
	m_btnApply.SetFlat(FALSE);
	m_btnDispAge.SetFlat(FALSE);
	m_btnDispLeftUp.SetFlat(FALSE);
	m_btnDispKBSLogo.SetFlat(FALSE);
	m_btnUseOffset.SetFlat(FALSE);

	for (int i = 0; i < _MAX_RECENT_FILES_NUM_; i++)
	{
		m_btnRecentFiles[i].SetFlat(FALSE);
	}

	DlgItemSetFont();

	GetDlgItem(IDC_RADIO_AGE_ALL)->EnableWindow(FALSE);
	GetDlgItem(IDC_RADIO_AGE_7)->EnableWindow(FALSE);
	GetDlgItem(IDC_RADIO_AGE_12)->EnableWindow(FALSE);
	GetDlgItem(IDC_RADIO_AGE_15)->EnableWindow(FALSE);
	GetDlgItem(IDC_RADIO_AGE_19)->EnableWindow(FALSE);

	m_pComboTemplate = static_cast<CComboBox*>(GetDlgItem(IDC_COMBO_TEMPLATE));
	m_pComboTemplate2 = static_cast<CComboBox*>(GetDlgItem(IDC_COMBO_TEMPLATE2));
	m_pComboKBSLogoTemplate = static_cast<CComboBox*>(GetDlgItem(IDC_COMBO_KBS_LOGO_TEMPLATE));

	DrawPreview(m_pStatus->m_strTemplateFileName);
}


void CNotice2018Dlg::SetStautsBar_PaneColor(INT nID, COLORREF clrText, COLORREF clrBack)
{
	m_statusBar.SetFgColor(nID, clrText, RGB(180, 180, 180));
	m_statusBar.SetBkColor(nID, clrBack, RGB(180, 180, 180));
}

void CNotice2018Dlg::WriteStatusBar_FileName(CString strFileName)
{
	m_statusBar.SetPaneText(ID_INDICATOR_FILENAME - ID_INDICATOR_FILENAME, _T("File : ") + strFileName);
}

void CNotice2018Dlg::WriteStatusBar_OnAir(void)
{
	BOOL bOnAir = m_pStatus->IsOnAir();
	CString strOnAirStatus = bOnAir ? _T("On Air") : _T("Off Air");

	m_statusBar.SetPaneText(ID_INDICATOR_ONAIR - ID_INDICATOR_FILENAME, strOnAirStatus);


	if (bOnAir)
	{
		SetStautsBar_PaneColor(ID_INDICATOR_ONAIR - ID_INDICATOR_FILENAME, _COLOR_WHITE_, _COLOR_RED_);
		m_statusBar.SetFont(ID_INDICATOR_ONAIR - ID_INDICATOR_FILENAME, lfBold_StatusBarFont);

		if (!m_bOnAirElapsedRunning)
		{
			m_tOnAirStart          = CTime::GetCurrentTime();
			m_bOnAirElapsedRunning = TRUE;
			SetTimer(ID_TIMER_ONAIR_ELAPSED, 1000, NULL);
		}
	}
	else
	{
		SetStautsBar_PaneColor(ID_INDICATOR_ONAIR - ID_INDICATOR_FILENAME, _COLOR_BLACK_, _COLOR_DEFAULT_);
		m_statusBar.SetFont(ID_INDICATOR_ONAIR - ID_INDICATOR_FILENAME, lfDefault_StatusBarFont);

		if (m_bOnAirElapsedRunning)
		{
			KillTimer(ID_TIMER_ONAIR_ELAPSED);
			m_bOnAirElapsedRunning = FALSE;
			m_statusBar.SetPaneText(ID_INDICATOR_ONAIR_ELAPSED - ID_INDICATOR_FILENAME, _T(""));
			SetDlgItemText(IDC_STATIC_CSS_MARK, _T("CCS 교체 가능"));
		}
	}


}

void CNotice2018Dlg::WriteStatusBar_SuperInOut(void)
{
	BOOL bSuperIn = m_btnSuperInOut.IsSuperIn();

	CString strSuper = bSuperIn ? _T("Super In") : _T("Super Out");
	m_statusBar.SetPaneText(ID_INDICATOR_SUPER - ID_INDICATOR_FILENAME, strSuper);

	if (bSuperIn)
	{
		SetStautsBar_PaneColor(ID_INDICATOR_SUPER - ID_INDICATOR_FILENAME, _COLOR_WHITE_, _COLOR_RED_);
		m_statusBar.SetFont(ID_INDICATOR_SUPER - ID_INDICATOR_FILENAME, lfBold_StatusBarFont);
	}
	else
	{
		SetStautsBar_PaneColor(ID_INDICATOR_SUPER - ID_INDICATOR_FILENAME, _COLOR_BLACK_, _COLOR_DEFAULT_);
		m_statusBar.SetFont(ID_INDICATOR_SUPER - ID_INDICATOR_FILENAME, lfDefault_StatusBarFont);
	}

}

void CNotice2018Dlg::WriteStatusBar_MousePos(CPoint pt)
{
	CString strPos;

	strPos.Format(_T("X Pos : %4d , Y Pos : %4d"), pt.x, pt.y);

	m_statusBar.SetPaneText(ID_INDICATOR_MOUSE_POS - ID_INDICATOR_FILENAME, strPos);
}

void CNotice2018Dlg::WriteStatusBar_Time(void)
{
	CString strTime = CTime::GetCurrentTime().Format(_T("%Y %m %d (%a) %H:%M:%S"));

	m_statusBar.SetPaneText(ID_INDICATOR_TIME - ID_INDICATOR_FILENAME, strTime);

}

void CNotice2018Dlg::WriteStatusBar_BuildTime(void)
{

#ifndef _WIN64
	char chDate[MAX_PATH];
	sprintf(chDate, ("KBS Notice 2026 HD x86 Build : %s.%s"), __DATE__, __TIME__);  // 빌드 시간을 표시한다.
#else
#ifdef _UHD_
	char chDate[MAX_PATH];
	sprintf(chDate, ("KBS Notice CSS 2026 UHD Build : %s.%s"), __DATE__, __TIME__);  // 빌드 시간을 표시한다.
#else
	char chDate[MAX_PATH];
	sprintf(chDate, ("KBS Notice CSS 2026 Build : %s.%s"), __DATE__, __TIME__);  // 빌드 시간을 표시한다.

#endif

#endif

	USES_CONVERSION;
	CString strBuild = A2T(chDate);

	m_statusBar.SetPaneText(ID_INDICATOR_BUILD - ID_INDICATOR_FILENAME, strBuild);

}

bool CNotice2018Dlg::InitStatusBar(void)
{
	if (!m_statusBar.CreateStatusBar(this, indicators, sizeof(indicators) / sizeof(UINT)))
	{
		return false;
	}

	// 	BOOL b = m_statusBar.SetIndicators(indicators,sizeof(indicators)/sizeof(UINT)); 

	CRect rect;
	GetClientRect(&rect); //Size the two panes 
	m_statusBar.SetPaneInfo(ID_INDICATOR_FILENAME - ID_INDICATOR_FILENAME, ID_INDICATOR_FILENAME, SBPS_NORMAL, 700);
	m_statusBar.SetPaneInfo(ID_INDICATOR_ONAIR - ID_INDICATOR_FILENAME,         ID_INDICATOR_FILENAME, SBPS_NORMAL, 70);
	m_statusBar.SetPaneInfo(ID_INDICATOR_ONAIR_ELAPSED - ID_INDICATOR_FILENAME, ID_INDICATOR_FILENAME, SBPS_NORMAL, 90);
	m_statusBar.SetPaneInfo(ID_INDICATOR_SUPER - ID_INDICATOR_FILENAME,         ID_INDICATOR_FILENAME, SBPS_NORMAL, 70);
	m_statusBar.SetPaneInfo(ID_INDICATOR_MOUSE_POS - ID_INDICATOR_FILENAME, ID_INDICATOR_FILENAME, SBPS_NORMAL, 150);
	m_statusBar.SetPaneInfo(ID_INDICATOR_TIME - ID_INDICATOR_FILENAME, ID_INDICATOR_FILENAME, SBPS_NORMAL, 250);
	m_statusBar.SetPaneInfo(ID_INDICATOR_BUILD - ID_INDICATOR_FILENAME, ID_INDICATOR_TIME, SBPS_STRETCH, 0); //This is where we actually draw it on the screen 

	m_statusBar.SetMode(ID_INDICATOR_FILENAME - ID_INDICATOR_FILENAME, XSB_TEXT | DT_LEFT);
	m_statusBar.SetMode(ID_INDICATOR_ONAIR - ID_INDICATOR_FILENAME,         XSB_TEXT | DT_CENTER | DT_VCENTER);
	m_statusBar.SetMode(ID_INDICATOR_ONAIR_ELAPSED - ID_INDICATOR_FILENAME, XSB_TEXT | DT_CENTER | DT_VCENTER);
	m_statusBar.SetMode(ID_INDICATOR_SUPER - ID_INDICATOR_FILENAME,         XSB_TEXT | DT_CENTER | DT_VCENTER);
	m_statusBar.SetMode(ID_INDICATOR_MOUSE_POS - ID_INDICATOR_FILENAME, XSB_TEXT | DT_CENTER | DT_VCENTER);
	m_statusBar.SetMode(ID_INDICATOR_TIME - ID_INDICATOR_FILENAME, XSB_TEXT | DT_CENTER | DT_VCENTER);
	m_statusBar.SetMode(ID_INDICATOR_BUILD - ID_INDICATOR_FILENAME, XSB_TEXT | DT_CENTER | DT_VCENTER); //This is where we actually draw it on the screen 


	m_statusBar.SetFont(ID_INDICATOR_FILENAME - ID_INDICATOR_FILENAME, _T("MS Shell Dlg"), 80);
	m_statusBar.SetFont(ID_INDICATOR_TIME - ID_INDICATOR_FILENAME, _T("MS Shell Dlg"), 80);

	lfDefault_StatusBarFont = m_statusBar.GetFont(0);
	lfBold_StatusBarFont = lfDefault_StatusBarFont;

	lfBold_StatusBarFont.lfWeight = 700;  // Normal 400, Bold 700

	RepositionBars(AFX_IDW_CONTROLBAR_FIRST, AFX_IDW_CONTROLBAR_LAST, ID_INDICATOR_BUILD);

	SetTimer(ID_TIMER_TIME, 300, NULL);

	WriteStatusBar_FileName(BLANK_STRING);
	WriteStatusBar_BuildTime();

	return true;

}

void CNotice2018Dlg::TimedMessageBox(HWND hWnd, CString strTitle, CString strMessage, UINT uiTime, UINT nFlags, UINT defaultReturn, BOOL bShowStatus)
{
	BOOL		stoppedByUser = FALSE;
	UINT		erg;
	CString     strResult;

	if (uiTime > 0)
		erg = CDlgTimedMessageBox::TimedMessageBox(nFlags, strMessage, strTitle,
		uiTime, defaultReturn, _T(" %lu Sec.."),
		hWnd, &stoppedByUser);
	else
		erg = ::MessageBox(hWnd, strMessage, strTitle, MB_OK);

	if (!bShowStatus)
		return;

	switch (erg)
	{
	case IDOK:		strResult = _T("IDOK");			 break;
	case IDCANCEL:	strResult = _T("IDCANCEL");		 break;
	case IDABORT:	strResult = _T("IDABORT");		 break;
	case IDRETRY:	strResult = _T("IDRETRY");		 break;
	case IDIGNORE:	strResult = _T("IDIGNORE");		 break;
	case IDYES:		strResult = _T("IDYES");  		 break;
	case IDNO:		strResult = _T("IDNO");			 break;
	default:		    strResult.Format(_T("%d"), erg); break;

	}

	strMessage.Format(_T("The MessageBox returned %s, User-Stop=%d"), strResult, stoppedByUser);
	::MessageBox(NULL, strMessage, _T("Info"), MB_OK);

}

void CNotice2018Dlg::PrintLog(CString strLog, BOOL bUseMessageBox, CString strTitle)
{
#ifdef _PRINT_LOG_

	if (strLog.Trim() == BLANK_STRING) return;

	m_nLogCount++;

	if (m_nLogCount > 100)
	{
		m_ListBoxLog.ResetContent();
		m_nLogCount = 0;
	}

	wchar_t chCR = 0x0D;
	wchar_t chLF = 0x0A;
	CString strCRLF = CString(chCR) + CString(chLF);
	CTime time = CTime::GetCurrentTime();
	CString strTime = time.Format(_T("%H:%M:%S | "));
	CString strLine = strTime + strLog + strCRLF;
	m_ListBoxLog.InsertString(0, strLine);

	if (bUseMessageBox)
	{
		TimedMessageBox(this->GetSafeHwnd(), strTitle, strLog, 5000, MB_ICONEXCLAMATION | MB_OK);
	}

	CString strLogPath = GetLogDir();

	if (!CFileUtils::ExistFile(strLogPath))
	{
		_wmkdir(strLogPath);
	}

	CString strFileName = strLogPath + _T("LOG_") + time.Format(_T("%Y_%m_%d")) + _T(".Log");

	FILE *fStream;
	errno_t err;

	setlocale(LC_ALL, "Korean");
	err = _wfopen_s(&fStream, strFileName.GetBuffer(), _T("a+t"));
	if (err != 0 || fStream == NULL)
	{
		TimedMessageBox(this->GetSafeHwnd(), _T("Warning"), _T("Log File Write Error!!!"), 5000, MB_ICONEXCLAMATION | MB_OK);
		return;
	}

	CStdioFile file(fStream);

	file.WriteString(strLine);

	file.Close();
#endif
}

BOOL CNotice2018Dlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	CWnd* pWnd;
	CString strData;
	CString strOldFontName;
	CString strFontSize;
	INT nIndex = -1;
 
	BOOL bGridFocus = FALSE;

	if (m_statusBar)
	{
		BOOL bOnAir   = m_pStatus->IsOnAir();
		BOOL bSuperIn = m_btnSuperInOut.IsSuperIn();
		if (bOnAir != m_bPrevOnAir)
		{
			m_bPrevOnAir = bOnAir;
			WriteStatusBar_OnAir();
		}
		if (bSuperIn != m_bPrevSuperIn)
		{
			m_bPrevSuperIn = bSuperIn;
			WriteStatusBar_SuperInOut();
		}
	}

	switch (pMsg->message)
	{

	case WM_KEYDOWN:		                     // WM_CHAR로 하면 control key들은 먹지 않는다.

		switch (pMsg->wParam)
		{

		case VK_F2:
			m_btnSuperInOut.Toggle();
			break;

		case VK_RETURN:
			pWnd = GetFocus();

			if (pWnd == GetDlgItem(IDC_EDIT_REPEAT_COUNT))
			{
				pWnd->GetWindowText(strData);
				if (IsNumberString(strData))                    // 숫자일때만 데이터를 업데이트한다.
				{
					m_pStatus->m_nRepeatCount = GETINT(strData);

					SetDlgItemText(IDC_EDIT_REPEAT_COUNT, strData);
				}
				else
				{
					PrintLog(_T("숫자를 다시 입력하세요!"),TRUE);
				}
			}
			else
			if (pWnd == GetDlgItem(IDC_EDIT_LEFTUP_REPEAT_COUNT))
			{
				pWnd->GetWindowText(strData);
				if (IsNumberString(strData))                    // 숫자일때만 데이터를 업데이트한다.
				{
					m_pStatus->m_nLeftUpRepeatCount = GETINT(strData);
					SetDlgItemText(IDC_EDIT_LEFTUP_REPEAT_COUNT, strData);
				}
				else
				{
					PrintLog(_T("숫자를 다시 입력하세요!"), TRUE);
				}
			}

			else
			if (pWnd == GetDlgItem(IDC_EDIT_POS_X_OFFSET))
			{
				pWnd->GetWindowText(strData);
				if (IsNumberString(strData))                    // 숫자일때만 데이터를 업데이트한다.
				{
					m_pStatus->m_nPosOffsetX = GETINT(strData);
					SetDlgItemText(IDC_EDIT_POS_X_OFFSET, strData);
				}
				else
				{
					PrintLog(_T("숫자를 다시 입력하세요!"), TRUE);
				}
			}
			else
			if (pWnd == GetDlgItem(IDC_EDIT_POS_Y_OFFSET))
			{
				pWnd->GetWindowText(strData);
				if (IsNumberString(strData))                    // 숫자일때만 데이터를 업데이트한다.
				{
					m_pStatus->m_nPosOffsetY = GETINT(strData);
					SetDlgItemText(IDC_EDIT_POS_Y_OFFSET, strData);
				}
				else
				{
					PrintLog(_T("숫자를 다시 입력하세요!"), TRUE);
				}
			}
			else
			if (pWnd->GetParent()->GetParent() == GetDlgItem(IDC_GRID_ALIASDATA))
			{
				GetDlgItem(IDC_GRID_ALIASDATA)->SetFocus();
			}
			if (pWnd->GetParent()->GetParent() == GetDlgItem(IDC_GRID_NOTICEDATA))
			{
				GetDlgItem(IDC_GRID_ALIASDATA)->SetFocus();
			}


	//		UpdateData(FALSE);
			return TRUE;
			break;

		case VK_ESCAPE:
//			OnBnClickedButtonClear();
			return TRUE;
			break;

		}
	}

	return CDialog::PreTranslateMessage(pMsg);
}


void CNotice2018Dlg::OnClose()
{
	// TODO: Add your message handler code here and/or call default

	INT nResult = AfxMessageBox(_T("프로그램을 종료하시겠습니까 ?"), MB_YESNO);

	if (nResult == IDNO)
	{
		return;
	}

	PrintLog(_T("프로그램을 종료합니다."));

	OnBnClickedButtonClear();

	CDialogEx::OnClose();
}

void CNotice2018Dlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	if (m_hShadowCompleteEvent)
	{
		CloseHandle(m_hShadowCompleteEvent);
		m_hShadowCompleteEvent = NULL;
	}

	SAFE_DELETE(m_pAliasStringList);
	SAFE_DELETE(m_pLayerAliasStringList);

	theApp.SaveSetting();
}

void CNotice2018Dlg::DrawPreview(CString strFpgFileName)
{
	if (!CFileUtils::ExistFile(strFpgFileName))
	{
		PrintLog(strFpgFileName + CString(" 파일이 존재하지 않습니다."));
		return;
	}
 
 	PrintLog(strFpgFileName + _T(" 템플릿 로드에 성공했습니다."));

	m_PreviewStatic.SetFpgFile(strFpgFileName);
}


void CNotice2018Dlg::SetUpGrids(void)
{
	m_GridNoticeData.AttachGrid(this, IDC_GRID_NOTICEDATA);
	m_GridNoticeData.SetStatus(m_pStatus);
	m_GridNoticeData.SetList(m_pStatus->m_pNoticeDataList);

	m_GridAliasData.SetHDdaVinci(m_pHDdaVinci);
	m_GridAliasData.SetStatus(m_pStatus);
	m_GridAliasData.AttachGrid(this, IDC_GRID_ALIASDATA);
	m_GridAliasData.SetList(m_pStatus->m_pNoticeDataList);
}

void CNotice2018Dlg::OnTimer(UINT_PTR nIDEvent)
{
	CTime time = CTime::GetCurrentTime();

	CString strTime;

	switch (nIDEvent)
	{

	case ID_TIMER_TIME:
		WriteStatusBar_Time();
		break;

	case ID_TIMER_ONAIR_ELAPSED:
		{
			CTimeSpan ts = CTime::GetCurrentTime() - m_tOnAirStart;
			long lTotalSec = (long)ts.GetTotalSeconds();
			long h = lTotalSec / 3600;
			long m = (lTotalSec % 3600) / 60;
			long s = lTotalSec % 60;
			CString strElapsed;
			strElapsed.Format(_T("%02ld:%02ld:%02ld"), h, m, s);
			m_statusBar.SetPaneText(ID_INDICATOR_ONAIR_ELAPSED - ID_INDICATOR_FILENAME, strElapsed);
			SetDlgItemText(IDC_STATIC_CSS_MARK, _T("CCS 교체 가능  ") + strElapsed);
		}
		break;

	case ID_TIMER_NOTICE_UPDATE:
		m_GridNoticeData.UpdateRowData(m_nRowBuffer, FALSE);
		KillTimer(ID_TIMER_NOTICE_UPDATE);
		break;

	case ID_TIMER_AUTO_DISPLAY_NOTICE:

		KillTimer(ID_TIMER_AUTO_DISPLAY_NOTICE);
		if ( !m_pStatus->GetDispState(DISP_NOTICE) )
		{
			OnBnClickedCheckDispNotice();
		}
		break;

	case ID_TIMER_START_DISPLAY_NOTICE:
		KillTimer(ID_TIMER_START_DISPLAY_NOTICE);
		SetTimer(ID_TIMER_DISPLAY_NOTICE,100,NULL);
		m_pStatus->m_nDisplayRow = 0;
		m_nCurCounter = 1;	
		break;

	case ID_TIMER_DISPLAY_NOTICE:
		
		DispNoticeTimer();
		
		break;

	case ID_TIMER_DISPLAY_LEFTUPLOGO:

		if (m_pHDdaVinci->IsTransmitting(LEFTUPSIDE_PAGE_NUMBER)) break;

		if (m_nLeftUpCurCounter < m_pStatus->m_nLeftUpRepeatCount)
		{
			m_nLeftUpCurCounter++;
			DispLeftUpLogo();
			SetDlgItemText(IDC_STATIC_LEFTUP_ITERATION, GETSTR(m_nLeftUpCurCounter));
		}
		else
		{
			KillTimer(ID_TIMER_DISPLAY_LEFTUPLOGO);
		}
		  
		break;

	case ID_TIMER_DISPLAY_AGE:
		if (m_pStatus->GetDispState(DISP_AGE))
		{
			DispAgeTimer();
		}
		else
		{
			KillTimer(ID_TIMER_DISPLAY_AGE);
		}
		break;

	case ID_TIMER_DISPLAY_KBS_LOGO:
		if (m_pStatus->GetDispState(DISP_KBS_LOGO))
		{
			if (!m_pHDdaVinci->IsTransmitting(KBS_LOGO_PAGE_NUMBER))
			{
				DispKBSLogo();
			}
			
		}
		else
		{
			m_pHDdaVinci->TakeOut(KBS_LOGO_PAGE_NUMBER);
			KillTimer(ID_TIMER_DISPLAY_KBS_LOGO);
		}
		break;


	default:
		break;
	}


	CDialogEx::OnTimer(nIDEvent);
}

BOOL CNotice2018Dlg::UpdateData(BOOL bSavAndValidate)
{
	BOOL bResult = CDialog::UpdateData(bSavAndValidate);

	if (!bSavAndValidate)
	{
		m_pStatus->GetDispState(DISP_NOTICE) ? m_btnDispNotice.SetColor(m_SelectButtonColor) : m_btnDispNotice.SetColor(m_UnSelectButtonColor);//버튼 색 조절
		m_pStatus->GetDispState(DISP_AGE) ? m_btnDispAge.SetColor(m_SelectButtonColor) : m_btnDispAge.SetColor(m_UnSelectButtonColor);//버튼 색 조절
		m_pStatus->GetDispState(DISP_LEFTUPSIDE) ? m_btnDispLeftUp.SetColor(m_SelectButtonColor) : m_btnDispLeftUp.SetColor(m_UnSelectButtonColor);//버튼 색 조절
		m_pStatus->GetDispState(DISP_KBS_LOGO) ? m_btnDispKBSLogo.SetColor(m_SelectButtonColor) : m_btnDispKBSLogo.SetColor(m_UnSelectButtonColor);//버튼 색 조절
		m_pStatus->m_bUseOffset ? m_btnUseOffset.SetColor(m_SelectButtonColor) : m_btnUseOffset.SetColor(_COLOR_DEFAULT_);
		m_btnApply.SetColor(_COLOR_YELLOW_);//버튼 색 조절

		for (int i = 0; i < _MAX_RECENT_FILES_NUM_; i++)
		{
			if (m_pStatus->m_strRecentFileName[i] == m_strNoticeFileName && m_strNoticeFileName != BLANK_STRING)
			{
				m_btnRecentFiles[i].SetColor(m_SelectButtonColor);
			}
			else
			{
				m_btnRecentFiles[i].SetColor(_COLOR_DEFAULT_);
			}

			m_btnRecentFiles[i].EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));
		}


		GetDlgItem(IDC_EDIT_REPEAT_COUNT)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));
		GetDlgItem(IDC_BUTTON_COUNTUP)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));
		GetDlgItem(IDC_BUTTON_COUNTDOWN)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));
		GetDlgItem(IDC_BUTTON_APPLY)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));
		GetDlgItem(IDC_BUTTON_FIX)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));
		GetDlgItem(IDC_BUTTON_UP)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));
		GetDlgItem(IDC_BUTTON_DOWN)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));
		GetDlgItem(IDC_CHECK_USE_OFFSET)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));
		GetDlgItem(IDC_GRID_ALIASDATA)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));
		GetDlgItem(IDC_GRID_NOTICEDATA)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));

		GetDlgItem(IDC_COMBO_TEMPLATE)->EnableWindow(!m_pStatus->GetDispState(DISP_NOTICE));

		GetDlgItem(IDC_RADIO_AGE_ALL)->EnableWindow(!m_pStatus->GetDispState(DISP_AGE));
		GetDlgItem(IDC_RADIO_AGE_7)->EnableWindow(!m_pStatus->GetDispState(DISP_AGE));
		GetDlgItem(IDC_RADIO_AGE_12)->EnableWindow(!m_pStatus->GetDispState(DISP_AGE));
		GetDlgItem(IDC_RADIO_AGE_15)->EnableWindow(!m_pStatus->GetDispState(DISP_AGE));
		GetDlgItem(IDC_RADIO_AGE_19)->EnableWindow(!m_pStatus->GetDispState(DISP_AGE));
		GetDlgItem(IDC_CHECK_AUTO_DISPLAY)->EnableWindow(!m_pStatus->GetDispState(DISP_AGE));
 
		if (m_pStatus->GetDispState(DISP_NOTICE) || m_pStatus->GetDispState(DISP_AGE))
		{
			GetDlgItem(IDC_BUTTON_LOAD)->EnableWindow(FALSE);
			GetDlgItem(IDC_BUTTON_LOADRESENT)->EnableWindow(FALSE);
		}
		else
		{
			GetDlgItem(IDC_BUTTON_LOAD)->EnableWindow(TRUE);
			GetDlgItem(IDC_BUTTON_LOADRESENT)->EnableWindow(TRUE);
		}

		GetDlgItem(IDC_COMBO_TEMPLATE2)->EnableWindow(!m_pStatus->GetDispState(DISP_LEFTUPSIDE));

		GetDlgItem(IDC_COMBO_KBS_LOGO_TEMPLATE)->EnableWindow(!m_pStatus->GetDispState(DISP_KBS_LOGO));
		
		
	}
	else
	{

	}

	return bResult;
}

void CNotice2018Dlg::DlgItemSetFont(void)
{
	GetDlgItem(IDC_CHECK_DISP_NOTICE)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_CHECK_DISP_AGE)->SetFont(m_pStatus->m_pFontButtonMedium); 
	GetDlgItem(IDC_CHECK_DISP_LEFTUP)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_CHECK_DISP_KBS_LOGO)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_STATIC_AGE_TIMER)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_STATIC_AGE_TIMER_STOP)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_STATIC_ITERATION)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_STATIC_LEFTUP_ITERATION)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_STATIC_P)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_STATIC_LEFTUP_P)->SetFont(m_pStatus->m_pFontButtonMedium);

	GetDlgItem(IDC_EDIT_REPEAT_COUNT)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_EDIT_LEFTUP_REPEAT_COUNT)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_BUTTON_CLEAR)->SetFont(m_pStatus->m_pFontButtonMedium);
	GetDlgItem(IDC_CHECK_USE_OFFSET)->SetFont(m_pStatus->m_pFontButtonMedium);

	GetDlgItem(IDC_STATIC_CSS_MARK)->SetFont(m_pStatus->m_pFontStaticMedium);

}

LRESULT CNotice2018Dlg::OnHDdaVinciClear(WPARAM wParam, LPARAM lParam)
{
	//OnBnClickedButtonClear();

	return 0;
}

LRESULT CNotice2018Dlg::OnUpdateData(WPARAM wParam, LPARAM lParam)
{

	UpdateData(wParam);

	return 0;
}

LRESULT CNotice2018Dlg::OnAgePlayComplete(WPARAM wParam, LPARAM lParam)
{
	GetDlgItem(IDC_CHECK_DISP_AGE)->EnableWindow(FALSE);

	KillTimer(ID_TIMER_DISPLAY_AGE);
	KillTimer(ID_TIMER_AUTO_DISPLAY_NOTICE);

	m_pStatus->SetDispStateForPage(DISP_AGE, FALSE, AGE_PAGE_NUMBER);
	m_pStatus->m_bAgeStatus = FALSE;

	m_pHDdaVinci->TakeOut(AGE_PAGE_NUMBER);

	while (m_pHDdaVinci->IsTransmitting(AGE_PAGE_NUMBER))
	{
		Sleep(15);
	}

	m_pHDdaVinci->SetPageHandler(this, NULL);
	
	CTime timeAgeStop = CTime::GetCurrentTime();
	SetDlgItemText(IDC_STATIC_AGE_TIMER_STOP, timeAgeStop.Format(_T("%p %I:%M:%S")));
	UpdateData(wParam);
	
	PrintLog(_T("연령고지 아웃"));
	GetDlgItem(IDC_CHECK_DISP_AGE)->EnableWindow(TRUE);

	Sleep(100);


	return 0;
}

LRESULT CNotice2018Dlg::OnNoticeListPlayComplete(WPARAM wParam, LPARAM lParam)
{
	GetDlgItem(IDC_CHECK_DISP_NOTICE)->EnableWindow(FALSE);

	m_nCurCounter = 1;
	m_pHDdaVinci->TakeOut(NORMAL_PAGE_NUMBER);
	m_pStatus->SetDispStateForPage(DISP_NOTICE, FALSE, NORMAL_PAGE_NUMBER);	
	UpdateData(wParam);

	PrintLog(_T("우상단 아웃"));	

//	Sleep(100);


//	m_GridNoticeData.OnLClicked(-1, m_pStatus->m_nDisplayRow, 0, NULL, NULL, FALSE);
//	m_GridAliasData.OnLClicked(-1, 0, 0, NULL, NULL, FALSE);

	m_GridNoticeData.UpdateGridData(FALSE);
	m_GridAliasData.UpdateGridData(FALSE);



	GetDlgItem(IDC_CHECK_DISP_NOTICE)->EnableWindow(TRUE);
														   
	return 0;
}

LRESULT CNotice2018Dlg::OnGridLButtonClicked(WPARAM wParam /*= 0*/, LPARAM lParam /*= 0*/)
{

	DWORD nID = wParam;
	GRID_ARG* pGridArg = reinterpret_cast<GRID_ARG*>(lParam);

	if (pGridArg == nullptr)
		return 0;

	CNoticeData noticeData;
	CString strAlias;

	switch (nID)
	{
	case IDC_GRID_NOTICEDATA:
//		m_pStatus->m_nDisplayRow = pGridArg->nRow;
		m_pStatus->m_pNoticeDataList->SetCurrentDataIndex(pGridArg->nRow);
		m_GridNoticeData.DrawSelection(pGridArg->nRow,-1);
		ReCallAliasGrid(pGridArg->nRow);
		break;
	
	case IDC_GRID_ALIASDATA:

		strAlias = m_GridAliasData.QuickGetText(-1, pGridArg->nRow);

		if (GetKeyState(VK_LMENU) < 0)
		{
			PrintLog(strAlias + _T(" 의 데이터 ") + m_GridAliasData.QuickGetText(0, pGridArg->nRow), TRUE);
		}
		else
		{
			if (m_GridAliasData.IsImageAlias(strAlias))
			{
				LoadImageResource(strAlias);
			}
		}
		break;

	default:
		break;
	}


	return 0;
}
LRESULT CNotice2018Dlg::OnGridEditFinish(WPARAM wParam, LPARAM lParam)
{
	GRID_ARG* pGridArg = reinterpret_cast<GRID_ARG*>(wParam);
	INT* nID = reinterpret_cast<INT*>(lParam);


	switch (*nID)
	{
	case IDC_GRID_NOTICEDATA:

		m_nRowBuffer = pGridArg->nRow;

		SetTimer(ID_TIMER_NOTICE_UPDATE, 10, NULL);
		break;

		case IDC_GRID_ALIASDATA:
			m_GridAliasData.UpdateGridData(TRUE);
		break;

	default:
		break;
	}


	return 0;
}



void CNotice2018Dlg::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{	// storing code
		if (m_pStatus) m_pStatus->Serialize(ar);

		ar << m_nAgeSelect;
		ar << m_bLive;
	}
	else
	{	// loading code
		if (m_pStatus) m_pStatus->Serialize(ar);

		ar >> m_nAgeSelect;
		ar >> m_bLive;
	}
}

BOOL CNotice2018Dlg::Save(CString strFileName)
{
	CFileException fe;
	CFile file;
	if (file.Open(strFileName, CFile::modeCreate | CFile::modeReadWrite | CFile::shareExclusive, &fe))
	{
		CArchive saveArchive(&file, CArchive::store | CArchive::bNoFlushOnDelete);
		TRY
		{
			CWaitCursor wait;
			Serialize(saveArchive);
			saveArchive.Close();
			file.Close();
		}
			CATCH_ALL(e)
		{
			file.Abort();

			do { e->Delete(); } while (0);
			return FALSE;
		}
		END_CATCH_ALL
	}
	else
	{
		return FALSE;
	}

	WriteStatusBar_FileName(strFileName);

	return TRUE;
}


void CNotice2018Dlg::OnBnClickedButtonSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (Save(m_strNoticeFileName))
	{
		return;
	}

#ifndef _WIN64
	CImageImportDlg dlg(FALSE,FALSE,_T("NT3"),m_strNoticeFileName);
#else
	CFileDialog dlg(FALSE, m_strNoticeFileName);
#endif

	dlg.m_pOFN->lpstrDefExt = _T("NT3");
	dlg.m_pOFN->lpstrFilter = _T("Notice3 Files(*.Nt3)\0*.Nt3\0All Files(*.*)\0*.*\0\0");

	if (dlg.DoModal() == IDOK)
	{
		CWaitCursor wait;

		if (!Save(dlg.GetPathName()))
		{
			PrintLog(_T("파일을 저장할 수 없습니다."));
			return;
		}
		m_strNoticeFileName = dlg.GetPathName();

		UpdateRecentFiles();

		SetWindowText(_PROGRAM_TITLE_ + m_strNoticeFileName);
		UpdateData(FALSE);
	}
}


void CNotice2018Dlg::OnBnClickedButtonSaveas()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.


#ifndef _WIN64
	CImageImportDlg dlg(FALSE, FALSE, _T("NT3"), m_strNoticeFileName);
#else
	CFileDialog dlg(FALSE, m_strNoticeFileName);
#endif
	dlg.m_pOFN->lpstrDefExt = _T("NT3");
	dlg.m_pOFN->lpstrFilter = _T("Notice3 Files(*.Nt3)\0*.Nt3\0All Files(*.*)\0*.*\0\0");

	if (dlg.DoModal() == IDOK)
	{
		CWaitCursor wait;

		if (!Save(dlg.GetPathName()))
		{
			PrintLog(_T("파일을 저장할 수 없습니다."));
			return;
		}
		m_strNoticeFileName = dlg.GetPathName();

		UpdateRecentFiles();

		SetWindowText(_PROGRAM_TITLE_ + m_strNoticeFileName);
		UpdateData(FALSE);
	}
}

BOOL CNotice2018Dlg::Load(CString strFileName)
{
	CFileException fe;
	CFile file;
	if (file.Open(strFileName, CFile::modeRead | CFile::shareDenyWrite, &fe))
	{
		CArchive loadArchive(&file, CArchive::load | CArchive::bNoFlushOnDelete);
		TRY
		{
			CWaitCursor wait;
			if (file.GetLength() != 0)
			{
				Serialize(loadArchive);
			}
			loadArchive.Close();
			file.Close();
		}
			CATCH_ALL(e)
		{
			file.Abort();

			TRY
			{
				//	ReportSaveLoadException(strFileName, e,	FALSE, AFX_IDP_FAILED_TO_OPEN_DOC);
			}
			END_TRY

			do { e->Delete(); } while (0);

			return FALSE;
		}
		END_CATCH_ALL
	}
	else
	{
		//	ReportSaveLoadException(strFileName, &fe,FALSE, AFX_IDP_FAILED_TO_OPEN_DOC);

		return FALSE;
	}

	WriteStatusBar_FileName(strFileName);

	return TRUE;
}

BOOL CNotice2018Dlg::IsExistRecentFile(CString strFileName)
{
	BOOL bExist = FALSE;

	for (int i = 0; i < _MAX_RECENT_FILES_NUM_; i++)
	{
		if (m_pStatus->m_strRecentFileName[i] == strFileName)
		{
			bExist = TRUE; 
			break;
		}
	}

	return bExist;
}

void CNotice2018Dlg::UpdateRecentFiles(void)
{
// 	if (IsExistRecentFile(m_strNoticeFileName)) return;
// 
// 	for (int i = _MAX_RECENT_FILES_NUM_-1; i > 0; i--)
// 	{
// 		m_pStatus->m_strRecentFileName[i] = m_pStatus->m_strRecentFileName[i - 1];
// 	}
// 
// 	m_pStatus->m_strRecentFileName[0] = m_strNoticeFileName;

}

void CNotice2018Dlg::OnBnClickedButtonLoad()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

#ifndef _WIN64
	CImageImportDlg dlg(TRUE, FALSE, _T("NT3"), m_strNoticeFileName);
#else
	CFileDialog dlg(TRUE, m_strNoticeFileName);
#endif

	dlg.m_pOFN->lpstrDefExt = _T("NT3");
	dlg.m_pOFN->lpstrFilter = _T("Notice3 Files(*.Nt3)\0*.Nt3\0All Files(*.*)\0*.*\0\0");

	if (dlg.DoModal() == IDOK)
	{
		if (Load(dlg.GetPathName()))
		{
			m_strNoticeFileName = dlg.GetPathName();
		}
	}

	CancelShadowThread();   // 로딩 시 Shadow 취소

	m_GridNoticeData.UpdateGridData(FALSE);
	m_GridAliasData.UpdateGridData(FALSE);

	// 첫 번째 행의 템플릿으로 Preview 갱신
	if (m_pStatus->m_pNoticeDataList->Size() > 0)
		ReCallAliasGrid(0);

	UpdateRecentFiles();
	SetWindowText(_PROGRAM_TITLE_ + m_strNoticeFileName);
	UpdateData(FALSE);
}


void CNotice2018Dlg::OnBnClickedButtonLoadresent()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	Load(m_strTempFileName);
	m_strNoticeFileName = m_strTempFileName;

	CancelShadowThread();   // 로딩 시 Shadow 취소

	m_GridNoticeData.UpdateGridData(FALSE);

	// 첫 번째 행의 템플릿으로 Preview 갱신
	if (m_pStatus->m_pNoticeDataList->Size() > 0)
		ReCallAliasGrid(0);

	UpdateRecentFiles();
	
	SetWindowText(_PROGRAM_TITLE_ + m_strNoticeFileName);
	UpdateData(FALSE);
}


void CNotice2018Dlg::OnCbnSelchangeComboTemplate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strFpgFileName;

	int n = m_pComboTemplate->GetCurSel();

	if (n != CB_ERR)
	{
		m_pComboTemplate->GetLBText(n, strFpgFileName);
		m_pStatus->m_strTemplateFileName = GetMirDir() + strFpgFileName;
	}

	DrawPreview(m_pStatus->m_strTemplateFileName);

	CNoticeData noticeData;

	noticeData.SetValue(NoticeDataField::_TEMPLATE_, m_pStatus->m_strTemplateFileName);

	m_GridAliasData.SetNoticeData(noticeData);
	
	UpdateData(FALSE);
}

void CNotice2018Dlg::OnBnClickedButtonReloadScrollTemplate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_pComboTemplate->ResetContent();

	CFileFind FileFinder;

	// start working for files
	BOOL bWorking = FileFinder.FindFile(GetMirDir() + _T("*.fpg"));

	while (bWorking)
	{
		bWorking = FileFinder.FindNextFile();

		if (!FileFinder.IsDirectory())
		{
			m_pComboTemplate->AddString(CFileUtils::ExtractFileName(FileFinder.GetFilePath()));
		}

	}
	FileFinder.Close();

	PrintLog(_T("템플릿 폴더 로드"));

	UpdateData(FALSE);
}


void CNotice2018Dlg::OnBnClickedButtonApply()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strFpgFileName;

	if (!SearchAndModifyFileName(m_pStatus->m_strTemplateFileName,GetMirDir()))
	{
		PrintLog(m_pStatus->m_strTemplateFileName + _T("파일이 존재하지 않습니다"));
		return;
	}

	CNoticeData noticeData = m_GridAliasData.GetNoticeData();
	noticeData.MakeKeyString();

	if (noticeData.GetValue(NoticeDataField::_TEMPLATE_) != BLANK_STRING)
	{
		int nNumber = m_pStatus->m_pNoticeDataList->Size() + 1;
		CString strNumber = GETSTR(nNumber);

		noticeData.SetValue(NoticeDataField::_TEMPLATE_, m_pStatus->m_strTemplateFileName);
		noticeData.SetValue(NoticeDataField::_NUMBER_, strNumber);
		noticeData.SetValue(NoticeDataField::_ABLE_, TRUE_STRING2);

		noticeData.SetValue(NoticeDataField::_CONTENTS_, noticeData.MakeContentsString());

		m_pStatus->m_pNoticeDataList->AddData(noticeData);

		m_GridNoticeData.GotoRow(nNumber - 1);
//		m_pStatus->m_nFixingNumber = nNumber - 1;
		m_pStatus->m_pNoticeDataList->SetCurrentDataIndex(nNumber - 1);
		m_GridNoticeData.UpdateGridData(FALSE);

		PrintLog(strNumber + _T("번 우상단 리스트 추가"));

		Save(m_strTempFileName);

	}
	else
	{
		PrintLog(_T("템플릿 파일이름 오류"));
	}
}													  


void CNotice2018Dlg::OnBnClickedButtonUp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	INT nRow = m_GridNoticeData.GetCurrentRow();

	if (nRow < 1) return;

	CNoticeData noticeData1;
	CNoticeData noticeData2;

	noticeData1 = m_pStatus->m_pNoticeDataList->GetAt(nRow);
	noticeData2 = m_pStatus->m_pNoticeDataList->GetAt(nRow-1);

	CString Number1 = noticeData1.GetValue(NoticeDataField::_NUMBER_);
	CString Number2 = noticeData2.GetValue(NoticeDataField::_NUMBER_);

	noticeData1.SetValue(NoticeDataField::_NUMBER_, Number2);
	noticeData2.SetValue(NoticeDataField::_NUMBER_, Number1);

	m_pStatus->m_pNoticeDataList->UpdateData(noticeData1);
	m_pStatus->m_pNoticeDataList->UpdateData(noticeData2);

	m_pStatus->m_pNoticeDataList->MoveUp(nRow);
	m_GridNoticeData.GotoRow(nRow - 1);
	m_pStatus->m_pNoticeDataList->SetCurrentDataIndex(nRow - 1);
	m_GridNoticeData.UpdateGridData(FALSE);

	PrintLog(Number1 + _T("번 리스트 UP"));

	Save(m_strTempFileName);
}


void CNotice2018Dlg::OnBnClickedButtonDown()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	INT nRow = m_GridNoticeData.GetCurrentRow();

	if (nRow > m_pStatus->m_pNoticeDataList->Size() - 2) return;

	CNoticeData noticeData1;
	CNoticeData noticeData2;

	noticeData1 = m_pStatus->m_pNoticeDataList->GetAt(nRow);
	noticeData2 = m_pStatus->m_pNoticeDataList->GetAt(nRow + 1);

	CString Number1 = noticeData1.GetValue(NoticeDataField::_NUMBER_);
	CString Number2 = noticeData2.GetValue(NoticeDataField::_NUMBER_);

	noticeData1.SetValue(NoticeDataField::_NUMBER_, Number2);
	noticeData2.SetValue(NoticeDataField::_NUMBER_, Number1);

	m_pStatus->m_pNoticeDataList->UpdateData(noticeData1);
	m_pStatus->m_pNoticeDataList->UpdateData(noticeData2);

	m_pStatus->m_pNoticeDataList->MoveDown(m_GridNoticeData.GetCurrentRow());

	m_GridNoticeData.GotoRow(m_GridNoticeData.GetCurrentRow() + 1);
	m_pStatus->m_pNoticeDataList->SetCurrentDataIndex(nRow + 1);
	m_GridNoticeData.UpdateGridData(FALSE);

	PrintLog(Number1 + _T("번 리스트 DOWN"));

	Save(m_strTempFileName);
}

static bool IsCCSAlias(const CString& strAlias, CString& outSuffix)
{
	for (int i = _CCSA_; i <= _CCSJ_; i++)
	{
		if (strAlias.CompareNoCase(NoticeDataFieldName[i]) == 0)
		{
			outSuffix = strAlias.Right(1); // "CCS_A" -> "A"
			return true;
		}
	}
	return false;
}

bool CNotice2018Dlg::DispNotice_New(int nRow)
{
#ifdef _MEASURE_TIME_
	ULONGLONG tickStart = GetTickCount64();
#endif

	// 송출 시작 행 즉시 하이라이트
	m_GridNoticeData.OnLClicked(0, nRow, 1, NULL, NULL, FALSE);

	CCGXObject* pObject = NULL;

	CPXFilePath cpxPath;
	CNoticeData noticeData = m_pStatus->m_pNoticeDataList->GetAt(nRow);
	CString strFpgFileName;
	CString strObjectFileName;

	//if (noticeData.GetValue(NoticeDataField::_ABLE_).CompareNoCase(TRUE_STRING2) != 0)   // 송출가능한 번호만 넘어 오므로 불필요
	//{
	//	PrintLog(GETSTR(nRow + 1) + _T("번 리스트는 사용 상태가 아니므로 송출하지 않습니다"));
	//	return false;
	//}

	CString strTemplateFileName = noticeData.GetValue(NoticeDataField::_TEMPLATE_);

	if (!SearchAndModifyFileName(strTemplateFileName,GetMirDir()))
	{
		PrintLog(GETSTR(nRow + 1) + _T("번 리스트 fpg 파일이 존재하지 않습니다."));
		return false;
	}

//	m_pHDdaVinci->TakeOut(NORMAL_PAGE_NUMBER);	   // 핸들러 시계와 겹치지 않게 빼줘야 된다. 2020년 8월 26일 김호기

	while (m_pHDdaVinci->IsTransmitting(NORMAL_PAGE_NUMBER))  // TakeOut 이 완료되도록 기다린다. 이것 안하면 프로그램 다운현상 발생
	{
		Sleep(10);
	}

	// ── [Double Buffering] Shadow Clone 경로 ────────────────────────────────────
	bool bShadowUsed = FALSE;
	if (m_bShadowReady && m_nShadowPreparedRow == nRow)
	{
		// Shadow CCS 아직 진행 중이면 완료 대기 (이미 끝났으면 즉시 반환)
		if (m_bShadowCSSInProgress)
			WaitForSingleObject(m_hShadowCompleteEvent, 30000);

		// page5 → page0 Clone (메모리 복사, 빠름)
		m_pHDdaVinci->Clone(m_pHDdaVinci->GetScene(NOTICE_SHADOW_PAGE_NUMBER), 1, NORMAL_PAGE_NUMBER);

		// Clone 후 page0에서 Age 오브젝트 위치 읽기
		CCGXObject* pAgeObjClone = m_pHDdaVinci->GetCGXObject(_AGE_ALIAS_, NORMAL_PAGE_NUMBER);
		if (pAgeObjClone != NULL)
			pAgeObjClone->GetPosition(&m_nAgePosX, &m_nAgePosY);
		else
		{
			m_nAgePosX = m_nDefaultAgePosX;
			m_nAgePosY = m_nDefaultAgePosY;
		}

		if (m_pStatus->m_bUseOffset)
			m_pHDdaVinci->MoveOffsetObject(m_pStatus->m_nPosOffsetX, m_pStatus->m_nPosOffsetY, NORMAL_PAGE_NUMBER);

		m_bShadowReady = FALSE;
		m_nShadowPreparedRow = -1;
		bShadowUsed = TRUE;
		PrintLog(_T("[DB] Clone 송출 행 ") + GETSTR(nRow + 1));
	}
	// ────────────────────────────────────────────────────────────────────────────

	if (!bShadowUsed)
	{
//	PrintLog(GETSTR(nRow) + _T("번째 Display Notice 시작!!!!!!!!!!!!!!!!!!!!!!!!!!!!"));

	m_pHDdaVinci->Open(strTemplateFileName, 1, NORMAL_PAGE_NUMBER);

	m_pHDdaVinci->GetAlias(m_pAliasStringList, NORMAL_PAGE_NUMBER);
	m_pHDdaVinci->GetLayerAlias(m_pLayerAliasStringList, NORMAL_PAGE_NUMBER);

	// 레이어 alias가 기본 이름 "CCGLayer"인 경우 고유 이름으로 변경 (CCGLayer1, CCGLayer2, ...)
	// GetObjectParentLayerAlias가 올바른 레이어를 찾을 수 있도록 하기 위함
	{
		// 현재 리스트에 존재하는 alias를 Set으로 수집 (중복 번호 방지용)
		std::set<CString> existingAliases;
		for (POSITION pos = m_pLayerAliasStringList->GetHeadPosition(); pos != NULL;)
		{
			CString strAlias = m_pLayerAliasStringList->GetNext(pos);
			existingAliases.insert(strAlias);
		}

		// "CCGLayer"인 레이어에 중복되지 않는 번호 할당
		int nLayerIdx = 1;
		for (POSITION pos = m_pLayerAliasStringList->GetHeadPosition(); pos != NULL;)
		{
			CString& strLayerAlias = m_pLayerAliasStringList->GetNext(pos);
			if (strLayerAlias.CompareNoCase(_T("CCGLayer")) == 0)
			{
				// 이미 존재하는 alias와 충돌하지 않는 번호를 찾음
				CString strNewAlias;
				do
				{
					strNewAlias.Format(_T("CCGLayer%d"), nLayerIdx++);
				} while (existingAliases.find(strNewAlias) != existingAliases.end());

				CCGXLayer* pLayer = m_pHDdaVinci->GetCGXLayer(strLayerAlias, NORMAL_PAGE_NUMBER);
				if (pLayer)
				{
					m_pHDdaVinci->SetLayerAlias(pLayer->m_pAgent, strNewAlias, NORMAL_PAGE_NUMBER);
					existingAliases.insert(strNewAlias);  // 새 이름을 사용 중으로 등록
					strLayerAlias = strNewAlias;           // 리스트 항목도 업데이트
				}
			}
		}
	}

	CCGXObject* pAgeObject = m_pHDdaVinci->GetCGXObject(_AGE_ALIAS_, NORMAL_PAGE_NUMBER);

	if (pAgeObject != NULL)		// 연령 고지 위치를 항상 구해야한다.
	{
		pAgeObject->GetPosition(&m_nAgePosX, &m_nAgePosY);

		pAgeObject->SetShow(false);     // 템플릿에 있는 연령고지는 무조건 숨기고 연령.fpg에 있는 연령을 위치를 변화시켜 송출하는 개념으로 바꾸었음
	}
	else
	{
		m_nAgePosX = m_nDefaultAgePosX;
		m_nAgePosY = m_nDefaultAgePosY;
		PrintLog(_T("연령 Alias가 없습니다. 연령 Alias를 추가해 주세요"));
	}

	for (POSITION pos = m_pLayerAliasStringList->GetHeadPosition(); pos != NULL;)
	{
		CString strLayerAlias = m_pLayerAliasStringList->GetAt(pos);

		bool bNotMask = (strLayerAlias.Find(_T("MaskLayer")) == -1);

		CCGXLayer* pLayer = m_pHDdaVinci->GetCGXLayer(strLayerAlias, NORMAL_PAGE_NUMBER);

		pLayer->SetShow(bNotMask);

		m_pLayerAliasStringList->GetNext(pos);
	}

	for (POSITION pos = m_pAliasStringList->GetHeadPosition(); pos != NULL;)
	{
		CString strAlias = m_pAliasStringList->GetAt(pos);

		if(CNoticeData::IsNoticeAlias(strAlias))
		{
			CCGXObject* pCGXObject = m_pHDdaVinci->GetCGXObject(strAlias, NORMAL_PAGE_NUMBER);

			if (pCGXObject->GetType() != CG_CMD_OBJECT_TEXT)
			{
				strObjectFileName = noticeData.GetValue(strAlias);			

				if (!CFileUtils::ExistFile(strObjectFileName))
				{
					if (SearchAndModifyFileName(strObjectFileName, GetImageDir()))
					{
						noticeData.SetValue(strAlias, strObjectFileName);
					}
				}
			}

			if (pCGXObject->GetType() == CG_CMD_OBJECT_ANIMATION)  // 에니메이션은 핏팅 함
			{
				CString strCCSSuffix;
				if (IsCCSAlias(strAlias, strCCSSuffix))
				{
					// CCS는 아래 Pass 2에서 이펙트 조정과 함께 처리
				}
				else
				{
					pCGXObject->Replace(noticeData.GetValue(strAlias), 1);
				}
			}
			else
			{
				pCGXObject->Replace(noticeData.GetValue(strAlias), 1);
			}
		}

		m_pAliasStringList->GetNext(pos);
	}

	// CCS 타입별 처리 분기 (일반 Pass 2 또는 전용 함수 호출)
	{
		CString strSuffix = GetTemplateCCSSuffix(strTemplateFileName);

		if (strSuffix == _T("CCS1"))
			DispNotice_CCS1(noticeData);
		else if (strSuffix == _T("CCS2"))
			DispNotice_CCS2(noticeData);
		else if (strSuffix == _T("CCS3"))
		{
			DispNotice_CCS3(noticeData);

			{
				CString strFpgName = CFileUtils::ExtractFileName(strTemplateFileName);
				auto LogPos = [&](const CString& strObjAlias)
				{
					int posX = 0, posY = 0;
					CCGXObject* pObj = m_pHDdaVinci->GetCGXObject(strObjAlias, NORMAL_PAGE_NUMBER);
					if (pObj) pObj->GetPosition(&posX, &posY);
					CString s;
					s.Format(_T("[CCS3_POS] FPG=%s  Obj=%-10s  X=%d  Y=%d"),
						(LPCTSTR)strFpgName, (LPCTSTR)strObjAlias, posX, posY);
					PrintLog(s);
				};
				//LogPos(_T("이미지A"));
				LogPos(_T("시간정보"));
			}
		}
		else if (strSuffix == _T("CCS4"))
		{
			DispNotice_CCS4(noticeData);

			{
				CString strFpgName = CFileUtils::ExtractFileName(strTemplateFileName);
				auto LogPos = [&](const CString& strObjAlias)
				{
					int posX = 0, posY = 0;
					CCGXObject* pObj = m_pHDdaVinci->GetCGXObject(strObjAlias, NORMAL_PAGE_NUMBER);
					if (pObj) pObj->GetPosition(&posX, &posY);
					CString s;
					s.Format(_T("[CCS4_POS] FPG=%s  Obj=%-12s  X=%d  Y=%d"),
						(LPCTSTR)strFpgName, (LPCTSTR)strObjAlias, posX, posY);
					PrintLog(s);
				};
				//LogPos(_T("이미지A"));
				LogPos(_T("시간정보1"));
			}
		}
		else if (strSuffix == _T("CCS5"))
		{
			DispNotice_CCS5(noticeData);
		}
		else
			DispNotice_CCSGeneric(noticeData, NORMAL_PAGE_NUMBER);
	}

	if (m_pStatus->m_bUseOffset)
	{
		m_pHDdaVinci->MoveOffsetObject(m_pStatus->m_nPosOffsetX, m_pStatus->m_nPosOffsetY, NORMAL_PAGE_NUMBER);
	}

	} // end if (!bShadowUsed)

	m_pHDdaVinci->TakeInEx(NORMAL_PAGE_NUMBER);

	#ifdef _MEASURE_TIME_
		ULONGLONG tickTakeIn = GetTickCount64();
	#endif

	#ifdef  _THREAD_PRINT_LOG_
	PrintLog(_T("반복상태 : ") + GETSTR(m_nCurCounter) + _T(" 회, ") + GETSTR(nRow + 1) + _T("번 리스트 송출"));
#endif

	#ifdef _MEASURE_TIME_
	CString strFpgName = CFileUtils::ExtractFileName(strTemplateFileName);
	CString strTimeLog;
	strTimeLog.Format(_T("[송출시간] %s  준비: %d ms  (TakeInEx 이후는 비동기)"),
		strFpgName,
		(int)(tickTakeIn - tickStart));
	PrintLog(strTimeLog);
#endif

	return true;
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS 타입 접미사 추출 : 파일명(확장자 제외) 끝의 "_CCS1" 형태에서 "CCS1" 반환
// 해당 없으면 빈 문자열 반환
// ──────────────────────────────────────────────────────────────────────────────
CString CNotice2018Dlg::GetTemplateCCSSuffix(const CString& strTemplateFileName)
{
	CString strBase = strTemplateFileName;
	int nDot = strBase.ReverseFind(_T('.'));
	if (nDot >= 0)
		strBase = strBase.Left(nDot);

	int nUnder = strBase.ReverseFind(_T('_'));
	if (nUnder < 0)
		return _T("");

	CString strSuffix = strBase.Mid(nUnder + 1);
	if (strSuffix.Left(3).CompareNoCase(_T("CCS")) == 0)
		return strSuffix;   // "CCS1", "CCS2", "CCS3" 등

	return _T("");
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS1 전용 처리 : CCS_A / CCS_B Replace + 타임라인 이펙트 조정
// ──────────────────────────────────────────────────────────────────────────────
// ──────────────────────────────────────────────────────────────────────────────
// [BACKUP] DispNotice_CCS1 리팩토링 전 원본 (2025 백업)
// A블록과 B블록이 동일한 로직을 각각 인라인으로 처리하던 코드
// 아래 DispNotice_CCS1_Single 헬퍼 함수로 통합됨
// ──────────────────────────────────────────────────────────────────────────────

void CNotice2018Dlg::DispNotice_CCS1(CNoticeData& noticeData, int nPage)
{
	DispNotice_CCS1_Single(
		NoticeDataFieldName[_CCSA_],
		_T("CCS_A_TR"),
		_T("Layer_Effect_Image_A"),
		_T("Layer_Effect_Time_A"),
		noticeData, nPage);

	DispNotice_CCS1_Single(
		NoticeDataFieldName[_CCSB_],
		_T("CCS_B_TR"),
		_T("Layer_Effect_Image_B"),
		_T("Layer_Effect_Time_B"),
		noticeData, nPage);
}

void CNotice2018Dlg::DispNotice_CCS1_Single(
	const CString& strCCSAlias,
	const CString& strTRAlias,
	const CString& strImgEffAlias,
	const CString& strTimeEffAlias,
	CNoticeData& noticeData, int nPage)
{
#ifdef _DEBUG_CCS_EFFECT_
	auto LogEffect = [&](const CString& label, CCGXEffect* pEff)
	{
		if (!pEff) { PrintLog(_T("[CCS_EFF] ") + label + _T(" : nullptr")); return; }
		CString s;
		s.Format(_T("[CCS_EFF] %-30s  Begin=%d  End=%d  Frames=%d"),
			(LPCTSTR)label,
			pEff->GetBeginFrame(),
			pEff->GetEndFrame(),
			pEff->GetFrames());
		PrintLog(s);
	};
#endif

	CString strCCSData = noticeData.GetValue(strCCSAlias);
	if (strCCSData.IsEmpty()) return;

	CCGXObject* pCCS = m_pHDdaVinci->GetCGXObject(strCCSAlias, nPage);
	if (!pCCS) return;

	int oldLen = pCCS->GetCCSLength();
	pCCS->Replace(strCCSData, 0);
	int newLen = pCCS->GetCCSLength();
	int delta  = newLen - oldLen;

#ifdef _DEBUG_CCS_EFFECT_
	CString strLen;
	strLen.Format(_T("[CCS_EFF] %s  oldLen=%d  newLen=%d  delta=%d"), (LPCTSTR)strCCSAlias, oldLen, newLen, delta);
	PrintLog(strLen);
#endif

	// ── CCS 레이어 이펙트 Resize ─────────────────────────────────────────────
	CString strLayer = m_pHDdaVinci->GetObjectParentLayerAlias(strCCSAlias, nPage);
	CCGXEffect* pLayerEff = m_pHDdaVinci->GetLayerOwnEffect(strLayer, nPage);

#ifdef _DEBUG_CCS_EFFECT_
	PrintLog(_T("[CCS_EFF] --- ") + strCCSAlias + _T(" LayerEff BEFORE Resize ---")); LogEffect(strCCSAlias + _T("_LayerEff"), pLayerEff);
#endif
	int oldEnd = pLayerEff ? pLayerEff->GetEndFrame() : 0;
	if (pLayerEff && delta != 0) pLayerEff->Resize(pLayerEff->GetFrames() + delta);
	int newEnd = pLayerEff ? pLayerEff->GetEndFrame() : 0;
#ifdef _DEBUG_CCS_EFFECT_
	PrintLog(_T("[CCS_EFF] --- ") + strCCSAlias + _T(" LayerEff AFTER  Resize ---")); LogEffect(strCCSAlias + _T("_LayerEff"), pLayerEff);
#endif

	// ── TR 오버랩 보정 (EndFrame이 바뀐 경우에만) ────────────────────────────
	if (newEnd != oldEnd)
	{
		CString strLayerTR = m_pHDdaVinci->GetObjectParentLayerAlias(strTRAlias, nPage);
		CCGXEffect* pLayerEffTR = m_pHDdaVinci->GetLayerOwnEffect(strLayerTR, nPage);
#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS_EFF] --- ") + strTRAlias + _T(" LayerEff BEFORE Move ---")); LogEffect(strTRAlias + _T("_LayerEff"), pLayerEffTR);
#endif
		if (pLayerEffTR)
		{
			int overlap = oldEnd - pLayerEffTR->GetBeginFrame();
			pLayerEffTR->MoveTo(newEnd - overlap);
		}
#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS_EFF] --- ") + strTRAlias + _T(" LayerEff AFTER  Move ---")); LogEffect(strTRAlias + _T("_LayerEff"), pLayerEffTR);
#endif
	}

	// ── Img / Time 이동 (텍스트 길이가 바뀐 경우에만) ────────────────────────
	if (delta != 0)
	{
		CCGXEffect* pLayerEffImg = m_pHDdaVinci->GetCGXEffect(strImgEffAlias, nPage);
		CCGXEffect* pTimeEff     = m_pHDdaVinci->GetCGXEffect(strTimeEffAlias, nPage);


		if (pLayerEffImg)
		{
			int imgOldEnd   = pLayerEffImg->GetEndFrame();
			int imgNewBegin = pLayerEffImg->GetBeginFrame() + delta;
			int imgNewSize  = imgOldEnd - imgNewBegin + 1;
			if (imgNewSize >= 1)
			{
				pLayerEffImg->MoveTo(imgNewBegin);
				pLayerEffImg->Resize(imgNewSize);
			}
			else
			{
				// CCS가 너무 길어 EndFrame 초과 → Begin/End 모두 delta만큼 이동
				pLayerEffImg->Move(delta);
			}
		}
#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS_EFF] --- ") + strImgEffAlias + _T(" AFTER  MoveTo+Resize ---")); LogEffect(strImgEffAlias, pLayerEffImg);
		PrintLog(_T("[CCS_EFF] --- ") + strTimeEffAlias + _T(" BEFORE Move ---")); LogEffect(strTimeEffAlias, pTimeEff);
#endif
		if (pTimeEff) pTimeEff->Move(delta);
	}
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS2 전용 처리 :
//   - CCSA → 시간정보1 레이어와 연동
//   - CCSB → 시간정보2 레이어와 연동
//   CCS1과의 차이 : 시간정보가 단일 이펙트가 아닌 독립 레이어(시간정보1/시간정보2)로
//   분리되어 있으므로 GetLayerOwnEffect() 로 시간정보 이펙트를 취득한다.
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::DispNotice_CCS2(CNoticeData& noticeData, int nPage)
{
	DispNotice_CCS2_Single(
		NoticeDataFieldName[_CCSA_],
		_T("CCS_A_TR"),
		_T("Layer_Effect_Image_A"),
		_T("Layer_Effect_Time_A"),
		noticeData);

	DispNotice_CCS2_Single(
		NoticeDataFieldName[_CCSB_],
		_T("CCS_B_TR"),
		_T("Layer_Effect_Image_B"),
		_T("Layer_Effect_Time_B"),
		noticeData);
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS2 단위 처리 헬퍼
//
// CCS1_Single / CCS3_Single 과 동일한 방식:
//   Image_A  : MoveTo(begin+delta) + Resize → BeginFrame 기준 이동, EndFrame 고정
//   TR       : MoveTo(newEnd-overlap)        → CCS EndFrame 변화에 따른 오버랩 보정
//   Time     : Move(delta)                   → Image_A.Begin 기준 상대 타이밍 유지
//
// 파라미터:
//   strCCSAlias         - CCS 오브젝트 알리아스         (예: "CCS_A")
//   strTRAlias          - TR 오버랩 오브젝트 알리아스    (예: "CCS_A_TR")
//   strImgEffAlias      - 이미지 레이어 이펙트 알리아스  (예: "Layer_Effect_Image_A")
//   strTimeLineEffAlias - 시간정보 레이어 이펙트 알리아스 (예: "Layer_Effect_Time_A" / "Layer_Effect_Time_B")
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::DispNotice_CCS2_Single(
	const CString& strCCSAlias,
	const CString& strTRAlias,
	const CString& strImgEffAlias,
	const CString& strTimeLineEffAlias,
	CNoticeData& noticeData, int nPage)
{
#ifdef _DEBUG_CCS_EFFECT_
	auto LogEffect = [&](const CString& label, CCGXEffect* pEff)
	{
		if (!pEff) { PrintLog(_T("[CCS2_EFF] ") + label + _T(" : nullptr")); return; }
		CString s;
		s.Format(_T("[CCS2_EFF] %-30s  Begin=%d  End=%d  Frames=%d"),
			(LPCTSTR)label,
			pEff->GetBeginFrame(),
			pEff->GetEndFrame(),
			pEff->GetFrames());
		PrintLog(s);
	};
#endif

	CString strCCSData = noticeData.GetValue(strCCSAlias);
	if (strCCSData.IsEmpty()) return;

	CCGXObject* pCCS = m_pHDdaVinci->GetCGXObject(strCCSAlias, nPage);
	if (!pCCS) return;

	int oldLen = pCCS->GetCCSLength();
	pCCS->Replace(strCCSData, 0);
	int newLen = pCCS->GetCCSLength();
	int delta  = newLen - oldLen;

#ifdef _DEBUG_CCS_EFFECT_
	CString strLen;
	strLen.Format(_T("[CCS2_EFF] %s  oldLen=%d  newLen=%d  delta=%d"), (LPCTSTR)strCCSAlias, oldLen, newLen, delta);
	PrintLog(strLen);
#endif

	// ── CCS 레이어 이펙트 Resize ─────────────────────────────────────────────
	CString strLayer = m_pHDdaVinci->GetObjectParentLayerAlias(strCCSAlias, nPage);
	CCGXEffect* pLayerEff = m_pHDdaVinci->GetLayerOwnEffect(strLayer, nPage);

#ifdef _DEBUG_CCS_EFFECT_
	PrintLog(_T("[CCS2_EFF] --- ") + strCCSAlias + _T(" LayerEff BEFORE Resize ---")); LogEffect(strCCSAlias + _T("_LayerEff"), pLayerEff);
#endif
	int oldEnd = pLayerEff ? pLayerEff->GetEndFrame() : 0;
	if (pLayerEff && delta != 0) pLayerEff->Resize(pLayerEff->GetFrames() + delta);
	int newEnd = pLayerEff ? pLayerEff->GetEndFrame() : 0;
#ifdef _DEBUG_CCS_EFFECT_
	PrintLog(_T("[CCS2_EFF] --- ") + strCCSAlias + _T(" LayerEff AFTER  Resize ---")); LogEffect(strCCSAlias + _T("_LayerEff"), pLayerEff);
#endif

	// ── TR 오버랩 보정 (EndFrame이 바뀐 경우에만) ────────────────────────────
	if (newEnd != oldEnd)
	{
		CString strLayerTR = m_pHDdaVinci->GetObjectParentLayerAlias(strTRAlias, nPage);
		CCGXEffect* pLayerEffTR = m_pHDdaVinci->GetLayerOwnEffect(strLayerTR, nPage);
#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS2_EFF] --- ") + strTRAlias + _T(" LayerEff BEFORE Move ---")); LogEffect(strTRAlias + _T("_LayerEff"), pLayerEffTR);
#endif
		if (pLayerEffTR)
		{
			int overlap = oldEnd - pLayerEffTR->GetBeginFrame();
			pLayerEffTR->MoveTo(newEnd - overlap);
		}
#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS2_EFF] --- ") + strTRAlias + _T(" LayerEff AFTER  Move ---")); LogEffect(strTRAlias + _T("_LayerEff"), pLayerEffTR);
#endif
	}

	// ── Img / Time 이동 (텍스트 길이가 바뀐 경우에만) ────────────────────────
	if (delta != 0)
	{
		CCGXEffect* pLayerEffImg = m_pHDdaVinci->GetCGXEffect(strImgEffAlias, nPage);
		CCGXEffect* pTimeLineEff = m_pHDdaVinci->GetCGXEffect(strTimeLineEffAlias, nPage);


		if (pLayerEffImg)
		{
			int imgOldEnd   = pLayerEffImg->GetEndFrame();
			int imgNewBegin = pLayerEffImg->GetBeginFrame() + delta;
			int imgNewSize  = imgOldEnd - imgNewBegin + 1;
			if (imgNewSize >= 1)
			{
				pLayerEffImg->MoveTo(imgNewBegin);
				pLayerEffImg->Resize(imgNewSize);
			}
			else
			{
				// CCS가 너무 길어 EndFrame 초과 → Begin/End 모두 delta만큼 이동
				pLayerEffImg->Move(delta);
			}
		}
#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS2_EFF] --- ") + strImgEffAlias + _T(" AFTER  MoveTo+Resize ---")); LogEffect(strImgEffAlias, pLayerEffImg);
		PrintLog(_T("[CCS2_EFF] --- ") + strTimeLineEffAlias + _T(" (TimeLineEff) BEFORE Move ---")); LogEffect(strTimeLineEffAlias, pTimeLineEff);
#endif
		if (pTimeLineEff) pTimeLineEff->Move(delta);
	}
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS3 전용 처리 :
//   CCSA 하나만 처리. 시간정보 알리아스 "시간정보" 사용.
//   CCS1_Single과의 차이 : 시간정보 위치를 Layer_Effect_Image_A의 EndFrame 기준으로
//   고정 오프셋을 유지하며 MoveTo → 겹침 방지.
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::DispNotice_CCS3(CNoticeData& noticeData, int nPage)
{
	DispNotice_CCS3_Single(
		NoticeDataFieldName[_CCSA_],
		_T("CCS_A_TR"),
		_T("Layer_Effect_Image_A"),
		_T("Layer_Effect_Time_A"),
		noticeData);
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS3 단위 처리 헬퍼
//
// CCS1_Single / CCS2_Single 과 동일한 방식:
//   Image_A  : MoveTo(begin+delta) + Resize → BeginFrame 기준 이동, EndFrame 고정
//   TR       : MoveTo(newEnd-overlap)        → CCS EndFrame 변화에 따른 오버랩 보정
//   Time     : Move(delta)                   → Image_A.Begin 기준 상대 타이밍 유지
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::DispNotice_CCS3_Single(
	const CString& strCCSAlias,
	const CString& strTRAlias,
	const CString& strImgEffAlias,
	const CString& strTimeEffAlias,
	CNoticeData& noticeData, int nPage)
{
#ifdef _DEBUG_CCS_EFFECT_
	auto LogEffect = [&](const CString& label, CCGXEffect* pEff)
	{
		if (!pEff) { PrintLog(_T("[CCS3_EFF] ") + label + _T(" : nullptr")); return; }
		CString s;
		s.Format(_T("[CCS3_EFF] %-30s  Begin=%d  End=%d  Frames=%d"),
			(LPCTSTR)label,
			pEff->GetBeginFrame(),
			pEff->GetEndFrame(),
			pEff->GetFrames());
		PrintLog(s);
	};
#endif

	CString strCCSData = noticeData.GetValue(strCCSAlias);
	if (strCCSData.IsEmpty()) return;

	CCGXObject* pCCS = m_pHDdaVinci->GetCGXObject(strCCSAlias, nPage);
	if (!pCCS) return;

	int oldLen = pCCS->GetCCSLength();
	pCCS->Replace(strCCSData, 0);
	int newLen = pCCS->GetCCSLength();
	int delta  = newLen - oldLen;

#ifdef _DEBUG_CCS_EFFECT_
	CString strLen;
	strLen.Format(_T("[CCS3_EFF] %s  oldLen=%d  newLen=%d  delta=%d"), (LPCTSTR)strCCSAlias, oldLen, newLen, delta);
	PrintLog(strLen);
#endif

	// ── CCS 레이어 이펙트 Resize ─────────────────────────────────────────────
	CString strLayer = m_pHDdaVinci->GetObjectParentLayerAlias(strCCSAlias, nPage);
	CCGXEffect* pLayerEff = m_pHDdaVinci->GetLayerOwnEffect(strLayer, nPage);

#ifdef _DEBUG_CCS_EFFECT_
	PrintLog(_T("[CCS3_EFF] --- ") + strCCSAlias + _T(" LayerEff BEFORE Resize ---")); LogEffect(strCCSAlias + _T("_LayerEff"), pLayerEff);
#endif
	int oldEnd = pLayerEff ? pLayerEff->GetEndFrame() : 0;
	if (pLayerEff && delta != 0) pLayerEff->Resize(pLayerEff->GetFrames() + delta);
	int newEnd = pLayerEff ? pLayerEff->GetEndFrame() : 0;
#ifdef _DEBUG_CCS_EFFECT_
	PrintLog(_T("[CCS3_EFF] --- ") + strCCSAlias + _T(" LayerEff AFTER  Resize ---")); LogEffect(strCCSAlias + _T("_LayerEff"), pLayerEff);
#endif

	// ── TR 오버랩 보정 ────────────────────────────────────────────────────────
	if (newEnd != oldEnd)
	{
		CString strLayerTR = m_pHDdaVinci->GetObjectParentLayerAlias(strTRAlias, nPage);
		CCGXEffect* pLayerEffTR = m_pHDdaVinci->GetLayerOwnEffect(strLayerTR, nPage);
#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS3_EFF] --- ") + strTRAlias + _T(" LayerEff BEFORE Move ---")); LogEffect(strTRAlias + _T("_LayerEff"), pLayerEffTR);
#endif
		if (pLayerEffTR)
		{
			int overlap = oldEnd - pLayerEffTR->GetBeginFrame();
			pLayerEffTR->MoveTo(newEnd - overlap);
		}
#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS3_EFF] --- ") + strTRAlias + _T(" LayerEff AFTER  Move ---")); LogEffect(strTRAlias + _T("_LayerEff"), pLayerEffTR);
#endif
	}

	// ── Img / Time 이동 ───────────────────────────────────────────────────────
	// Time은 Image_A.Begin 기준 상대 위치 고정 → delta만큼 함께 이동
	if (delta != 0)
	{
		CCGXEffect* pLayerEffImg = m_pHDdaVinci->GetCGXEffect(strImgEffAlias, nPage);
		CCGXEffect* pTimeEff     = m_pHDdaVinci->GetCGXEffect(strTimeEffAlias, nPage);



		if (pLayerEffImg)
		{
			int imgOldEnd   = pLayerEffImg->GetEndFrame();
			int imgNewBegin = pLayerEffImg->GetBeginFrame() + delta;
			int imgNewSize  = imgOldEnd - imgNewBegin + 1;
			if (imgNewSize >= 1)
			{
				pLayerEffImg->MoveTo(imgNewBegin);
				pLayerEffImg->Resize(imgNewSize);
			}
			else
			{
				// CCS가 너무 길어 EndFrame 초과 → Begin/End 모두 delta만큼 이동
				pLayerEffImg->Move(delta);
			}
		}

		// Time은 Image_A와 동일한 delta만큼 이동 → 상대 타이밍 유지
		if (pTimeEff) pTimeEff->Move(delta);
	}
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS4 전용 처리 :
//   CCSA 하나만 처리. 시간정보 알리아스 "시간정보" 사용.
//   CCS3과의 차이 : Image/Time 이펙트 대상이 B채널
//     Image_A → Image_B,  Time_A → Time_B
//   CCS_A_TR 및 CCSA는 CCS3와 동일.
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::DispNotice_CCS4(CNoticeData& noticeData, int nPage)
{
	DispNotice_CCS4_Single(
		NoticeDataFieldName[_CCSA_],
		_T("CCS_A_TR"),
		_T("Layer_Effect_Image_B"),
		_T("Layer_Effect_Time_B"),
		noticeData);
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS4 단위 처리 헬퍼
//
// CCS3_Single과 동일한 방식:
//   Image_B  : MoveTo(begin+delta) + Resize → BeginFrame 기준 이동, EndFrame 고정
//   TR       : MoveTo(newEnd-overlap)        → CCS EndFrame 변화에 따른 오버랩 보정
//   Time_B   : Move(delta)                   → Image_B.Begin 기준 상대 타이밍 유지
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::DispNotice_CCS4_Single(
	const CString& strCCSAlias,
	const CString& strTRAlias,
	const CString& strImgEffAlias,
	const CString& strTimeEffAlias,
	CNoticeData& noticeData, int nPage)
{
#ifdef _DEBUG_CCS_EFFECT_
	auto LogEffect = [&](const CString& label, CCGXEffect* pEff)
	{
		if (!pEff) { PrintLog(_T("[CCS4_EFF] ") + label + _T(" : nullptr")); return; }
		CString s;
		s.Format(_T("[CCS4_EFF] %-30s  Begin=%d  End=%d  Frames=%d"),
			(LPCTSTR)label,
			pEff->GetBeginFrame(),
			pEff->GetEndFrame(),
			pEff->GetFrames());
		PrintLog(s);
	};
#endif

	CString strCCSData = noticeData.GetValue(strCCSAlias);
	if (strCCSData.IsEmpty()) return;

	CCGXObject* pCCS = m_pHDdaVinci->GetCGXObject(strCCSAlias, nPage);
	if (!pCCS) return;

	int oldLen = pCCS->GetCCSLength();
	pCCS->Replace(strCCSData, 0);
	int newLen = pCCS->GetCCSLength();
	int delta  = newLen - oldLen;

#ifdef _DEBUG_CCS_EFFECT_
	CString strLen;
	strLen.Format(_T("[CCS4_EFF] %s  oldLen=%d  newLen=%d  delta=%d"), (LPCTSTR)strCCSAlias, oldLen, newLen, delta);
	PrintLog(strLen);
#endif

	// ── CCS 레이어 이펙트 Resize ─────────────────────────────────────────────
	CString strLayer = m_pHDdaVinci->GetObjectParentLayerAlias(strCCSAlias, nPage);
	CCGXEffect* pLayerEff = m_pHDdaVinci->GetLayerOwnEffect(strLayer, nPage);

#ifdef _DEBUG_CCS_EFFECT_
	PrintLog(_T("[CCS4_EFF] --- ") + strCCSAlias + _T(" LayerEff BEFORE Resize ---")); LogEffect(strCCSAlias + _T("_LayerEff"), pLayerEff);
#endif
	int oldEnd = pLayerEff ? pLayerEff->GetEndFrame() : 0;
	if (pLayerEff && delta != 0) pLayerEff->Resize(pLayerEff->GetFrames() + delta);
	int newEnd = pLayerEff ? pLayerEff->GetEndFrame() : 0;
#ifdef _DEBUG_CCS_EFFECT_
	PrintLog(_T("[CCS4_EFF] --- ") + strCCSAlias + _T(" LayerEff AFTER  Resize ---")); LogEffect(strCCSAlias + _T("_LayerEff"), pLayerEff);
#endif

	// ── TR 오버랩 보정 ────────────────────────────────────────────────────────
	if (newEnd != oldEnd)
	{
		CString strLayerTR = m_pHDdaVinci->GetObjectParentLayerAlias(strTRAlias, nPage);
		CCGXEffect* pLayerEffTR = m_pHDdaVinci->GetLayerOwnEffect(strLayerTR, nPage);
#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS4_EFF] --- ") + strTRAlias + _T(" LayerEff BEFORE Move ---")); LogEffect(strTRAlias + _T("_LayerEff"), pLayerEffTR);
#endif
		if (pLayerEffTR)
		{
			int overlap = oldEnd - pLayerEffTR->GetBeginFrame();
			pLayerEffTR->MoveTo(newEnd - overlap);
		}
#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS4_EFF] --- ") + strTRAlias + _T(" LayerEff AFTER  Move ---")); LogEffect(strTRAlias + _T("_LayerEff"), pLayerEffTR);
#endif
	}

	// ── Img / Time 이동 ───────────────────────────────────────────────────────
	// Time은 Image_B.Begin 기준 상대 위치 고정 → delta만큼 함께 이동
	if (delta != 0)
	{
		CCGXEffect* pLayerEffImg = m_pHDdaVinci->GetCGXEffect(strImgEffAlias, nPage);
		CCGXEffect* pTimeEff     = m_pHDdaVinci->GetCGXEffect(strTimeEffAlias, nPage);

		if (pLayerEffImg)
		{
			int imgOldEnd   = pLayerEffImg->GetEndFrame();
			int imgNewBegin = pLayerEffImg->GetBeginFrame() + delta;
			int imgNewSize  = imgOldEnd - imgNewBegin + 1;
			if (imgNewSize >= 1)
			{
				pLayerEffImg->MoveTo(imgNewBegin);
				pLayerEffImg->Resize(imgNewSize);
			}
			else
			{
				// CCS가 너무 길어 EndFrame 초과 → Begin/End 모두 delta만큼 이동
				pLayerEffImg->Move(delta);
			}
		}

		// Time은 Image_B와 동일한 delta만큼 이동 → 상대 타이밍 유지
		if (pTimeEff) pTimeEff->Move(delta);
	}
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS5 전용 처리 :
//   CCSA 하나만 처리. CCS_A_TR 오버랩 보정 포함.
//   CCS4와의 차이 : Image_A / Time_A가 CCS 뒷부분에 위치하므로
//   MoveTo+Resize 대신 단순 Move(delta)만 수행한다.
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::DispNotice_CCS5(CNoticeData& noticeData, int nPage)
{
	DispNotice_CCS5_Single(
		NoticeDataFieldName[_CCSA_],
		_T("CCS_A_TR"),
		_T("Layer_Effect_Image_A"),
		_T("Layer_Effect_Time_A"),
		noticeData, nPage);
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS5 단위 처리 헬퍼
//
//   CCS 레이어 이펙트 Resize  : CCS1~4와 동일
//   TR 오버랩 보정            : CCS1~4와 동일
//   Image_A / Time_A         : CCS 뒷부분에 위치 → Move(delta)
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::DispNotice_CCS5_Single(
	const CString& strCCSAlias,
	const CString& strTRAlias,
	const CString& strImgEffAlias,
	const CString& strTimeEffAlias,
	CNoticeData& noticeData, int nPage)
{
#ifdef _DEBUG_CCS_EFFECT_
	auto LogEffect = [&](const CString& label, CCGXEffect* pEff)
	{
		if (!pEff) { PrintLog(_T("[CCS5_EFF] ") + label + _T(" : nullptr")); return; }
		CString s;
		s.Format(_T("[CCS5_EFF] %-30s  Begin=%d  End=%d  Frames=%d"),
			(LPCTSTR)label,
			pEff->GetBeginFrame(),
			pEff->GetEndFrame(),
			pEff->GetFrames());
		PrintLog(s);
	};
#endif

	CString strCCSData = noticeData.GetValue(strCCSAlias);
	if (strCCSData.IsEmpty()) return;

	CCGXObject* pCCS = m_pHDdaVinci->GetCGXObject(strCCSAlias, nPage);
	if (!pCCS) return;

	int oldLen = pCCS->GetCCSLength();
	pCCS->Replace(strCCSData, 0);
	int newLen = pCCS->GetCCSLength();
	int delta  = newLen - oldLen;

#ifdef _DEBUG_CCS_EFFECT_
	CString strLen;
	strLen.Format(_T("[CCS5_EFF] %s  oldLen=%d  newLen=%d  delta=%d"), (LPCTSTR)strCCSAlias, oldLen, newLen, delta);
	PrintLog(strLen);
#endif

	// ── CCS 레이어 이펙트 Resize ─────────────────────────────────────────────
	CString strLayer = m_pHDdaVinci->GetObjectParentLayerAlias(strCCSAlias, nPage);
	CCGXEffect* pLayerEff = m_pHDdaVinci->GetLayerOwnEffect(strLayer, nPage);

	int oldEnd = pLayerEff ? pLayerEff->GetEndFrame() : 0;
	if (pLayerEff && delta != 0) pLayerEff->Resize(pLayerEff->GetFrames() + delta);
	int newEnd = pLayerEff ? pLayerEff->GetEndFrame() : 0;

	// ── TR 오버랩 보정 ────────────────────────────────────────────────────────
	if (newEnd != oldEnd)
	{
		CString strLayerTR = m_pHDdaVinci->GetObjectParentLayerAlias(strTRAlias, nPage);
		CCGXEffect* pLayerEffTR = m_pHDdaVinci->GetLayerOwnEffect(strLayerTR, nPage);
		if (pLayerEffTR)
		{
			int overlap = oldEnd - pLayerEffTR->GetBeginFrame();
			pLayerEffTR->MoveTo(newEnd - overlap);
		}
	}

	// ── Image_A / Time_A 이동 (CCS4의 Image_B / Time_B와 동일한 역할) ──────────
	// Image_A : MoveTo(begin+delta) + Resize → BeginFrame 기준 이동, EndFrame 고정
	// Time_A  : Move(delta)                   → Image_A.Begin 기준 상대 타이밍 유지
	if (delta != 0)
	{
		CCGXEffect* pLayerEffImg = m_pHDdaVinci->GetCGXEffect(strImgEffAlias, nPage);
		CCGXEffect* pTimeEff     = m_pHDdaVinci->GetCGXEffect(strTimeEffAlias, nPage);

#ifdef _DEBUG_CCS_EFFECT_
		PrintLog(_T("[CCS5_EFF] --- ") + strImgEffAlias + _T(" BEFORE MoveTo+Resize ---")); LogEffect(strImgEffAlias, pLayerEffImg);
		PrintLog(_T("[CCS5_EFF] --- ") + strTimeEffAlias + _T(" BEFORE Move ---")); LogEffect(strTimeEffAlias, pTimeEff);
#endif
		if (pLayerEffImg)
		{
			int imgOldEnd   = pLayerEffImg->GetEndFrame();
			int imgNewBegin = pLayerEffImg->GetBeginFrame() + delta;
			int imgNewSize  = imgOldEnd - imgNewBegin + 1;
			if (imgNewSize >= 1)
			{
				pLayerEffImg->MoveTo(imgNewBegin);
				pLayerEffImg->Resize(imgNewSize);
			}
			else
			{
				// CCS가 너무 길어 EndFrame 초과 → Begin/End 모두 delta만큼 이동
				pLayerEffImg->Move(delta);
			}
		}

		// Time_A는 Image_A와 동일한 delta만큼 이동 → 상대 타이밍 유지
		if (pTimeEff) pTimeEff->Move(delta);
	}
}

// ──────────────────────────────────────────────────────────────────────────────
// CCS 관계 5-type 분류 헬퍼 (DispNotice_CCSGeneric 전용)
// ──────────────────────────────────────────────────────────────────────────────
enum class ECCSRelation { BEFORE, STRADDLE_BEGIN, INSIDE, STRADDLE_END, AFTER };

static ECCSRelation ClassifyCCSRelation(
	int effBegin, int effEnd, int ccsBegin, int ccsEnd)
{
	if (effEnd   <= ccsBegin) return ECCSRelation::BEFORE;
	if (effBegin >= ccsEnd)   return ECCSRelation::AFTER;
	if (effBegin <  ccsBegin) return ECCSRelation::STRADDLE_BEGIN;
	if (effEnd   >  ccsEnd)   return ECCSRelation::STRADDLE_END;
	return ECCSRelation::INSIDE;
}

static void AdjustEffectByCCSRelation(
	CCGXEffect* pEff,
	int oldCcsBegin, int oldCcsEnd,
	int newCcsBegin, int newCcsEnd)
{
	int effBegin = pEff->GetBeginFrame();
	int effEnd   = pEff->GetEndFrame();
	int effSize  = pEff->GetFrames();
	int oldCcsSz = oldCcsEnd - oldCcsBegin;
	int newCcsSz = newCcsEnd - newCcsBegin;
	int delta    = newCcsSz - oldCcsSz;

	ECCSRelation rel = ClassifyCCSRelation(effBegin, effEnd, oldCcsBegin, oldCcsEnd);

	switch (rel)
	{
	case ECCSRelation::BEFORE:
		break;

	case ECCSRelation::STRADDLE_BEGIN:
		if (newCcsEnd < effEnd)
			pEff->Resize(newCcsEnd - effBegin);
		break;

	case ECCSRelation::INSIDE:
		if (newCcsSz < effSize)
		{
			pEff->MoveTo(newCcsBegin);
			pEff->Resize(newCcsSz);
		}
		else
		{
			int offsetFromBegin = effBegin - oldCcsBegin;
			pEff->MoveTo(newCcsBegin + offsetFromBegin);
		}
		break;

	case ECCSRelation::STRADDLE_END:
		if (newCcsSz < effSize)
		{
			pEff->MoveTo(newCcsBegin);
		}
		else
		{
			int offsetFromEnd = effBegin - oldCcsEnd;
			pEff->MoveTo(newCcsEnd + offsetFromEnd);
		}
		break;

	case ECCSRelation::AFTER:
		pEff->Move(delta);
		break;
	}
}

// ──────────────────────────────────────────────────────────────────────────────
// 일반 템플릿 CCS Replace (CCS1/2/3 전용이 아닌 경우, nPage 지원)
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::DispNotice_CCSGeneric(CNoticeData& noticeData, int nPage)
{
	for (int i = _CCSA_; i <= _CCSJ_; i++)
	{
		CString strCCSAlias = NoticeDataFieldName[i];
		CString strCCSData  = noticeData.GetValue(strCCSAlias);
		if (strCCSData.IsEmpty())
			continue;

		CCGXObject* pCCSObj = m_pHDdaVinci->GetCGXObject(strCCSAlias, nPage);
		if (!pCCSObj)
			continue;

		CString strLayerAlias = m_pHDdaVinci->GetObjectParentLayerAlias(strCCSAlias, nPage);
		CCGXEffect* pLayerEff = m_pHDdaVinci->GetLayerOwnEffect(strLayerAlias, nPage);
		CCGXEffect* pObjEff   = m_pHDdaVinci->GetObjectOwnEffect(strCCSAlias, nPage);

		int oldCcsBegin = 0, oldCcsEnd = 0;
		if (pLayerEff)
		{
			oldCcsBegin = pLayerEff->GetBeginFrame();
			oldCcsEnd   = pLayerEff->GetEndFrame();
		}
		else if (pObjEff)
		{
			oldCcsBegin = pObjEff->GetBeginFrame();
			oldCcsEnd   = pObjEff->GetEndFrame();
		}

		int oldLen = pCCSObj->GetCCSLength();
		pCCSObj->Replace(strCCSData, 0);
		int newLen = pCCSObj->GetCCSLength();
		int delta  = newLen - oldLen;

		if (delta == 0)
			continue;

		int newCcsBegin = oldCcsBegin;
		int newCcsEnd   = oldCcsEnd + delta;

		CPtrList allEffects;
		m_pHDdaVinci->GetEffectList(&allEffects, nPage);
		for (POSITION pos = allEffects.GetHeadPosition(); pos != NULL;)
		{
			CCGXEffect* pEff = (CCGXEffect*)allEffects.GetNext(pos);
			if (pEff == pLayerEff || pEff == pObjEff)
				continue;
			AdjustEffectByCCSRelation(
				pEff, oldCcsBegin, oldCcsEnd, newCcsBegin, newCcsEnd);
		}

		if (pLayerEff) pLayerEff->Resize(pLayerEff->GetFrames() + delta);
		if (pObjEff)   pObjEff->Resize(pObjEff->GetFrames() + delta);
	}
}

// ──────────────────────────────────────────────────────────────────────────────
// Shadow 취소: 스레드 중단 신호 후 상태 초기화
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::CancelShadowThread(void)
{
	if (m_bShadowCSSInProgress)
	{
		m_bShadowCancelled = TRUE;
		WaitForSingleObject(m_hShadowCompleteEvent, 3000);
		m_bShadowCancelled = FALSE;
	}
	m_bShadowReady = FALSE;
	m_nShadowPreparedRow = -1;
}

// ──────────────────────────────────────────────────────────────────────────────
// Shadow 전용 파라미터 구조체
// ──────────────────────────────────────────────────────────────────────────────
struct ShadowLoadParam
{
	CNotice2018Dlg* pDlg;
	int             nRow;
	int             nShadowPage;
};

// ──────────────────────────────────────────────────────────────────────────────
// Shadow 로딩 스레드: NOTICE_SHADOW_PAGE(5)에 Open+Replace+CCS Replace 전체 실행
// 완료 시 m_bShadowReady=TRUE, m_hShadowCompleteEvent 신호
// ──────────────────────────────────────────────────────────────────────────────
UINT CNotice2018Dlg::ShadowLoadThread(LPVOID lpvoid)
{
	ShadowLoadParam* pParam = static_cast<ShadowLoadParam*>(lpvoid);
	CNotice2018Dlg* pDlg   = pParam->pDlg;
	int nRow        = pParam->nRow;
	int nShadowPage = pParam->nShadowPage;
	delete pParam;

	CNoticeData noticeData = pDlg->m_pStatus->m_pNoticeDataList->GetAt(nRow);
	CString strTemplateFileName = noticeData.GetValue(NoticeDataField::_TEMPLATE_);

	if (!pDlg->SearchAndModifyFileName(strTemplateFileName, GetMirDir()))
		goto shadow_done;

	// Shadow 페이지가 송출 중이면 완료 대기
	while (pDlg->m_pHDdaVinci->IsTransmitting(nShadowPage))
	{
		if (pDlg->m_bShadowCancelled) goto shadow_done;
		Sleep(10);
	}
	if (pDlg->m_bShadowCancelled) goto shadow_done;

	pDlg->m_pHDdaVinci->Open(strTemplateFileName, 1, nShadowPage);

	{
		CStringList aliasList, layerAliasList;
		pDlg->m_pHDdaVinci->GetAlias(&aliasList, nShadowPage);
		pDlg->m_pHDdaVinci->GetLayerAlias(&layerAliasList, nShadowPage);

		// 레이어 alias 고유명 처리
		{
			std::set<CString> existing;
			for (POSITION p = layerAliasList.GetHeadPosition(); p;)
				existing.insert(layerAliasList.GetNext(p));
			int idx = 1;
			for (POSITION p = layerAliasList.GetHeadPosition(); p;)
			{
				CString& alias = layerAliasList.GetNext(p);
				if (alias.CompareNoCase(_T("CCGLayer")) == 0)
				{
					CString na;
					do { na.Format(_T("CCGLayer%d"), idx++); } while (existing.count(na));
					CCGXLayer* pLayer = pDlg->m_pHDdaVinci->GetCGXLayer(alias, nShadowPage);
					if (pLayer) { pDlg->m_pHDdaVinci->SetLayerAlias(pLayer->m_pAgent, na, nShadowPage); existing.insert(na); alias = na; }
				}
			}
		}

		// Age 오브젝트 숨기기
		CCGXObject* pAge = pDlg->m_pHDdaVinci->GetCGXObject(_AGE_ALIAS_, nShadowPage);
		if (pAge) pAge->SetShow(false);

		// 레이어 표시/숨김
		for (POSITION p = layerAliasList.GetHeadPosition(); p;)
		{
			CString la = layerAliasList.GetAt(p);
			CCGXLayer* pL = pDlg->m_pHDdaVinci->GetCGXLayer(la, nShadowPage);
			pL->SetShow(la.Find(_T("MaskLayer")) == -1);
			layerAliasList.GetNext(p);
		}

		// 비-CCS Replace
		for (POSITION p = aliasList.GetHeadPosition(); p;)
		{
			CString strAlias = aliasList.GetAt(p);
			if (CNoticeData::IsNoticeAlias(strAlias))
			{
				CCGXObject* pObj = pDlg->m_pHDdaVinci->GetCGXObject(strAlias, nShadowPage);
				if (pObj)
				{
					if (pObj->GetType() == CG_CMD_OBJECT_ANIMATION)
					{
						CString strSuffix;
						if (IsCCSAlias(strAlias, strSuffix))
						{
							CString strVal = noticeData.GetValue(strAlias);
							if (!CFileUtils::ExistFile(strVal))
								pDlg->SearchAndModifyFileName(strVal, GetImageDir());
							pObj->Replace(strVal, 1);
						}
					}
					else
					{
						CString strVal = noticeData.GetValue(strAlias);
						if (pObj->GetType() != CG_CMD_OBJECT_TEXT && !CFileUtils::ExistFile(strVal))
							pDlg->SearchAndModifyFileName(strVal, GetImageDir());

						pObj->Replace(strVal, 1);

					}
				}
			}
			aliasList.GetNext(p);
		}
		if (pDlg->m_bShadowCancelled) goto shadow_done;

		// CCS Replace (nShadowPage 사용)
		CString strSuffix = pDlg->GetTemplateCCSSuffix(strTemplateFileName);
		if (strSuffix == _T("CCS1"))
			pDlg->DispNotice_CCS1(noticeData, nShadowPage);
		else if (strSuffix == _T("CCS2"))
			pDlg->DispNotice_CCS2(noticeData, nShadowPage);
		else if (strSuffix == _T("CCS3"))
		{
			pDlg->DispNotice_CCS3(noticeData, nShadowPage);

			{
				CString strFpgName = CFileUtils::ExtractFileName(strTemplateFileName);
				auto LogPos = [&](const CString& strObjAlias)
				{
					int posX = 0, posY = 0;
					CCGXObject* pObj = pDlg->m_pHDdaVinci->GetCGXObject(strObjAlias, nShadowPage);
					if (pObj) pObj->GetPosition(&posX, &posY);
					CString s;
					s.Format(_T("[CCS3_POS] FPG=%s  Obj=%-10s  X=%d  Y=%d"),
						(LPCTSTR)strFpgName, (LPCTSTR)strObjAlias, posX, posY);
					pDlg->PrintLog(s);
				};
				//LogPos(_T("이미지A"));
				LogPos(_T("시간정보"));
			}
		}
		else if (strSuffix == _T("CCS4"))
		{
			pDlg->DispNotice_CCS4(noticeData, nShadowPage);

			{
				CString strFpgName = CFileUtils::ExtractFileName(strTemplateFileName);
				auto LogPos = [&](const CString& strObjAlias)
				{
					int posX = 0, posY = 0;
					CCGXObject* pObj = pDlg->m_pHDdaVinci->GetCGXObject(strObjAlias, nShadowPage);
					if (pObj) pObj->GetPosition(&posX, &posY);
					CString s;
					s.Format(_T("[CCS4_POS] FPG=%s  Obj=%-12s  X=%d  Y=%d"),
						(LPCTSTR)strFpgName, (LPCTSTR)strObjAlias, posX, posY);
					pDlg->PrintLog(s);
				};
				//LogPos(_T("이미지A"));
				LogPos(_T("시간정보1"));
			}
		}
		else if (strSuffix == _T("CCS5"))
			pDlg->DispNotice_CCS5(noticeData, nShadowPage);
		else
			pDlg->DispNotice_CCSGeneric(noticeData, nShadowPage);
	}

	if (!pDlg->m_bShadowCancelled)
	{
		pDlg->m_nShadowPreparedRow = nRow;
		pDlg->m_bShadowReady = TRUE;
		pDlg->PrintLog(_T("[Shadow] 준비 완료 행 ") + GETSTR(nRow + 1));
	}

shadow_done:
	pDlg->m_bShadowCSSInProgress = FALSE;
	SetEvent(pDlg->m_hShadowCompleteEvent);
	return 0;
}

// ──────────────────────────────────────────────────────────────────────────────
// 다음 Notice를 Shadow 페이지에 비동기 준비
// ──────────────────────────────────────────────────────────────────────────────
void CNotice2018Dlg::PrepareShadowNotice(int nNextRow)
{
	if (m_bShadowCSSInProgress) return;                              // 이미 로딩 중
	if (m_bShadowReady && m_nShadowPreparedRow == nNextRow) return;  // 이미 준비됨

	m_bShadowCancelled = FALSE;
	m_bShadowReady = FALSE;
	m_bShadowCSSInProgress = TRUE;
	ResetEvent(m_hShadowCompleteEvent);

	ShadowLoadParam* pParam = new ShadowLoadParam{ this, nNextRow, NOTICE_SHADOW_PAGE_NUMBER };
	CWinThread* pThread = AfxBeginThread(ShadowLoadThread, pParam, THREAD_PRIORITY_BELOW_NORMAL);
	pThread->m_bAutoDelete = TRUE;
}

void CNotice2018Dlg::TakeOutNoticeTimer(bool bNeedUpdateData)
{
	CString strBlankFpg = GetMirDir() + _T("BLANK.fpg");

	KillTimer(ID_TIMER_DISPLAY_NOTICE);

	CancelShadowThread();   // Shadow 스레드 취소

	this->SendMessage(WM_NOTICE_LIST_PLAY_COMPLETE,0,0);

	m_pHDdaVinci->TakeOut(NORMAL_PAGE_NUMBER);
	PrintLog(_T("우상단 두번째 아웃"));

	while (m_pHDdaVinci->IsTransmitting(NORMAL_PAGE_NUMBER))  // TakeOut 이 완료되도록 기다린다. 이것 안하면 프로그램 다운현상 발생
	{
		Sleep(10);
	}

	m_nCurCounter = 1;
	m_pHDdaVinci->TakeOut(NORMAL_PAGE_NUMBER);
	//	if(bNeedUpdateData) UpdateData(FALSE);

	while (m_pHDdaVinci->IsTransmitting(NORMAL_PAGE_NUMBER))  // TakeOut 이 완료되도록 기다린다. 이것 안하면 프로그램 다운현상 발생
	{
		Sleep(10);
	}

	m_pStatus->SetDispStateForPage(DISP_NOTICE, FALSE, NORMAL_PAGE_NUMBER);

	PrintLog(_T("우상단 세번째 아웃"));
}

bool CNotice2018Dlg::DispNoticeTimer(bool bNeedUpdateData)
{
	if (m_pHDdaVinci->IsTransmitting(NORMAL_PAGE_NUMBER) ) return false;

	int nDataCount = m_pStatus->m_pNoticeDataList->Size();
	int nEnableCount = m_pStatus->m_pNoticeDataList->GetEnableCount();

	if (!m_pStatus->GetDispState(DISP_NOTICE) || nEnableCount == 0 || nDataCount == 0)
	{
		TakeOutNoticeTimer(true);
		return false;
	}

	CNoticeData noticeData = m_pStatus->m_pNoticeDataList->GetAt(m_pStatus->m_nDisplayRow);

	int nLoopCount = 0;  // 비활성 행 건너뜀 횟수 ? nDataCount 초과 시 활성 행 없음으로 판단
	while (noticeData.GetValue(NoticeDataField::_ABLE_).CompareNoCase(TRUE_STRING2) != 0)
	{
		m_pStatus->m_nDisplayRow++;
		nLoopCount++;

		if (nLoopCount > nDataCount)  // 한 바퀴 다 돌았는데 활성 행 없음 → 탈출
		{
			TakeOutNoticeTimer(true);
			return false;
		}

		if (nDataCount <= m_pStatus->m_nDisplayRow)
		{
			m_nCurCounter++;
			m_pStatus->m_nDisplayRow = 0;

			SetDlgItemText(IDC_STATIC_ITERATION, GETSTR(m_nCurCounter));

			if (m_pStatus->m_nRepeatCount < m_nCurCounter)
			{
				TakeOutNoticeTimer(true);
				return true;
			}
		}

		noticeData = m_pStatus->m_pNoticeDataList->GetAt(m_pStatus->m_nDisplayRow);
	}
	
	DispNotice_New(m_pStatus->m_nDisplayRow);

	m_pStatus->m_nDisplayRow++;

	// ── [Double Buffering] 다음 유효 행 찾아 Shadow 준비 시작 ──────────────────
	{
		int nNextRow = m_pStatus->m_nDisplayRow;
		if (nNextRow >= nDataCount) nNextRow = 0;  // wrap-around

		int nFoundRow = -1;
		for (int i = 0; i < nDataCount; i++)
		{
			CNoticeData nd = m_pStatus->m_pNoticeDataList->GetAt(nNextRow);
			if (nd.GetValue(NoticeDataField::_ABLE_).CompareNoCase(TRUE_STRING2) == 0)
			{
				nFoundRow = nNextRow;
				break;
			}
			nNextRow = (nNextRow + 1) % nDataCount;
		}

		if (nFoundRow >= 0)
			PrepareShadowNotice(nFoundRow);
	}
	// ────────────────────────────────────────────────────────────────────────────

	return true;
}


UINT CNotice2018Dlg::DispNoticeThread(LPVOID lpvoid)
{
	CNotice2018Dlg* pDlg = reinterpret_cast<CNotice2018Dlg*>(lpvoid);

	CStatus* pStatus = pDlg->m_pStatus;

	CHDdaVinci* pHDdaVinci = pDlg->m_pHDdaVinci;

	pDlg->m_nCurCounter = 1;

	int nRowCount = pStatus->m_pNoticeDataList->Size();

	pStatus->m_nDisplayRow = 0;// min(max(pStatus->m_nDisplayRow, 0), nRowCount - 1); // 무조건 처음부터 송출하는것으로

	CNoticeData noticeData = CNoticeData();

	int nCount = pStatus->m_pNoticeDataList->GetEnableCount();

	while (pStatus->GetDispState(DISP_NOTICE) && nCount > 0 &&  pStatus->m_nRepeatCount >= pDlg->m_nCurCounter)
	{
		if (!pHDdaVinci->IsTransmitting(NORMAL_PAGE_NUMBER))
		{
			if (pStatus->m_nDisplayRow >= nRowCount)
			{
				pStatus->m_nDisplayRow = 0;
			}

			noticeData = pStatus->m_pNoticeDataList->GetAt(pStatus->m_nDisplayRow);

			if (noticeData.GetValue(NoticeDataField::_ABLE_).CompareNoCase(TRUE_STRING2) == 0)
			{
				 pDlg->DispNotice_New(pStatus->m_nDisplayRow);
			}

			pStatus->m_nDisplayRow++;

			if (nRowCount <= pStatus->m_nDisplayRow)
			{
				pDlg->m_nCurCounter++;
				pStatus->m_nDisplayRow = 0;

				pDlg->SetDlgItemText(IDC_STATIC_ITERATION, GETSTR(pDlg->m_nCurCounter));
			}
		}

	}

	pDlg->SendMessage(WM_NOTICE_LIST_PLAY_COMPLETE, 0, 0);

	return 0;

}

void CNotice2018Dlg::OnBnClickedCheckDispNotice()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	GetDlgItem(IDC_CHECK_DISP_NOTICE)->EnableWindow(FALSE);

	int nEnableCount = m_pStatus->m_pNoticeDataList->GetEnableCount();

	if(!m_pStatus->GetDispState(DISP_NOTICE) && (nEnableCount != 0) )
	{
    	m_pStatus->SetDispStateForPage(DISP_NOTICE, TRUE, NORMAL_PAGE_NUMBER);
#ifdef _USE_DISP_THREAD_
		AfxBeginThread(DispNoticeThread, this);
#else	
		SetTimer(ID_TIMER_START_DISPLAY_NOTICE,10,NULL);
#endif
	}
	else
	{		
		TakeOutNoticeTimer(false);
	}
	
	UpdateData(FALSE);

	GetDlgItem(IDC_CHECK_DISP_NOTICE)->EnableWindow(TRUE);
}		

void CNotice2018Dlg::ReCallAliasGrid(INT nRow)
{
	if (nRow >= m_pStatus->m_pNoticeDataList->Size())
	{
		PrintLog(_T("데이터 범위를 넘어 선택했습니다."));
		return;
	}

	CNoticeData noticeData = m_pStatus->m_pNoticeDataList->GetAt(nRow);

	m_pStatus->m_strTemplateFileName = noticeData.GetValue(NoticeDataField::_TEMPLATE_);

	if (!CFileUtils::ExistFile(m_pStatus->m_strTemplateFileName))
	{

		if (!SearchAndModifyFileName(m_pStatus->m_strTemplateFileName, GetMirDir()))
		{
			PrintLog(m_pStatus->m_strTemplateFileName + _T(" 파일이 존재하지 않습니다"));
		}
		else
		{
			noticeData.SetValue(NoticeDataField::_TEMPLATE_, m_pStatus->m_strTemplateFileName);
			m_pStatus->m_pNoticeDataList->UpdateData(noticeData);
		}
	}

	m_pComboTemplate->SetWindowText(CFileUtils::ExtractFileName(m_pStatus->m_strTemplateFileName));

	DrawPreview(m_pStatus->m_strTemplateFileName);

	m_GridAliasData.SetNoticeData(noticeData);

}

void CNotice2018Dlg::OnBnClickedButtonFix()
{

	CNoticeData noticeData = m_GridAliasData.GetNoticeData();
	int nIndex = m_pStatus->m_pNoticeDataList->GetIndexByKey(noticeData.GetKey());

	if (nIndex < 0)
	{
		OnBnClickedButtonApply();
//		noticeData.MakeKeyString();
//		nIndex = m_pStatus->m_pNoticeDataList->Size();
	}
	else
	{
		noticeData.SetValue(NoticeDataField::_CONTENTS_, noticeData.MakeContentsString());
		m_pStatus->m_pNoticeDataList->UpdateData(noticeData);

		m_pStatus->m_pNoticeDataList->SetCurrentDataIndex(nIndex);
		m_GridNoticeData.UpdateGridData(FALSE);

		PrintLog(GETSTR(nIndex) + _T("번 우상단 리스트 수정"));

		Save(m_strTempFileName);
	}
}


UINT CNotice2018Dlg::DispAgeThread(LPVOID lpvoid)
{
	CNotice2018Dlg* pDlg = reinterpret_cast<CNotice2018Dlg*>(lpvoid);

	CStatus* pStatus = pDlg->m_pStatus;

	CHDdaVinci* pHDdaVinci = pDlg->m_pHDdaVinci;

	BOOL bPrevAgeStatus = FALSE;

	CTime tAgeStart = CTime::GetCurrentTime();

	BOOL bFirstRun = FALSE;

	CTimeSpan timeSpanAge;
	int nTotalSeconds = 0;
	int nPrevTotalSeconds = -1;

	int nCurSeconds = 0;

	CString strAgeTime;

	while (pStatus->GetDispState(DISP_AGE))
	{
		Sleep(10);

		timeSpanAge = GETTIMESPAN(tAgeStart, CTime::GetCurrentTime());

		nTotalSeconds = (int)(timeSpanAge.GetTotalSeconds());

#ifdef _FAST_TEST_
		
		nCurSeconds = nTotalSeconds % 10;	  // 10초 단위로 5초간 나이를 송출하고 5초간은 OUT
		pStatus->m_bAgeStatus = (nCurSeconds < 5);
#else
		nCurSeconds = nTotalSeconds  % 600;	  // 10분 단위로 30초간 나이를 송출하고 9분 30초간은 OUT
		pStatus->m_bAgeStatus = (nCurSeconds < 30);
#endif
		if (pStatus->m_bAgeStatus != bPrevAgeStatus)
		{
			switch (pDlg->m_nAgeSelect)
			{
			case AGE_ALL:
				if (bFirstRun)
				{
#ifdef  _AGE_PRINT_LOG_ 
					pDlg->PrintLog(_T("전체 시청가능 연령고지 송출"));
#endif
					bFirstRun = FALSE;
				}
				break;

			case AGE_7:
			case AGE_12:
			case AGE_15:
				if (pStatus->m_bAgeStatus)
				{
#ifdef  _AGE_PRINT_LOG_ 
					pDlg->PrintLog(_T("타이머에 의한 연령고지 표시"));
#endif
				}
				else
				{
#ifdef  _AGE_PRINT_LOG_ 
					pDlg->PrintLog(_T("타이머에 의한 연령고지 휴지시간"));
#endif
				}
				break;

			case AGE_19:
				if (bFirstRun)
				{
#ifdef  _THREAD_PRINT_LOG_ 
					pDlg->PrintLog(_T("연령고지(19세) 송출"));
#endif
					bFirstRun = FALSE;
				}
				break;
			}

			bPrevAgeStatus = pStatus->m_bAgeStatus;
		}
		
		if (abs(nTotalSeconds - nPrevTotalSeconds) > 0)
		{

			strAgeTime.Format(_T("%02d:%02d"), (nTotalSeconds % 600) / 60, nTotalSeconds % 60);    // 10분단위 연령 시간 보기
			pDlg->SetDlgItemText(IDC_STATIC_AGE_TIMER, strAgeTime);
//			pDlg->SetDlgItemText(IDC_STATIC_AGE_TIMER, timeSpanAge.Format(_T("%H:%M:%S")));
			nPrevTotalSeconds = nTotalSeconds;
		}
	}
		
	pDlg->SendMessage(WM_AGE_PLAY_COMPLETE, 0, 0);


	return 0;
}


void CNotice2018Dlg::DispAgeTimer(void)
{
	CTimeSpan timeSpanAge = GETTIMESPAN(m_tAgeStart, CTime::GetCurrentTime());

	int nTotalSeconds = (int)(timeSpanAge.GetTotalSeconds());
	int nCurSeconds;
	CString strAgeTime;

#ifdef _FAST_TEST_

		nCurSeconds = nTotalSeconds % 10;	  // 10초 단위로 5초간 나이를 송출하고 5초간은 OUT
		m_pStatus->m_bAgeStatus = (nCurSeconds < 9);
#else
		nCurSeconds = nTotalSeconds % 600;	  // 10분 단위로 30초간 나이를 송출하고 9분 30초간은 OUT
		m_pStatus->m_bAgeStatus = (nCurSeconds < 30);
#endif
		if (m_pStatus->m_bAgeStatus != m_bPrevAgeStatus)
		{
			switch (m_nAgeSelect)
			{
			case AGE_ALL:
				if (m_bAgeFirstRun)
				{
#ifdef  _AGE_PRINT_LOG_ 
					PrintLog(_T("전체 시청가능 연령고지 송출"));
#endif
					m_bAgeFirstRun = FALSE;
				}
				
				break;

			case AGE_7:
			case AGE_12:
			case AGE_15:
				if (m_pStatus->m_bAgeStatus)
				{
#ifdef  _AGE_PRINT_LOG_ 
					PrintLog(_T("타이머에 의한 연령고지 표시"));
#endif
				}
				else
				{
#ifdef  _AGE_PRINT_LOG_ 
					PrintLog(_T("타이머에 의한 연령고지 휴지시간"));
#endif
				}
				break;

			case AGE_19:
				if (m_bAgeFirstRun)
				{
#ifdef  _AGE_PRINT_LOG_ 
					PrintLog(_T("연령고지(19세) 송출"));
#endif
					m_bAgeFirstRun = FALSE;
				}
				break;
			}

			m_bPrevAgeStatus = m_pStatus->m_bAgeStatus;
		}

		if (abs(nTotalSeconds - m_nAgePrevTotalSeconds) > 0)
		{

			strAgeTime.Format(_T("%02d:%02d"), (nTotalSeconds%600) / 60, nTotalSeconds % 60);   // 10분단위 연령 시간 보기
			SetDlgItemText(IDC_STATIC_AGE_TIMER, strAgeTime);
		//	SetDlgItemText(IDC_STATIC_AGE_TIMER, timeSpanAge.Format(_T("%H:%M:%S")));
			m_nAgePrevTotalSeconds = nTotalSeconds;
		}
}

int CNotice2018Dlg::Handler(LPVOID me, CString strLayer, int effectNo, int frameIdx, int frameLength, int totalidx, int reversetotalidx, float* in, int* out, LPVOID pAgent)
{
	CNotice2018Dlg* pDlg = reinterpret_cast<CNotice2018Dlg*>(me);
	
	const INT nItemNo = 1;

	CString strLayerAlias[1] = { _T("연령레이어") };
	CString strObject[nItemNo] = { _T("연령")};

	CCGXObject* pAgeObject = NULL;
	CString strDebug;

	INT nOffsetX = (pDlg->m_pStatus->m_bUseOffset) ? pDlg->m_pStatus->m_nPosOffsetX : 0;
	INT nOffsetY = (pDlg->m_pStatus->m_bUseOffset) ? pDlg->m_pStatus->m_nPosOffsetY : 0;



	if (pDlg->m_pHDdaVinci->GetScene(DISP_AGE))
	{
		if (pDlg->m_pHDdaVinci->GetAgent(DISP_AGE) == pAgent)
		{
			if (pDlg->m_pStatus->GetDispState(DISP_AGE))
			{
				if (strLayerAlias[0] == strLayer)
				{
					{
						pAgeObject = pDlg->m_pHDdaVinci->GetCGXObject(_AGE_ALIAS_, AGE_PAGE_NUMBER);

						if (pDlg->m_pHDdaVinci->IsTransmitting(NORMAL_PAGE_NUMBER))
						{
							pAgeObject->SetPositionByAbs(pDlg->m_nAgePosX + nOffsetX , pDlg->m_nAgePosY + nOffsetY);
						}
						else
						{
							if (pDlg->m_pStatus->GetDispState(DISP_NOTICE))    // 우상단 예고가 송출 상태가 아니라면 연령페이지의 위치로 갱신한다.
							{
								if (pDlg->m_pHDdaVinci->GetSceneName(NORMAL_PAGE_NUMBER) != BLANK_STRING)  // 지금현재 크게 의미가 없다
								{
									pAgeObject->SetPositionByAbs(pDlg->m_nAgePosX + nOffsetX, pDlg->m_nAgePosY + nOffsetY);
								}
								else
								{
									pAgeObject->SetPositionByAbs(pDlg->m_nDefaultAgePosX + nOffsetX, pDlg->m_nDefaultAgePosY + nOffsetY);
								}
							}
							else
							{
								pAgeObject->SetPositionByAbs(pDlg->m_nDefaultAgePosX + nOffsetX, pDlg->m_nDefaultAgePosY + nOffsetY);
							}
						}

						bool bAgeShow = ((pDlg->m_pStatus->m_bAgeStatus && pDlg->m_nAgeSelect != AGE_ALL) || (pDlg->m_nAgeSelect == AGE_19));
						
						if (bAgeShow)
						{
							switch (pDlg->m_nAgeSelect)
							{
							case AGE_ALL:   pAgeObject->Replace(GetImageDir() + _T("7세.png"), 1); break;
							case AGE_7:	    pAgeObject->Replace(GetImageDir() + _T("7세.png"), 1); break;
							case AGE_12:	pAgeObject->Replace(GetImageDir() + _T("12세.png"), 1); break;
							case AGE_15:	pAgeObject->Replace(GetImageDir() + _T("15세.png"), 1); break;
							case AGE_19:    pAgeObject->Replace(GetImageDir() + _T("19세.png"), 1); break;
							}
						}

						pDlg->m_pHDdaVinci->GetScene(AGE_PAGE_NUMBER)->GetCGXLayer(strLayerAlias[0])->SetShow(bAgeShow);

						pDlg->m_pHDdaVinci->GetScene(AGE_PAGE_NUMBER)->GetCGXLayer(strLayerAlias[0])->Prepare();

						if (frameIdx == frameLength - 1)
						{
							pDlg->m_pHDdaVinci->GotoEx(AGE_PAGE_NUMBER, totalidx);
						}

					}

				}
			}
		}
	}

	return 0;
}

void CNotice2018Dlg::OnBnClickedCheckDispAge()
{
	GetDlgItem(IDC_CHECK_DISP_AGE)->EnableWindow(FALSE);

	if (!m_pStatus->GetDispState(DISP_AGE))
	{
		m_pStatus->SetDispStateForPage(DISP_AGE, TRUE, AGE_PAGE_NUMBER);
#ifdef _USE_DISP_THREAD_
		AfxBeginThread(DispAgeThread, this);
#else
		m_tAgeStart = CTime::GetCurrentTime();
		m_bPrevAgeStatus = FALSE;
		m_bAgeFirstRun = FALSE;
		m_nAgePrevTotalSeconds = -1;

		DispAgeTimer();
		
		SetTimer(ID_TIMER_DISPLAY_AGE, 500, NULL);

#endif

		m_pHDdaVinci->SetPageHandler(this, CNotice2018Dlg::Handler);

		DisplayAge();

		if (m_bAutoDisplay)
		{
			// 2018년 6월 18일 김호기가 고친부분 시작
			if (m_nAgeSelect != AGE_ALL)
			{
#ifndef _FAST_TEST_
				SetTimer(ID_TIMER_AUTO_DISPLAY_NOTICE, 40000, NULL); //연령 고지 버튼 누른후 40초 후 우상단 자동 송출
#else
				SetTimer(ID_TIMER_AUTO_DISPLAY_NOTICE, 4, NULL); //연령 고지 버튼 누른후 4초 후 우상단 자동 송출
#endif
			}
			else
			{
				SetTimer(ID_TIMER_AUTO_DISPLAY_NOTICE, 10, NULL);  // ALL 이면 바로 우상단 송출 시작
			}
		}
	}
	else
	{
		m_pStatus->SetDispStateForPage(DISP_AGE, FALSE, AGE_PAGE_NUMBER); // 쓰레드가 종료된다.
		SendMessage(WM_AGE_PLAY_COMPLETE, 0, 0);
	}
	UpdateData(FALSE);
	GetDlgItem(IDC_CHECK_DISP_AGE)->EnableWindow(TRUE);

}


void CNotice2018Dlg::GetAgePos(void)
{
	if (!CFileUtils::ExistFile(GetMirDir() + CString(_T("연령.fpg"))))
	{
		PrintLog(_T("연령.fpg가 없습니다!!!"));
		return;
	}

	m_pHDdaVinci->Open(GetMirDir() + CString(_T("연령.fpg")), 1, AGE_PAGE_NUMBER);

	CCGXObject* pAgeObject = m_pHDdaVinci->GetCGXObject(_AGE_ALIAS_, AGE_PAGE_NUMBER);

	pAgeObject->GetPosition(&m_nDefaultAgePosX, &m_nDefaultAgePosY);
	pAgeObject->GetPosition(&m_nAgePosX, &m_nAgePosY);


}

void CNotice2018Dlg::DisplayAge()
{
	INT nOffsetX = (m_pStatus->m_bUseOffset) ? m_pStatus->m_nPosOffsetX : 0;
	INT nOffsetY = (m_pStatus->m_bUseOffset) ? m_pStatus->m_nPosOffsetY : 0;
 
	if (!CFileUtils::ExistFile(GetMirDir() + CString(_T("연령.fpg"))))
	{
		PrintLog(_T("연령.fpg가 없습니다!!!"));
		return;
	}

	m_pHDdaVinci->Open(GetMirDir() + CString(_T("연령.fpg")), 1, AGE_PAGE_NUMBER);


	CCGXObject* pAgeObject = m_pHDdaVinci->GetCGXObject(_AGE_ALIAS_, AGE_PAGE_NUMBER);

	if (pAgeObject == NULL)
	{
		PrintLog(_T("연령 Alias가 없습니다!!!"));
		return;
	}


	if (m_pHDdaVinci->IsTransmitting(NORMAL_PAGE_NUMBER))
	{
		pAgeObject->SetPositionByAbs(m_nAgePosX + nOffsetX, m_nAgePosY + nOffsetY);
	}
	else
	{
		if (m_pStatus->GetDispState(DISP_NOTICE))    // 우상단 예고가 송출 상태가 아니라면 연령페이지의 위치로 갱신한다.
		{
			if (m_pHDdaVinci->GetSceneName(NORMAL_PAGE_NUMBER) != BLANK_STRING)  // 지금현재 크게 의미가 없다
			{
				pAgeObject->SetPositionByAbs(m_nAgePosX + nOffsetX, m_nAgePosY + nOffsetY);
			}
			else
			{
				pAgeObject->SetPositionByAbs(m_nDefaultAgePosX + nOffsetX, m_nDefaultAgePosY + nOffsetY);
			}
		}
		else
		{
			pAgeObject->SetPositionByAbs(m_nDefaultAgePosX + nOffsetX, m_nDefaultAgePosY + nOffsetY);
		}
	}
 
	switch (m_nAgeSelect)
	{
	case AGE_ALL: pAgeObject->Replace(GetImageDir() + _T("7세.png"), 1); break;
	case AGE_7:	    pAgeObject->Replace(GetImageDir() + _T("7세.png"), 1); break;
	case AGE_12:	pAgeObject->Replace(GetImageDir() + _T("12세.png"), 1); break;
	case AGE_15:	pAgeObject->Replace(GetImageDir() + _T("15세.png"), 1); break;
	case AGE_19:  pAgeObject->Replace(GetImageDir() + _T("19세.png"), 1); break;
	}

	bool bAgeShow = ((m_pStatus->m_bAgeStatus && m_nAgeSelect != AGE_ALL) || (m_nAgeSelect == AGE_19));

	pAgeObject->SetShow(bAgeShow);
 
 	m_pHDdaVinci->OnAirSelf(AGE_PAGE_NUMBER);

}


void CNotice2018Dlg::OnBnClickedButtonClear()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	if (!GetDlgItem(IDC_BUTTON_CLEAR)->IsWindowEnabled()) return;

	GetDlgItem(IDC_BUTTON_CLEAR)->EnableWindow(FALSE);

	KillTimer(ID_TIMER_AUTO_DISPLAY_NOTICE);
#ifndef _USE_DISP_THREAD_
	KillTimer(ID_TIMER_DISPLAY_AGE);
	KillTimer(ID_TIMER_DISPLAY_LEFTUPLOGO);
	KillTimer(ID_TIMER_DISPLAY_NOTICE);
#endif

	m_pHDdaVinci->SetPageHandler(this, NULL);

	Sleep(100);


	for (int i = 0; i < MAX_SCENE_NUM; i++)
	{
		m_pHDdaVinci->TakeOut(i);

		while (m_pHDdaVinci->IsTransmitting(i))
		{
			Sleep(10);
		}
	}

   // One More Take Out
	for (int i = 0; i < MAX_SCENE_NUM; i++)
	{
		m_pHDdaVinci->TakeOut(i);

		while (m_pHDdaVinci->IsTransmitting(i))
		{
			Sleep(10);
		}
	}

	for (int i = 0; i < DISP_NUM; i++)
	{
		m_pStatus->m_bDispState[i] = FALSE;
	}

	m_GridAliasData.EnableWindow(TRUE);
	m_GridNoticeData.EnableWindow(TRUE);

	m_GridNoticeData.UpdateGridData(FALSE);
	m_GridAliasData.UpdateGridData(FALSE);


	PrintLog(_T("송출 일괄 아웃"));

	UpdateData(FALSE);
	GetDlgItem(IDC_BUTTON_CLEAR)->EnableWindow(TRUE);
}


void CNotice2018Dlg::OnBnClickedButtonLogClear()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_ListBoxLog.ResetContent();
	UpdateData(FALSE);
}


void CNotice2018Dlg::LoadImageResource(CString strFieldName)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	TCHAR szCurrentDirectory[MAX_PATH];
	::GetCurrentDirectory(MAX_PATH, szCurrentDirectory);

	// CCS 알리아스 판별
	static const LPCTSTR ccsAliases[] = {
		_T("CCS_A"), _T("CCS_B"), _T("CCS_C"), _T("CCS_D"), _T("CCS_E"),
		_T("CCS_F"), _T("CCS_G"), _T("CCS_H"), _T("CCS_I"), _T("CCS_J"),
		_T("시퀀스")
	};
	bool bIsCCS = false;
	for (auto alias : ccsAliases)
	{
		if (strFieldName.Trim() == alias) { bIsCCS = true; break; }
	}

	CImageImportDlg  dlg(TRUE);
	if (bIsCCS)
		dlg.m_pOFN->lpstrFilter = _T("CCS Format (*.ccs)\0*.ccs\0All Formats (*.*)\0*.*\0\0");
	else
		dlg.m_pOFN->lpstrFilter = _T("Image Format (*.tga *.png)\0*.tga;*.png\0TGA Format (*.tga)\0*.tga\0PNG Format (*.png)\0*.png\0All Formats (*.*)\0*.*\0\0");

	if (dlg.DoModal() == IDOK)
	{
		CString strFileName = dlg.GetPathName();

		if (strFieldName.Trim() != BLANK_STRING)
		{

			CNoticeData noticeData = m_GridAliasData.GetNoticeData();

			noticeData.SetValue(strFieldName, strFileName);

			m_GridAliasData.SetNoticeData(noticeData);
		}

	}
	::SetCurrentDirectory(szCurrentDirectory);
}

void CNotice2018Dlg::OnEnChangeEditRepeatCount()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strBuffer;
	GetDlgItemText(IDC_EDIT_REPEAT_COUNT, strBuffer);

	m_pStatus->m_nRepeatCount = min(max(GETINT(strBuffer), 1), INT_MAX);

	PrintLog(GETSTR(m_pStatus->m_nRepeatCount) + _T(" 회 반복 설정"));

	UpdateData(FALSE);
}

void CNotice2018Dlg::OnEnChangeEditLeftupRepeatCount()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	CString strBuffer;
	GetDlgItemText(IDC_EDIT_LEFTUP_REPEAT_COUNT, strBuffer);

	m_pStatus->m_nLeftUpRepeatCount = min(max(GETINT(strBuffer), 1), INT_MAX);

	PrintLog(_T("좌상단")+ GETSTR(m_pStatus->m_nLeftUpRepeatCount) + _T(" 회 반복 설정"));

	UpdateData(FALSE);

}

void CNotice2018Dlg::OnBnClickedButtonCountup()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strBuffer;
	GetDlgItemText(IDC_EDIT_REPEAT_COUNT, strBuffer);

	INT nBuffer = GETINT(strBuffer);

	nBuffer++;

	m_pStatus->m_nRepeatCount = min(max(nBuffer, 1), INT_MAX);

	PrintLog(GETSTR(m_pStatus->m_nRepeatCount) + _T(" 회 반복 설정"));

	UpdateData(FALSE);
}


void CNotice2018Dlg::OnBnClickedButtonCountdown()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strBuffer;
	GetDlgItemText(IDC_EDIT_REPEAT_COUNT, strBuffer);

	INT nBuffer = GETINT(strBuffer);

	nBuffer--;

	m_pStatus->m_nRepeatCount = min(max(nBuffer, 1), INT_MAX);

	PrintLog(GETSTR(m_pStatus->m_nRepeatCount) + _T(" 회 반복 설정"));

	UpdateData(FALSE);
}


void CNotice2018Dlg::OnBnClickedButtonLeftupCountup()
{
	// TODO: Add your control notification handler code here
	CString strBuffer;
	GetDlgItemText(IDC_EDIT_LEFTUP_REPEAT_COUNT, strBuffer);

	INT nBuffer = GETINT(strBuffer);

	nBuffer++;

	m_pStatus->m_nLeftUpRepeatCount = min(max(nBuffer, 1), INT_MAX);

	PrintLog(_T("좌상단")+ GETSTR(m_pStatus->m_nLeftUpRepeatCount) + _T(" 회 반복 설정"));

	UpdateData(FALSE);

}


void CNotice2018Dlg::OnBnClickedButtonLeftupCountdown()
{
	// TODO: Add your control notification handler code here
	CString strBuffer;
	GetDlgItemText(IDC_EDIT_LEFTUP_REPEAT_COUNT, strBuffer);

	INT nBuffer = GETINT(strBuffer);

	nBuffer--;

	m_pStatus->m_nLeftUpRepeatCount = min(max(nBuffer, 1), INT_MAX);

	PrintLog(_T("좌상단") + GETSTR(m_pStatus->m_nLeftUpRepeatCount) + _T(" 회 반복 설정"));

	UpdateData(FALSE);

}


void CNotice2018Dlg::OnBnClickedCheckUseOffset()
{
	// TODO: Add your control notification handler code here
	m_pStatus->m_bUseOffset = IsDlgButtonChecked(IDC_CHECK_USE_OFFSET);
	if (m_pStatus->m_bUseOffset)
	{
		PrintLog(_T("위치이동 체크"));
		m_btnUseOffset.SetColor(m_SelectButtonColor);
	}
	else
	{
		PrintLog(_T("위치이동 체크 해제"));
		m_btnUseOffset.SetColor(_COLOR_DEFAULT_);
	}

	Save(m_strTempFileName);

}

void CNotice2018Dlg::OnBnClickedRadioAgeAll()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nAgeSelect = AGE_ALL;
}

void CNotice2018Dlg::OnBnClickedRadioAge7()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nAgeSelect = AGE_7;
}

void CNotice2018Dlg::OnBnClickedRadioAge12()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nAgeSelect = AGE_12;
}

void CNotice2018Dlg::OnBnClickedRadioAge15()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nAgeSelect = AGE_15;
}

void CNotice2018Dlg::OnBnClickedRadioAge19()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_nAgeSelect = AGE_19;
}

void CNotice2018Dlg::OnBnClickedCheckDispLeftup()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (!SearchAndModifyFileName(m_pStatus->m_strLeftUpLogoFileName,GetMirLeftUpLogoDir()))
	{
		PrintLog(_T("좌상단 FPG파일이 없습니다."),TRUE,_T("파일오류"));
		UpdateData(FALSE);
		return;
	}

	GetDlgItem(IDC_CHECK_DISP_LEFTUP)->EnableWindow(FALSE);
	if (!m_pStatus->GetDispState(DISP_LEFTUPSIDE))
	{	
		m_pStatus->SetDispStateForPage(DISP_LEFTUPSIDE, TRUE, LEFTUPSIDE_PAGE_NUMBER);
#ifdef _USE_DISP_THREAD_
		AfxBeginThread(DispLeftUpLogoThread, this);
#else
		m_nLeftUpCurCounter = 1;
		DispLeftUpLogo();
		SetTimer(ID_TIMER_DISPLAY_LEFTUPLOGO, 500, NULL);
#endif
	}
	else
	{
		KillTimer(ID_TIMER_DISPLAY_LEFTUPLOGO);
		m_pHDdaVinci->TakeOut(LEFTUPSIDE_PAGE_NUMBER);
		m_pStatus->SetDispStateForPage(DISP_LEFTUPSIDE, FALSE, LEFTUPSIDE_PAGE_NUMBER);
		PrintLog(_T("좌상단 아웃"));

	}
	UpdateData(FALSE);
	GetDlgItem(IDC_CHECK_DISP_LEFTUP)->EnableWindow(TRUE);
}

void CNotice2018Dlg::DispLeftUpLogo(void)
{

	m_pHDdaVinci->TakeOut(LEFTUPSIDE_PAGE_NUMBER);

	while (m_pHDdaVinci->IsTransmitting(LEFTUPSIDE_PAGE_NUMBER))
	{
		Sleep(10);
	}

	m_pHDdaVinci->Open(m_pStatus->m_strLeftUpLogoFileName, 1, LEFTUPSIDE_PAGE_NUMBER);
	
	m_pHDdaVinci->TakeInEx(LEFTUPSIDE_PAGE_NUMBER);
		
	PrintLog(_T("좌상단 ") + GETSTR(m_nLeftUpCurCounter) + _T("번째 송출 완료"));
}

void CNotice2018Dlg::OnBnClickedCheckDispKbsLogo()
{
	// TODO: Add your control notification handler code here
	if (!SearchAndModifyFileName(m_pStatus->m_strKBSLogoFileName, GetMirKBSLogoDir()))
	{
		PrintLog(_T("KBS LOGO FPG파일이 없습니다."), TRUE, _T("파일오류"));
		UpdateData(FALSE);
		return;
	}

	GetDlgItem(IDC_CHECK_DISP_KBS_LOGO)->EnableWindow(FALSE);

	if (!m_pStatus->GetDispState(DISP_KBS_LOGO))
	{
		m_pStatus->SetDispStateForPage(DISP_KBS_LOGO, TRUE, KBS_LOGO_PAGE_NUMBER);
#ifdef _USE_DISP_THREAD_
		AfxBeginThread(DispKBSLogoThread, this);
#else		
		DispKBSLogo();
		SetTimer(ID_TIMER_DISPLAY_KBS_LOGO, 500, NULL);
		PrintLog(_T("KBS LOGO 송출"));
#endif
	}
	else
	{
		KillTimer(ID_TIMER_DISPLAY_KBS_LOGO);
		m_pHDdaVinci->TakeOut(KBS_LOGO_PAGE_NUMBER);
		m_pStatus->SetDispStateForPage(DISP_LEFTUPSIDE, FALSE, KBS_LOGO_PAGE_NUMBER);
		PrintLog(_T("KBS LOGO 아웃"));
	}

	UpdateData(FALSE);
	GetDlgItem(IDC_CHECK_DISP_KBS_LOGO)->EnableWindow(TRUE);
}


void CNotice2018Dlg::DispKBSLogo(void)
{
	m_pHDdaVinci->Open(m_pStatus->m_strKBSLogoFileName, 1, KBS_LOGO_PAGE_NUMBER);

	m_pHDdaVinci->TakeInEx(KBS_LOGO_PAGE_NUMBER);
}

UINT CNotice2018Dlg::DispKBSLogoThread(LPVOID lpvoid)
{

	CNotice2018Dlg* pDlg = reinterpret_cast<CNotice2018Dlg*>(lpvoid);

	CStatus* pStatus = pDlg->m_pStatus;

	do
	{
		while (pDlg->m_pHDdaVinci->IsTransmitting(KBS_LOGO_PAGE_NUMBER))
		{
			Sleep(10);
		}

		pDlg->m_pHDdaVinci->Open(pStatus->m_strKBSLogoFileName, 1, KBS_LOGO_PAGE_NUMBER);

		pDlg->m_pHDdaVinci->TakeInEx(KBS_LOGO_PAGE_NUMBER);

		while (pDlg->m_pHDdaVinci->IsTransmitting(KBS_LOGO_PAGE_NUMBER))
		{
			Sleep(10);
		}
  
	} while (pStatus->GetDispState(DISP_KBS_LOGO));

	return 0;
}


UINT CNotice2018Dlg::DispLeftUpLogoThread(LPVOID lpvoid)
{

	CNotice2018Dlg* pDlg = reinterpret_cast<CNotice2018Dlg*>(lpvoid);

	CStatus* pStatus = pDlg->m_pStatus;

	pDlg->m_nLeftUpCurCounter = 1;

	do 
	{
		pDlg->m_pHDdaVinci->TakeOut(LEFTUPSIDE_PAGE_NUMBER);

		while (pDlg->m_pHDdaVinci->IsTransmitting(LEFTUPSIDE_PAGE_NUMBER))
		{
			Sleep(10);
		}

		pDlg->m_pHDdaVinci->Open(pStatus->m_strLeftUpLogoFileName, 1, LEFTUPSIDE_PAGE_NUMBER);

		pDlg->m_pHDdaVinci->TakeInEx(LEFTUPSIDE_PAGE_NUMBER);

		while (pDlg->m_pHDdaVinci->IsTransmitting(LEFTUPSIDE_PAGE_NUMBER))
		{
			Sleep(10);
		}
		

		pDlg->PrintLog(_T("좌상단 ") + GETSTR(pDlg->m_nLeftUpCurCounter) + _T("번째 송출 완료"));

		pDlg->SetDlgItemText(IDC_STATIC_LEFTUP_ITERATION, GETSTR(pDlg->m_nLeftUpCurCounter));

		pDlg->m_nLeftUpCurCounter++;

	} while (pStatus->GetDispState(DISP_LEFTUPSIDE) && pDlg->m_nLeftUpCurCounter <= pStatus->m_nLeftUpRepeatCount);

	pDlg->m_nLeftUpCurCounter = 1;

	return 0;
}


void CNotice2018Dlg::OnBnClickedButtonLoadFpg()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_pComboTemplate2->ResetContent();

	CFileFind FileFinder;

	// start working for files
	BOOL bWorking = FileFinder.FindFile(GetMirLeftUpLogoDir() + _T("*.fpg"));

	while (bWorking)
	{
		bWorking = FileFinder.FindNextFile();

		if (!FileFinder.IsDirectory())
		{
			m_pComboTemplate2->AddString(CFileUtils::ExtractFileName(FileFinder.GetFilePath()));
		}

	}
	FileFinder.Close();

	PrintLog(_T("좌상단 폴더 로드"));

	UpdateData(FALSE);
}


void CNotice2018Dlg::OnBnClickedButtonReloadKbsLogoFpg()
{
	// TODO: Add your control notification handler code here
	m_pComboKBSLogoTemplate->ResetContent();

	CFileFind FileFinder;

	// start working for files
	BOOL bWorking = FileFinder.FindFile(GetMirKBSLogoDir() + _T("*.fpg"));

	while (bWorking)
	{
		bWorking = FileFinder.FindNextFile();

		if (!FileFinder.IsDirectory())
		{
			m_pComboKBSLogoTemplate->AddString(CFileUtils::ExtractFileName(FileFinder.GetFilePath()));
		}

	}
	FileFinder.Close();

	PrintLog(_T("KBS LOGO 폴더 로드"));

	UpdateData(FALSE);

}


void CNotice2018Dlg::OnCbnSelchangeComboTemplate2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CString strBuffer;
	int n = m_pComboTemplate2->GetCurSel();
	if (n != CB_ERR)
	{
		m_pComboTemplate2->GetLBText(n, strBuffer);
		m_pStatus->m_strLeftUpLogoFileName = GetMirLeftUpLogoDir() + strBuffer;
	}
	UpdateData(FALSE);
}


void CNotice2018Dlg::OnCbnSelchangeComboKbsLogoTemplate()
{
	// TODO: Add your control notification handler code here
	CString strBuffer;
	int n = m_pComboKBSLogoTemplate->GetCurSel();
	if (n != CB_ERR)
	{
		m_pComboKBSLogoTemplate->GetLBText(n, strBuffer);
		m_pStatus->m_strKBSLogoFileName = GetMirKBSLogoDir() + strBuffer;
	}
	UpdateData(FALSE);

}

void CNotice2018Dlg::OnBnClickedCheckAutoDisplay()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_bAutoDisplay = IsDlgButtonChecked(IDC_CHECK_AUTO_DISPLAY);
}

void CNotice2018Dlg::OnBnClickedButtonLeftupClean()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	m_pStatus->m_strLeftUpLogoFileName = BLANK_STRING;

	UpdateData(FALSE);
}

BOOL CNotice2018Dlg::LoadRecentFile(CString strFileName)
{
	if (!SearchAndModifyFileName(strFileName,GetDataDir()))
	{
		PrintLog(strFileName + _T("파일이 존재하지 않습니다"),TRUE,CString(_T("오류발생")));
		return FALSE;
	}
		

	if (!Load(strFileName))	
	{
		PrintLog(strFileName + _T("파일 읽기에 실패하였습니다."), TRUE, CString(_T("오류발생")));
		return FALSE;
	}
	
	m_strNoticeFileName = strFileName;

	CancelShadowThread();   // 로딩 시 Shadow 취소

	m_GridNoticeData.UpdateGridData(FALSE);

	// 첫 번째 행의 템플릿으로 Preview 갱신
	if (m_pStatus->m_pNoticeDataList->Size() > 0)
		ReCallAliasGrid(0);

	SetWindowText(_PROGRAM_TITLE_ + m_strNoticeFileName);
	UpdateData(FALSE);

	PrintLog(strFileName + _T("을 정상적으로 읽어 들였습니다"));

	return TRUE;
}


void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile(int nRecent)
{
	if (GetKeyState(VK_CONTROL) < 0 && m_pStatus->m_strRecentFileName[nRecent] == BLANK_STRING)
	{
		SetRecentFile(nRecent);
	}
	else if(GetKeyState(VK_SHIFT) < 0 && m_pStatus->m_strRecentFileName[nRecent] != BLANK_STRING)
	{
		ResetSetRecentFile(nRecent);
	}
	else
	{
		LoadRecentFile(m_pStatus->m_strRecentFileName[nRecent]);
	}
}


BOOL CNotice2018Dlg::SearchAndModifyFileName(CString& strFileName,CString strPath)
{
	CString strModifyFileName;

	if (!CFileUtils::ExistFile(strFileName))
	{
		strModifyFileName = strPath + CFileUtils::ExtractFileName(strFileName);

		if (!CFileUtils::ExistFile(strModifyFileName))
		{
			return FALSE;
		}
		else
		{
			strFileName = strModifyFileName;
		}
	}

	return TRUE;
}

void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile1()
{
	// TODO: Add your control notification handler code here
	OnBnClickedButtonLoadRecentFile(0);
}

void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile2()
{
	// TODO: Add your control notification handler code here
	OnBnClickedButtonLoadRecentFile(1);
}

void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile3()
{
	// TODO: Add your control notification handler code here
	OnBnClickedButtonLoadRecentFile(2);

}

void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile4()
{
	// TODO: Add your control notification handler code here
	OnBnClickedButtonLoadRecentFile(3);	
}

void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile5()
{
	// TODO: Add your control notification handler code here
	OnBnClickedButtonLoadRecentFile(4);
}

void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile6()
{
	// TODO: Add your control notification handler code here
	OnBnClickedButtonLoadRecentFile(5);
}

void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile7()
{
	// TODO: Add your control notification handler code here
	OnBnClickedButtonLoadRecentFile(6);
}

void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile8()
{
	// TODO: Add your control notification handler code here
	OnBnClickedButtonLoadRecentFile(7);
}

void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile9()
{
	// TODO: Add your control notification handler code here
	OnBnClickedButtonLoadRecentFile(8);
}

void CNotice2018Dlg::OnBnClickedButtonLoadRecentFile10()
{
	// TODO: Add your control notification handler code here
	OnBnClickedButtonLoadRecentFile(9);
}

void CNotice2018Dlg::SetRecentFile(int nRecent)
{
	// TODO: Add your control notification handler code here
	CString strFileName;
	
#ifndef _WIN64
	CImageImportDlg dlg(TRUE, FALSE, _T("NT3"), m_strNoticeFileName);
#else
	CFileDialog dlg(TRUE, m_strNoticeFileName);
#endif

	dlg.m_pOFN->lpstrDefExt = _T("NT3");
	dlg.m_pOFN->lpstrFilter = _T("Notice3 Files(*.Nt3)\0*.Nt3\0All Files(*.*)\0*.*\0\0");

	if (dlg.DoModal() == IDOK)
	{ 
		strFileName = dlg.GetPathName();

		BOOL bFound = FALSE;
		for (int i = 0; i < _MAX_RECENT_FILES_NUM_; i++)
		{
			if (i == nRecent) continue;

			if (m_pStatus->m_strRecentFileName[i] == strFileName)
			{
				PrintLog(_T("이미 할당된 파일입니다."), TRUE);
				return;
			}
		}

		if (Load(strFileName))
		{
			m_strNoticeFileName = strFileName;
			m_pStatus->m_strRecentFileName[nRecent] = strFileName;
		}
	}

	m_GridNoticeData.UpdateGridData(FALSE);

	SetWindowText(_PROGRAM_TITLE_ + m_strNoticeFileName);
	UpdateData(FALSE);

}

void CNotice2018Dlg::ResetSetRecentFile(int nRecent)
{
	// TODO: Add your control notification handler code here

	int nResult = AfxMessageBox(_T("할당된 파일을 삭제하시겠습니까 ?"), MB_YESNO);

	if (nResult == IDYES)
	{
		m_pStatus->m_strRecentFileName[nRecent] = BLANK_STRING;
		UpdateData(FALSE);
	}
}

void CNotice2018Dlg::OnEnChangeEditLiveXOffset()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here

}

void CNotice2018Dlg::OnEnChangeEditLiveYOffset()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	
}
void CNotice2018Dlg::OnEnChangeEditPosXOffset()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	CString strData;

	GetDlgItem(IDC_EDIT_POS_X_OFFSET)->GetWindowText(strData);
	if (IsNumberString(strData))                    // 숫자일때만 데이터를 업데이트한다.
	{
		m_pStatus->m_nPosOffsetX = GETINT(strData);
	}
	else
	{
		PrintLog(_T("숫자를 다시 입력하세요!"), TRUE);
	}
}


void CNotice2018Dlg::OnEnChangeEditPosYOffset()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	CString strData;
	GetDlgItem(IDC_EDIT_POS_Y_OFFSET)->GetWindowText(strData);
	if (IsNumberString(strData))                    // 숫자일때만 데이터를 업데이트한다.
	{
		m_pStatus->m_nPosOffsetY = GETINT(strData);
	}
	else
	{
		PrintLog(_T("숫자를 다시 입력하세요!"), TRUE);
	}
}

void CNotice2018Dlg::OnBnClickedButtonYOffsetUp()
{
	// TODO: Add your control notification handler code here
	m_pStatus->m_nPosOffsetY--;

	SetDlgItemText(IDC_EDIT_POS_Y_OFFSET, GETSTR(m_pStatus->m_nPosOffsetY));

}


void CNotice2018Dlg::OnBnClickedButtonYOffsetDown()
{
	// TODO: Add your control notification handler code here
	m_pStatus->m_nPosOffsetY++;

	SetDlgItemText(IDC_EDIT_POS_Y_OFFSET, GETSTR(m_pStatus->m_nPosOffsetY));
}


void CNotice2018Dlg::OnBnClickedButtonXOffsetLeft()
{
	// TODO: Add your control notification handler code here				
	m_pStatus->m_nPosOffsetX--;

	SetDlgItemText(IDC_EDIT_POS_X_OFFSET, GETSTR(m_pStatus->m_nPosOffsetX));
}


void CNotice2018Dlg::OnBnClickedButtonYOffsetRight()
{
	m_pStatus->m_nPosOffsetX++;

	SetDlgItemText(IDC_EDIT_POS_X_OFFSET, GETSTR(m_pStatus->m_nPosOffsetX));
	// TODO: Add your control notification handler code here
}


void CNotice2018Dlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default

	WriteStatusBar_MousePos(point);

	CDialogEx::OnMouseMove(nFlags, point);
}


void CNotice2018Dlg::OnBnClickedButtonOpenLogFile()
{
	// TODO: Add your control notification handler code here
	CTime time = CTime::GetCurrentTime();
	CString strFileName = GetLogDir() + _T("LOG_") + time.Format(_T("%Y_%m_%d")) + _T(".Log");

	if (CFileUtils::ExistFile(strFileName))
	{
		ShellExecute(NULL, _T("open"), strFileName, NULL, NULL, SW_SHOW);
	}
	else
	{
		PrintLog(strFileName + _T(" 로그 파일을 찾을 수가 없습니다!!!"), TRUE, _T("알림"));
	}
}


void CNotice2018Dlg::OnBnClickedButtonOpenLogFolder()
{
	// TODO: Add your control notification handler code here
	ShellExecute(NULL, _T("explore"), NULL, NULL, GetLogDir().GetBuffer(), SW_SHOW);
}
