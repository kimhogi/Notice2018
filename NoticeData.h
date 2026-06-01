#pragma once

#define  POPUP_MENU_SORT_NAME_ASC      7010
#define  POPUP_MENU_SORT_NAME_DES      7011
#define  POPUP_MENU_SORT_ACCOUNT_ASC   7012
#define  POPUP_MENU_SORT_ACCOUNT_DES   7013


#define _MAX_RECENT_FILES_NUM_  10 

#define DEFAULT_TIME_SERVER _T("time1.daum.net")						 
	   
#define NOTICE_CLIPBOARD_DATA _T("Notice 0.1 Clipboard Data")

const UINT CF_NOTICE = CLIPFORMAT(::RegisterClipboardFormat(_T("NOTICE_CLIPBOARD_DATA")));


#ifdef _WIN64
#define _PROGRAM_TITLE_ _T("KBS Notice CSS 2026 : ")
#else
#define _PROGRAM_TITLE_ _T("KBS Notice CSS 2026(x86) : ")
#endif 




#define ID_NOTICEDATALIST      _T("Notice Data List")
// #define ID_ALIASDATALIST       _T("Alias Data List")

#define _AGE_ALIAS_            CString(_T("연령"))  
#define _ARS_IMAGE_ALIAS_      CString(_T("ARS_Image"))  // ARS를 나타내는 이미지로 리플레이스는 하지 않고 위치조정만하기 때문에 예외로 빼내어 정의 다음에 시간있을때 다시 정리하는게 나을것 같음... 김호기
#define ID_ARS_TAG             _T("ARS")

#define EXCEPTION_ALIAS_SIZE   2
static CString g_strExceptionAliasList[EXCEPTION_ALIAS_SIZE] = { _AGE_ALIAS_, _ARS_IMAGE_ALIAS_ };

static BOOL IsExceptionAlias(CString strAlias)
{
	for (int i = 0; i < EXCEPTION_ALIAS_SIZE; i++)
	{
		if (strAlias.CompareNoCase(g_strExceptionAliasList[i]) == 0)
		{
			return TRUE;
		}
	}

	return FALSE;
}

#define NORMAL_PAGE_NUMBER          0
#define ALIAS_GRID_PAGE_NUMBER      0   // Alias Grid에서 사용 NORMAL PAGE와 동시 사용 해봄 2020년 5월
#define AGE_PAGE_NUMBER             1
#define LEFTUPSIDE_PAGE_NUMBER      2
#define FPG_PREVIEW_PAGE_NUMBER     3
#define KBS_LOGO_PAGE_NUMBER        4
#define NOTICE_SHADOW_PAGE_NUMBER   5   // Double Buffering Shadow 페이지

															 
#define NUM_OF_DISPLAY_MENU	         60
enum {
	DISP_NOTICE = 0,
	DISP_AGE,
	DISP_LEFTUPSIDE,
	DISP_KBS_LOGO,
	DISP_NUM
};

enum {
	AGE_ALL = 0,
	AGE_7,
	AGE_12,
	AGE_15,
	AGE_19
};


#define ID_TIMER_TIME  100
#define ID_TIMER_NOTICE_UPDATE 101
#define ID_TIMER_TAKE_OUT     113
#define ID_TIMER_STATUSBAR_TIME 114
#define ID_TIMER_DISPLAY_AGE 115
#define ID_TIMER_DISPLAY_AGE2 116
#define ID_TIMER_DISPLAY_NOTICE 117
#define ID_TIMER_START_DISPLAY_NOTICE 118
#define ID_TIMER_SHOW_AGE_TIME 119
#define ID_TIMER_AUTO_DISPLAY_NOTICE 120
#define ID_TIMER_DISPLAY_LEFTUPLOGO 121
#define ID_TIMER_DISPLAY_KBS_LOGO  122
#define ID_TIMER_ONAIR_ELAPSED      123

namespace NoticeDataField
{

	static enum CriteriaIndex
	{
		_NUMBER_ = 0,
		_ABLE_,
		_TEMPLATE_,
		_CONTENTS_,
		_COMMENT_,
		_TIME_,
		_HAT_TEXT1_,
		_HAT_TEXT2_,
		_HAT_TEXT3_,
		_HAT_TEXT4_,
		_LOGOIMAGE_,
		_LOGOTEXT1_,
		_LOGOTEXT2_,
		_LOGOTEXT3_,
		_LOGOTEXT4_,
		_LOGOTEXT5_,
		_IMAGEA_,
		_IMAGEB_,
		_IMAGEC_,
		_IMAGED_,
		_IMAGEE_,
		_IMAGEF_,
		_IMAGEG_,
		_IMAGEH_,
		_IMAGEI_,
		_IMAGEJ_,
		_CCSA_,
		_CCSB_,
		_CCSC_,
		_CCSD_,
		_CCSE_,
		_CCSF_,
		_CCSG_,
		_CCSH_,
		_CCSI_,
		_CCSJ_,
		_CCS_,
		_TEXTA1_,
		_TEXTA2_,
		_TEXTA3_,
		_TEXTA4_,
		_TEXTB1_,
		_TEXTB2_,
		_TEXTB3_,
		_TEXTB4_,
		_TEXTC1_,
		_TEXTC2_,
		_TEXTC3_,
		_TEXTC4_,
		_TEXTD1_,
		_TEXTD2_,
		_TEXTD3_,
		_TEXTD4_,
		_TEXTE1_,
		_TEXTE2_,
		_TEXTE3_,
		_TEXTE4_,
		_TEXTF1_,
		_TEXTF2_,
		_TEXTF3_,
		_TEXTF4_,
		_TEXTG1_,
		_TEXTG2_,
		_TEXTG3_,
		_TEXTG4_,
		_TEXTH1_,
		_TEXTH2_,
		_TEXTH3_,
		_TEXTH4_,
		_ARS_TEXT_1_,
		_ARS_TEXT_2_,
		_ARS_TEXT_3_,
		_TIME_INFO_1_,
		_TIME_INFO_2_,
		_TIME_INFO_3_,
		_TIME_INFO_4_,
		_TEMPLATENUMBER_,
		INDEX_NUM
	};

	static CString NoticeDataFieldName[INDEX_NUM] =
	{
		_T("No"),
		_T("사용"),
		_T("템플릿"),
		_T("내용"),
		_T("Comment"),
		_T("시간정보"),
		_T("모자자막1"),
		_T("모자자막2"),
		_T("모자자막3"),
		_T("모자자막4"),
		_T("로고이미지"),
		_T("로고자막1"),
		_T("로고자막2"),
		_T("로고자막3"),
		_T("로고자막4"),
		_T("로고자막5"),
		_T("이미지A"),
		_T("이미지B"),
		_T("이미지C"),
		_T("이미지D"),
		_T("이미지E"),
		_T("이미지F"),
		_T("이미지G"),
		_T("이미지H"),
		_T("이미지I"),
		_T("이미지J"),
		_T("CCS_A"),
		_T("CCS_B"),
		_T("CCS_C"),
		_T("CCS_D"),
		_T("CCS_E"),
		_T("CCS_F"),
		_T("CCS_G"),
		_T("CCS_H"),
		_T("CCS_I"),
		_T("CCS_J"),
		_T("시퀀스"),
		_T("자막A1"),
		_T("자막A2"),
		_T("자막A3"),
		_T("자막A4"),
		_T("자막B1"),
		_T("자막B2"),
		_T("자막B3"),
		_T("자막B4"),
		_T("자막C1"),
		_T("자막C2"),
		_T("자막C3"),
		_T("자막C4"),
		_T("자막D1"),
		_T("자막D2"),
		_T("자막D3"),
		_T("자막D4"),
		_T("자막E1"),
		_T("자막E2"),
		_T("자막E3"),
		_T("자막E4"),
		_T("자막F1"),
		_T("자막F2"),
		_T("자막F3"),
		_T("자막F4"),
		_T("자막G1"),
		_T("자막G2"),
		_T("자막G3"),
		_T("자막G4"),
		_T("자막H1"),
		_T("자막H2"),
		_T("자막H3"),
		_T("자막H4"),
		_T("1단"),
		_T("2단"),
		_T("3단"),
		
		_T("시간정보1"),
		_T("시간정보2"),
		_T("시간정보3"),
		_T("시간정보4"),
		_T("템플릿 번호"),

	};
}

using namespace NoticeDataField;

/////////////////////// CNoticeData ////////////////////////////////////////
class CNoticeData : public CVariDataObject
{
	DECLARE_SERIAL(CNoticeData);

public:
	CNoticeData();
	CNoticeData(vector<CString> vFieldNames);
	virtual ~CNoticeData();

public:
    //bool IsImageField(int nFieldIndex);
    //bool IsImageField(CString strFieldName);

	bool IsARSFpg(CString strFpgFileName);
	bool IsARSFpg(void);

	CString MakeContentsString(void);

	static bool IsNoticeAlias(CString strAlias);

	virtual void Serialize(CArchive& ar);
	virtual void Serialize(CArchive& ar, DWORD dwVersion);

};

/////////////////////// CNoticeDataList /////////////////////////////////////
class CNoticeDataList : public CListTemplate < CNoticeData >
{

	DECLARE_SERIAL(CNoticeDataList)

public:

	CNoticeData    m_DataForXml;           // Xml Serialize를 위해 만든 것

	CNoticeDataList(void);
	~CNoticeDataList(void);

public:
	//bool IsImageField(int nFieldIndex);
	//bool IsImageField(CString strFieldName);


	virtual void Serialize(CArchive& ar);
	virtual void Serialize(CArchive& ar, DWORD dwVersion);

public:

	int GetEnableCount(void);
	void Copy(CListTemplate<CNoticeData> &dataList);
	void UpdateDataList(CNoticeDataList &dataList);
	void SortData(INT nIndex, BOOL bAscend = TRUE);
	void SortData(CString strRefField, BOOL bAscend = TRUE);

  };

class CStatus : public CParentObject
{
	DECLARE_SERIAL(CStatus)

public:
	CStatus();
	virtual ~CStatus();

	BOOL m_bDispState[NUM_OF_DISPLAY_MENU];
	BOOL m_bAgeStatus;

	INT m_nRepeatCount;
	INT m_nLeftUpRepeatCount;
	INT m_nDisplayRow;
//	CTime m_timeStart;
	BOOL m_bUseOffset;
	INT  m_nPosOffsetX;
	INT  m_nPosOffsetY;

	CString  m_strTemplateFileName;
	CString  m_strLeftUpLogoFileName;
	CString  m_strKBSLogoFileName;
//	CString  m_strShortTemplateFileName;
	//CString  m_strTemplateNumber;
	//INT m_nFixingNumber;

	//CStringList* m_pAliasStringList;
	//CStringList* m_pLayerAliasStringList;
	CNoticeDataList   *m_pNoticeDataList;
//	CAliasDataList     *m_pAliasDataList;

//	CVariDataObject*               m_pMiscData;                  // Status의 일반적인 데이터를 담기위한 저장소
	CString m_strRecentFileName[_MAX_RECENT_FILES_NUM_];

	CFont* m_pFontButtonLarge;
	CFont* m_pFontButtonMedium;
	CFont* m_pFontEditLarge;
	CFont* m_pFontEditMedium;
	CFont* m_pFontStaticLarge;
	CFont* m_pFontStaticMedium;
	CFont* m_pFontStaticTimer;
	CFont* m_pFontEditScore;

	virtual void Serialize(CArchive& ar);
	virtual void Serialize(CArchive& ar, DWORD dwVersion);

//	BOOL ExistFile(CString strFileName);
//	CString ExtractFileExt(CString strPathName);
//	CString ExtractFileName(CString strPathName);
	BOOL IsOnAir(void);
	BOOL GetDispState(int nDispState) { return m_bDispState[nDispState]; }
	void SetDispStateForPage(int nDispState, BOOL bValue, INT nOffPageNumber);

	void SetFont(CString strFontName, CSize sizeFont, LONG lFontWeight, CFont* pFont);

};


