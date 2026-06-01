
// Notice2018Dlg.h : 헤더 파일
//

#pragma once
#include "NoticeData.h"
#include "afxwin.h"
#include "NoticeDataGrid.h"
#include "AliasDataGrid.h"


// CNotice2018Dlg 대화 상자

//#define _USE_DISP_THREAD_
//#define _FAST_TEST_
#define _PRINT_LOG_
#define _AGE_PRINT_LOG_
//#define _DEBUG_CCS_EFFECT_


class CNotice2018Dlg : public CDialogEx
{
// 생성입니다.
public:
	CNotice2018Dlg(CWnd* pParent = NULL);	// 표준 생성자입니다.

// 대화 상자 데이터입니다.
	enum { IDD = IDD_NOTICE2018_DIALOG };

	CSuperInOutButton m_btnSuperInOut;


	XStatusBar m_statusBar;

	LOGFONT lfDefault_StatusBarFont;
	LOGFONT lfBold_StatusBarFont;

	

	CButtonST m_btnDispNotice;
	CButtonST m_btnApply;
	CButtonST m_btnDispAge;
	CButtonST m_btnDispLeftUp;
	CButtonST m_btnDispKBSLogo;

	CButtonST m_btnUseOffset;

	CButtonST m_btnRecentFiles[_MAX_RECENT_FILES_NUM_];

	COLORREF m_UnSelectButtonColor;
	COLORREF m_SelectButtonColor;

	CPreviewStatic m_PreviewStatic;

	BOOL m_bAutoDisplay;

	INT m_nAgeSelect;

	CString m_strNoticeFileName;
	CString m_strTempFileName;

	BOOL m_bDispBlankString;

	CStringList* m_pAliasStringList;
	CStringList* m_pLayerAliasStringList;



	CNoticeDataGrid m_GridNoticeData;
	CAliasDataGrid m_GridAliasData;

	CComboBox* m_pComboTemplate;
	CComboBox* m_pComboTemplate2;
	CComboBox* m_pComboKBSLogoTemplate;

	INT m_nRowBuffer;
	INT m_nColBuffer;

	CListBox m_ListBoxLog;


	CHDdaVinci* m_pHDdaVinci;
	CStatus*   m_pStatus;

	INT m_nCurCounter;
	int m_nLeftUpCurCounter;
	int m_nLogCount;

	// //Live 중인지 체크
	BOOL m_bLive;	// CStatus m_bUseOffset으로 대체되었음 2020년 8월 18일 작업하였음 이전 파일 호환성을 위해 남겨두었음 
	int  m_nAgePosX;
	int  m_nAgePosY;

	int m_nDefaultAgePosX;
	int m_nDefaultAgePosY;

	bool m_bNeedAgeRefresh;

	CString m_strCurAliasFieldName;

	BOOL m_bPrevAgeStatus;
	CTime m_tAgeStart;
	BOOL m_bAgeFirstRun;
	int m_nAgePrevTotalSeconds;

	BOOL m_bPrevOnAir;
	BOOL m_bPrevSuperIn;

	CTime m_tOnAirStart;          // OnAir 시작 시각
	BOOL  m_bOnAirElapsedRunning; // 경과 시계 동작 중 여부

	// Double Buffering Shadow 상태
	volatile BOOL m_bShadowReady;
	int m_nShadowPreparedRow;
	HANDLE m_hShadowCompleteEvent;
	volatile BOOL m_bShadowCSSInProgress;
	volatile BOOL m_bShadowCancelled;

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.

public:
	void InitControls(void);

	bool InitStatusBar(void);
	void WriteStatusBar_FileName(CString strFileName);
	void WriteStatusBar_OnAir(void);
	void WriteStatusBar_SuperInOut(void);
	void WriteStatusBar_MousePos(CPoint pt);
	void WriteStatusBar_Time(void);
	void WriteStatusBar_BuildTime(void);
	void SetStautsBar_PaneColor(INT nID, COLORREF clrText, COLORREF clrBack);

	CString GetBuildTime(void);
	void PrintLog(CString strLog, BOOL bUseMessageBox = FALSE, CString strTitle = BLANK_STRING);
	static void TimedMessageBox(HWND hWnd, CString strTitle, CString strMessage, UINT uiTime, UINT nFlags = MB_OK, UINT defaultReturn = IDOK, BOOL bShowStatus = FALSE);
	static UINT DispLeftUpLogoThread(LPVOID lpvoid);
	static UINT DispKBSLogoThread(LPVOID lpvoid);
	void DispLeftUpLogo(void);
	void DispKBSLogo(void);

	
	bool DispNotice_New(int nRow);
	static UINT DispNoticeThread(LPVOID lpvoid);
	static UINT ShadowLoadThread(LPVOID lpvoid);
	void PrepareShadowNotice(int nNextRow);
	void CancelShadowThread(void);

	CString GetTemplateCCSSuffix(const CString& strTemplateFileName);
	void DispNotice_CCS1(CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);
	void DispNotice_CCS1_Single(const CString& strCCSAlias, const CString& strTRAlias, const CString& strImgEffAlias, const CString& strTimeEffAlias, CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);
	void DispNotice_CCS2(CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);
	void DispNotice_CCS2_Single(const CString& strCCSAlias, const CString& strTRAlias, const CString& strImgEffAlias, const CString& strTimeLineEffAlias, CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);
	void DispNotice_CCS3(CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);
	void DispNotice_CCS3_Single(const CString& strCCSAlias, const CString& strTRAlias, const CString& strImgEffAlias, const CString& strTimeEffAlias, CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);
	void DispNotice_CCS4(CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);
	void DispNotice_CCS4_Single(const CString& strCCSAlias, const CString& strTRAlias, const CString& strImgEffAlias, const CString& strTimeEffAlias, CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);
	void DispNotice_CCS5(CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);
	void DispNotice_CCS5_Single(const CString& strCCSAlias, const CString& strTRAlias, const CString& strImgEffAlias, const CString& strTimeEffAlias, CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);
	void DispNotice_CCSGeneric(CNoticeData& noticeData, int nPage = NORMAL_PAGE_NUMBER);

	bool DispNoticeTimer(bool bNeedUpdateData = true);
	void TakeOutNoticeTimer(bool bNeedUpdateData = true);
	
	void GetAgePos(void);
	void DisplayAge(void);
	static UINT DispAgeThread(LPVOID lpvoid);
	void DispAgeTimer(void);

	static int Handler(LPVOID me, CString strLayer, int effectNo, int frameIdx, int frameLength, int totalidx, int reversetotalidx, float* in, int* out, LPVOID pAgent);

	void SetUpGrids(void);
	BOOL UpdateData(BOOL bSavAndValidate);
	void DlgItemSetFont(void);
	void DrawPreview(CString strFpgFileName);
	void ReCallAliasGrid(INT nRow);

	void Serialize(CArchive& ar);
	BOOL Save(CString strFileName);
	BOOL Load(CString strFileName);
	BOOL LoadRecentFile(CString strFileName);
	BOOL IsExistRecentFile(CString strFileName);
	void UpdateRecentFiles(void);
	void LoadImageResource(CString strFieldName);
	void SetRecentFile(int nRecent);
	void ResetSetRecentFile(int nRecent);
	void OnBnClickedButtonLoadRecentFile(int nRecent);

	BOOL SearchAndModifyFileName(CString& strFileName,CString strPath); // strFileName이 없으면 strPath에서 다시한번 찾아서 파일의 이름을 리턴한다. strPath에서도 못찾으면 FALSE를 리턴한다.

// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()

public:
	afx_msg LRESULT OnAreYouMe(WPARAM, LPARAM);
	afx_msg LRESULT OnGridEditFinish(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnGridLButtonClicked(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnSuperInOut(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnHDdaVinciClear(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnUpdateData(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnNoticeListPlayComplete(WPARAM wParam = 0, LPARAM lParam = 0);
	afx_msg LRESULT OnAgePlayComplete(WPARAM wParam = 0, LPARAM lParam = 0);

	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnDestroy();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	

	afx_msg void OnBnClickedButtonSave();
	afx_msg void OnBnClickedButtonSaveas();
	afx_msg void OnBnClickedButtonLoad();
	afx_msg void OnBnClickedButtonLoadresent();
	afx_msg void OnCbnSelchangeComboTemplate();
	afx_msg void OnBnClickedButtonReloadScrollTemplate();
	afx_msg void OnBnClickedButtonApply();
	afx_msg void OnBnClickedButtonUp();
	afx_msg void OnBnClickedButtonDown();
	afx_msg void OnBnClickedCheckDispNotice();
	afx_msg void OnBnClickedButtonFix();
	afx_msg void OnBnClickedCheckDispAge();
	afx_msg void OnBnClickedButtonClear();
	afx_msg void OnBnClickedButtonLogClear();
	afx_msg void OnEnChangeEditRepeatCount();
	afx_msg void OnBnClickedButtonCountup();
	afx_msg void OnBnClickedButtonCountdown();
	afx_msg void OnBnClickedCheckLive();

	afx_msg void OnBnClickedRadioAgeAll();
	afx_msg void OnBnClickedRadioAge7();
	afx_msg void OnBnClickedRadioAge12();
	afx_msg void OnBnClickedRadioAge15();
	afx_msg void OnBnClickedRadioAge19();
	afx_msg void OnBnClickedCheckDispLeftup();
	afx_msg void OnBnClickedButtonLoadFpg();
	afx_msg void OnCbnSelchangeComboTemplate2();
	afx_msg void OnBnClickedCheckAutoDisplay();
	afx_msg void OnBnClickedButtonLeftupClean();
	afx_msg void OnBnClickedButtonLoadRecentFile1();
	afx_msg void OnBnClickedButtonLoadRecentFile2();
	afx_msg void OnBnClickedButtonLoadRecentFile3();
	afx_msg void OnBnClickedButtonLoadRecentFile4();
	afx_msg void OnBnClickedButtonLoadRecentFile5();
	afx_msg void OnBnClickedButtonLoadRecentFile6();
	afx_msg void OnBnClickedButtonLoadRecentFile7();
	afx_msg void OnBnClickedButtonLoadRecentFile8();
	afx_msg void OnBnClickedButtonLoadRecentFile9();
	afx_msg void OnBnClickedButtonLoadRecentFile10();

	afx_msg void OnEnChangeEditLiveXOffset();
	afx_msg void OnEnChangeEditLiveYOffset();
	afx_msg void OnEnChangeEditLeftupRepeatCount();
	afx_msg void OnBnClickedButtonLeftupCountup();
	afx_msg void OnBnClickedButtonLeftupCountdown();
	afx_msg void OnClose();
	afx_msg void OnBnClickedCheckDispKbsLogo();
	afx_msg void OnCbnSelchangeComboKbsLogoTemplate();
	afx_msg void OnBnClickedButtonReloadKbsLogoFpg();
	afx_msg void OnBnClickedCheckUseOffset();
	afx_msg void OnEnChangeEditPosXOffset();
	afx_msg void OnEnChangeEditPosYOffset();
	afx_msg void OnBnClickedButtonYOffsetUp();
	afx_msg void OnBnClickedButtonYOffsetDown();
	afx_msg void OnBnClickedButtonXOffsetLeft();
	afx_msg void OnBnClickedButtonYOffsetRight();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnBnClickedButtonOpenLogFile();
	afx_msg void OnBnClickedButtonOpenLogFolder();
};
