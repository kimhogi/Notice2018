#pragma  once

#include <math.h>
#include <iostream>
#include <iomanip>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <functional>
#include <iterator>
#include <stdlib.h>

using namespace std;

//#define _USE_DISP_THREAD_
//#define _FAST_TEST_
#define _PRINT_LOG_
#define _AGE_PRINT_LOG_

////////////////////////  색상 정의 ////////////////////////////


#define  CELL_COLOR_WHITE            RGB(0xFF,0xFF,0xFF)
#define  CELL_COLOR_LIGHTGRAY        RGB(0xCC,0xCC,0xCC)
#define  CELL_COLOR_LIGHTORANGE      RGB(251,218,109)

#define  _COLOR_WHITE_               RGB(0xFF,0xFF,0xFF)
#define  _COLOR_CYAN_                RGB(171,250,240)
#define  _COLOR_YELLOW_              RGB(255,247,25)
#define  _COLOR_MAGENTA_             RGB(203,122,179) 
#define  _COLOR_SHALLOW_BLUE_        RGB(83,171,233)
#define  _COLOR_RED_                 RGB(255,0,0)
#define  _COLOR_GREEN_               RGB(0,255,0)
#define  _COLOR_BLUE_                RGB(0,0,255)

#define  _COLOR_DARKGREEN_           RGB(96,179,38)


static COLORREF _COLOR_DEFAULT_ = GetSysColor(COLOR_BTNFACE);
static COLORREF _COLOR_SELECT_  = GetSysColor(COLOR_HIGHLIGHT);
static COLORREF _COLOR_SPREAD_SELECT_ = RGB(254,239,203);

////////////////////////Windows Message 정의 //////////////////////////////////

#define WM_SUPER_INOUT			(WM_APP + 10)
#define WM_MESSAGE_QUERY		(WM_APP + 11)
#define WM_MESSAGE_DISPLAY		(WM_APP + 12)
#define WM_SUPER_IN             (WM_APP + 13)
#define WM_SUPER_OUT            (WM_APP + 14)
#define WM_GRID_EDIT_FINISH     (WM_APP + 15)
#define WM_GRID_LBUTTON_CLICKED (WM_APP + 16)
#define WM_GRID_RBUTTON_CLICKED (WM_APP + 20)
#define WM_GRID_TH_LBUTTON_CLICKED (WM_APP + 25)
#define WM_GRID_CHECK_CLICKED   (WM_APP + 30)
#define UWM_SCROLL_FINISH       (WM_APP + 31)
#define WM_TRANS_RESUME         (WM_APP + 35)
#define WM_PLAYERDATA_SAVE      (WM_APP + 40)
#define WM_HDDAVINCI_CLEAR      (WM_APP + 45)
#define WM_UPDATE_FPG_PREVIEW   (WM_APP + 50)
#define WM_DATA_CHANGED         (WM_APP + 55)
#define WM_MODALESS_DLG_FREE    (WM_APP + 60)
#define WM_PRINT_LOG            (WM_APP + 65)
#define WM_UDP_DATA_RECEIVE     (WM_APP + 70)
#define WM_ALARM_CREATE_SUCCESS (WM_APP + 71)
#define WM_ALARM_PLAY           (WM_APP + 72)
#define WM_ALARM_STOP           (WM_APP + 73)
#define WM_ALARM_MUTE           (WM_APP + 74)
#define WM_ALARM_VOLUME         (WM_APP + 75)
#define WM_FILE_NOTIFY			(WM_APP + 76)
#define WM_UPDATEDATA           (WM_APP + 77)
#define WM_NOTICE_LIST_PLAY_COMPLETE   (WM_APP + 78)
#define WM_AGE_PLAY_COMPLETE    (WM_APP + 79)
#define WM_AGE_REFRESH         	(WM_APP + 80) 

//////////////////////// 그리드 상수 정의 /////////////////////////////
#define  POPUP_MENU_CUT              1000
#define  POPUP_MENU_COPY             2000
#define  POPUP_MENU_PASTE            3000

#define  POPUP_MENU_INSERT_ROW       5000
#define  POPUP_MENU_DELETE_ROW       6000
#define  POPUP_MENU_DELETE_SELECTED_ROWS 6500

#define  POPUP_MENU_SORT_NAME_ASC      7010
#define  POPUP_MENU_SORT_NAME_DES      7011
#define  POPUP_MENU_SORT_ACCOUNT_ASC 7012
#define  POPUP_MENU_SORT_ACCOUNT_DES 7013

#define  POPUP_MENU_SELECTED_CLEAR   7020
#define  POPUP_MENU_CLEAR            7021
#define  POPUP_MENU_RESTORE          7022

#define MSG_USE_THEMES				15101
#define MSG_DONT_USE_THEMES			15102
#define MSG_USE_THEMES_ALL			15103
#define MSG_DONT_USE_THEMES_ALL		15104

#define CELLTYPE_IS_EDITABLE		120

#define DEFAULT_TIME_SERVER _T("time1.daum.net")						 

const UINT UWM_ARE_YOU_ME = ::RegisterWindowMessage(_T("UWM_ARE_YOU_ME-{A26CA9A4-BEE5-46EB-91C1-246C3204E55F}"));

#define DEFAULT_FONT_SIZE    6

#define NOTICE_CLIPBOARD_DATA _T("Notice 0.1 Clipboard Data")

const UINT CF_NOTICE = CLIPFORMAT(::RegisterClipboardFormat(_T("NOTICE_CLIPBOARD_DATA")));


#ifdef _WIN64
#define _PROGRAM_TITLE_ _T("Notice2019_x64 Ver 3.0 : ")
#else
#define _PROGRAM_TITLE_ _T("Notice2019 Ver 3.0 : ")
#endif 
#define THOUSAND                     1000
#define BUF_SIZE                     4096





#define DATAFILE_EXT    CString(_T(".txt"))

#define FILE_EXT         CString(_T(".fpg"))

const UINT WM_ARE_YOU_ME = ::RegisterWindowMessage(_T("UWM_ARE_YOU_ME-{E32F4800-8180-11d3-BC36-006067709674}"));

#define BLANK_IMAGE          _T("BLANK_IMAGE.jpg")
#define BLANK_STRING         _T("")
#define SPACE_STRING         _T(" ")
#define TRUE_STRING          _T("1")
#define FALSE_STRING         _T("0") 
#define TRUE_STRING2        _T("TRUE")
#define FALSE_STRING2       _T("FALSE") 
#define ZERO_STRING          _T("0")
#define SUCCESS_STRING       _T("O")
#define FAIL_STRING          _T("X")
#define PASS_STRING          _T("-")
#define ZERO_TIME_STRING     _T("0:00")
#define DQ_STRING            _T("DQ")
#define MAX_TEXT_LINE        4

#define   _PI_             3.141592653589793238462643383279
#define   RADTODEG(rad)    rad*180/_PI_
#define   DEGTORAD(deg)    deg*_PI_/180

#define _MAX_RECENT_FILES_NUM_  10 



#define SAFE_DELETE(p)		{ if (p) { delete (p); (p)=NULL; } }
#define SAFE_RELEASE(p)		{ if (p) { (p)->Release(); (p)=NULL; } }

#define  GETINT(T)        _tstoi(T)
#define  GETUINT(T)       _tstol(T)
#define  GETULONG(T)      _tstol(T)
#define  GETFLOAT(T)      static_cast<FLOAT>(_tstof(T))
#define  GETDOUBLE(T)     _tstof(T)  

#define   XRGB(r,g,b)       0xFF000000|r<<16|g<<8|b
#define   RGBToXRGB(rgb)    XRGB(GetRValue(rgb),GetGValue(rgb),GetBValue(rgb))

#define  ULONGToCORREF(ulClr) RGB( ulClr >> 16 & 0xFF, ulClr >> 8 & 0xFF, ulClr & 0xFF)
#define  CORREFToULONG(clrref) 0x00FFFFFF & ( GetRValue(clrref) << 16 | GetGValue(clrref) << 8 | GetBValue(clrref))  

#define ISGRAYCOLOR(clrref) (abs(GetRValue(clrref) - GetGValue(clrref)) < 10 && abs(GetGValue(clrref) == GetBValue(clrref)) < 10)

#define INVERTCORREF(clrref) RGB(GetRValue(clrref) >= 0x7F ? 0xFF - GetRValue(clrref) : GetRValue(clrref),GetGValue(clrref) >= 0x7F ? 0xFF - GetGValue(clrref) : GetGValue(clrref),GetBValue(clrref) >= 0x7F ? 0xFF - GetBValue(clrref) : GetBValue(clrref))

#define IsSHIFTpressed() ( (GetKeyState(VK_SHIFT) & (1 << (sizeof(SHORT)*8-1))) != 0   )
#define IsCTRLpressed()  ( (GetKeyState(VK_CONTROL) & (1 << (sizeof(SHORT)*8-1))) != 0 )


static enum TXT_Encoding { eUnicode, eUnicodeBigEndian, eUTF8, eANSI };

typedef struct tagUNI_TEXT
{
	TCHAR text[MAX_PATH];
	int length;
} UNI_TEXT;

struct WND_ARG
{
	CWnd* pWnd;
	CString strData;
	DWORD dwValue;
};

struct GRID_ARG
{
	INT nCol;
	INT nRow;
	CString strData;
	void* pData;

	GRID_ARG()
	{
		nCol = 0;
		nRow = 0;
		strData.Empty();
		pData = NULL;
	}
};



static BOOL HasInvalidChar(CString strSource,CString strValid)
{
	CString strSub;

	for(int i=0;i<strSource.GetLength();i++)
	{
		strSub = strSource.Mid(i,1);
		if(strSub.FindOneOf(strValid) == -1) return TRUE;
	}
	return FALSE;
}

static BOOL IsTimerString(CString strSource)
{
	CString strRef = _T("0123456789:");

	return !HasInvalidChar(strSource,strRef);
}

//static CString GETSTR(BOOL b)
//{
//	if(b) {return CString(_T("1"));}
//    
//	return CString(_T("0"));	 
//}

static CString GETSTR(INT n)
{
	CString strReturn;

	strReturn.Format(_T("%d"),n);

	return strReturn;
}

static CString GETSTR(FLOAT f)
{

	CString strReturn;

	strReturn.Format(_T("%f"),f);

	return strReturn;
}

static CString GETSTR(ULONG l)
{

	CString strReturn;

	strReturn.Format(_T("%l"), l);

	return strReturn;
}



static FLOAT round2(FLOAT a, int nPos) 
{ 
	FLOAT fa,fb;
	fa = 10.0f;
	a *= static_cast<FLOAT>(pow(fa,nPos));
	fb = static_cast<FLOAT>(pow(fa,nPos));
	a = (a>0) ? static_cast<FLOAT>(floor(a+0.5f)) : static_cast<FLOAT>(ceil(a-0.5));
	a = a/fb;
	return a;
}

 
static CString TOKENIZE(CString strSource,CString strTokens,int& iStart)
{
	CString strReturn;
	CString strBuffer = strSource.Mid(iStart);

	INT nFind = strBuffer.FindOneOf(strTokens);

	if(nFind == -1) 
	{
		iStart = 0xFFFF;
		return strBuffer;
	}

	strReturn = strBuffer.Mid(0,nFind);

	iStart+=nFind+1;

	return strReturn;
}

static INT ConvertCM(CString strResult)   // 센티미터 단위로 바꿈
{
	INT nMeter = 0;
	INT nCentiMeter = 0;
	CString strBuffer;
	INT nIndex = 0;

	strResult.Trim();

	nIndex = strResult.Find(_T("."));
	if(nIndex == -1)
	{
		nMeter = GETINT(strResult);
	}
	else
	{
		nMeter = GETINT(strResult.Left(nIndex));
		nCentiMeter = GETINT(strResult.Mid(nIndex+1));
	}
	return (nMeter*100+nCentiMeter);
}

static CString ConvertM(INT nCM)
{
	INT nMeter = 0;
	INT nDeciMeter = 0;
	INT nCentiMeter = 0;
	CString strBuffer;

	nMeter = nCM / 100;
	nDeciMeter = (nCM - nMeter*100) / 10;
	nCentiMeter = nCM % 100;

	strBuffer = GETSTR(nMeter)+CString(_T("."))+GETSTR(nDeciMeter)+GETSTR(nCentiMeter);

	return strBuffer;
}

static BOOL CompareTime(CTime tLeft, CTime tRight,BOOL bUseH,BOOL bUseM,BOOL bUseS)
{
	BOOL bResult = TRUE;

	if(bUseH)
	{
		bResult = (tLeft.GetHour() == tRight.GetHour());
	}

	if(bUseM)
	{
		bResult  = bResult && (tLeft.GetMinute() == tRight.GetMinute());
	}

	if(bUseS)
	{
		bResult  = bResult && (tLeft.GetSecond() == tRight.GetSecond());
	}

	return bResult;

}


static CTimeSpan GETTIMESPAN(CTime tStart,CTime tEnd)
{
	CTimeSpan tRet;

	tRet = tEnd - tStart;

	return tRet;
}

static BOOL IsNumericString(CString strSource)
{
	CString strRef = _T(".+-0123456789.");

	return !HasInvalidChar(strSource, strRef);
}

struct GRID_CELL_INFO
{
	INT nCol;
	INT nRow;
	LPVOID pData;
};


enum {
	XML_FILE_LOAD_OK = 0,
	XML_FILE_LOAD_INVALID_FILENAME,
	XML_FILE_LOAD_DONOT_EXIST,
	XML_FILE_LOAD_NOT_TWITTER_CG_FILE,
	XML_FILE_LOAD_NUM
};

static CString STRXMLFILELOAD[XML_FILE_LOAD_NUM]  = 
{
		_T(" 파일 읽기 성공"),
		_T(" 파일 이름에 잘못된 문자가 있습니다."),
		_T(" 파일이 없습니다."),
		_T(" KBS Twitter 파일이 아닙니다!")
};


enum {
	XML_FILE_SAVE_OK = 0,
	XML_FILE_SAVE_INVALID_FILENAME,
	XML_FILE_SAVE_NUM
};


static CString STRXMLFILESAVE[XML_FILE_SAVE_NUM]  = 
{
		_T(" 파일 저장 성공"),
		_T(" 파일 이름에 잘못된 문자가 있습니다.")
};


#define _PLUS_STRING_  _T("+")
#define _MINUS_STRING_ _T("-")

template<typename T>
static T GETNUM(CString strNumber)
{
	T nResult;
	wchar_t *pEnd;

	if (strNumber.Mid(0, 2) == _T("0x") || strNumber.Mid(0, 2) == _T("0X") && strNumber.GetLength() > 2)
	{
		nResult = static_cast<T>(wcstol(strNumber, &pEnd, 16));
	}
	else
	{
		nResult = static_cast<T>(wcstol(strNumber, &pEnd, 10));
	}
	return nResult;
}

static	CString HexToHexString(BYTE* pData,INT nStart, UINT nLength)
	{
		CString strResult = BLANK_STRING;
		CString str;

		for (UINT i = 0; i < nLength; i++)
		{
			str.Format(_T("%02X"), pData[nStart+i]);
			strResult += str;
		}
		return strResult;
	}

static	BYTE* HexStringToHex(CString strHex,INT nStart, UINT nLength, BYTE* pData)
	{
		CString str;
		for (UINT i = 0; i < nLength; i++)
		{
			str = strHex.Mid(nStart + i * 2, 2);

			pData[i] = (BYTE)wcstol(str.GetBuffer(), NULL, 16);
		}

		return pData;
	}

static CString HexToKoreanString(BYTE* RawData, INT nStart, UINT nLength)
{
 
//	BYTE pData[] = { 0x04, 0xD6, 0xAC, 0xC7, 0xDC, 0xC2, 0x01, 0xAC, 0x20, 0x00, 0x1C, 0xC1, 0xB8, 0xC6, 0x2C, 0x00, 0x20, 0x00, 0xBD, 0xAC, 0x30, 0xAE, 0x2C, 0x00, 0x20, 0x00, 0x78, 0xC7, 0x9C, 0xCC, 0x20, 0x00, 0xC0, 0xC9, 0xED, 0xC5, 0xD0, 0xC5, 0x20, 0x00, 0x3C, 0x00, 0x42, 0x00, 0x4F, 0x00, 0x4C, 0x00, 0x44, 0x00, 0x3E, 0x00, 0xE4, 0xC2, 0x1C, 0xC8, 0x20, 0x00, 0xF5, 0xAC, 0xB5, 0xC2, 0xBD, 0xAC, 0xF4, 0xBC, 0x20, 0x00, 0x1C, 0xBC, 0x39, 0xB8, 0x3C, 0x00, 0x2F, 0x00, 0x42, 0x00, 0x4F, 0x00, 0x4C, 0x00, 0x44, 0x00, 0x3E, 0x00, 0x20, 0x00, 0x6D, 0xAD, 0xFC, 0xBB, 0x20, 0x00, 0xEC, 0xC5, 0xEC, 0xB7, 0x84, 0xBD, 0xD8, 0xAE, 0x1C, 0xC1, 0x94, 0xB2, 0x20, 0x00, 0x89, 0xC9, 0xDC, 0xC2, 0x20, 0x00, 0xC0, 0xC9, 0x58, 0xD5, 0x00, 0xB3, 0x3C, 0xD5, 0xDC, 0xC2, 0x24, 0xC1, 0x5C, 0xB8, 0x20, 0x00, 0x48, 0xC5, 0x04, 0xC8, 0x58, 0xD5, 0x8C, 0xAC, 0x20, 0x00, 0x00, 0xB3, 0x3C, 0xD5, 0x58, 0xD5, 0xDC, 0xC2, 0xE0, 0xAC, 0x20, 0x00, 0x7C, 0xB7, 0x14, 0xB5, 0x24, 0xC6, 0x29, 0xBC, 0xA1, 0xC1, 0x44, 0xC7, 0x20, 0x00, 0xB5, 0xD1, 0x74, 0xD5, 0x20, 0x00, 0x04, 0xC8, 0xEC, 0xB2, 0x18, 0xB4, 0x94, 0xB2, 0x20, 0x00, 0x6D, 0xAD, 0xFC, 0xBB, 0x48, 0xC5, 0x04, 0xC8, 0x98, 0xCC, 0x20, 0x00, 0xFC, 0xBB, 0x29, 0xBC, 0x04, 0xC7, 0xBD, 0xAC, 0xF4, 0xBC, 0xB5, 0xD1, 0x1C, 0xC8, 0x8C, 0xC1, 0x58, 0xC7, 0x20, 0x00, 0x48, 0xC5, 0xB4, 0xB0, 0xD0, 0xC5, 0x20, 0x00, 0x30, 0xB5, 0x7C, 0xB7, 0x20, 0x00, 0x89, 0xD5, 0xD9, 0xB3, 0x58, 0xD5, 0xDC, 0xC2, 0x30, 0xAE, 0x20, 0x00, 0x14, 0xBC, 0x8D, 0xB7, 0xC8, 0xB2, 0xE4, 0xB2,0x00,0x00 };

	CString strResult = BLANK_STRING;

	wchar_t* pCharBuffer = new wchar_t[nLength];

	::ZeroMemory(pCharBuffer, nLength);

	UINT i = 0;
	UINT j = 0;
	while (i<nLength)
	{
		pCharBuffer[j] = RawData[nStart + i] | RawData[nStart +i + 1] << 8;
		j++;
		i += 2;
	}
	pCharBuffer[j] = 0x00;
	
	strResult = CString(pCharBuffer);

	delete[] pCharBuffer;

	return strResult;
}

static CString HexToString(BYTE* RawData, INT nStart, UINT nLength)
{
	CString strResult = BLANK_STRING;

	wchar_t*  pCharBuffer = new wchar_t[nLength + 1];

	for (UINT i = 0; i < nLength; i++)
	{
		pCharBuffer[i] = RawData[nStart+i] ;
	}
	pCharBuffer[nLength] = 0x00;
	strResult = CString(pCharBuffer);

	delete [] pCharBuffer;

#ifdef DEBUG
	strResult;
#endif

	return strResult;
}


static CTime CalcSTT(CString strData)
{

	CString strSTT;
	CString strType = strData.Mid(2, 2);

	if (strType == _T("45"))
	{
		strSTT = strData.Mid(8, 8);
	}
	else
	{
		strSTT = strData.Mid(6, 8);
	}

	CTime timebase = CTime(1980, 1, 6, 0, 0, 0);

	long nOffset = wcstol(strSTT.GetBuffer(), NULL, 16) + 3600*9;

	CTime timeSTT = timebase + CTimeSpan(0, 0, 0, nOffset);

	return timeSTT;
}

static CTime CalcSTT(BYTE* pData)
{

	CTime timebase = CTime(1980, 1, 6, 0, 0, 0);

	long nOffset = 0; 

	if (pData[1] == 0x45)
	{
		nOffset = pData[4] << 24 | pData[5] << 16 | pData[6] << 8 | pData[7];
	}
	else
	{
		nOffset = pData[3] << 24 | pData[4] << 16 | pData[5] << 8 | pData[6];
	}


	CTime timeSTT = timebase + CTimeSpan(0, 0, 0, nOffset + 3600 * 9);

	return timeSTT;
}

//#ifdef DEBUG
//static DWORD dwTime[100];  // 디버그용 시간 재기위해
//#endif




