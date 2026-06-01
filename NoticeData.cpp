#include "pch.h"
#include "Notice2018.h"
#include "NoticeData.h"
//#include "XMLParserye.h"

// CVariDataObject
IMPLEMENT_SERIAL(CNoticeData, CVariDataObject, 0);
IMPLEMENT_SERIAL(CNoticeDataList, CListTemplate<CNoticeData>, 0);
IMPLEMENT_SERIAL(CStatus, CParentObject, 0);




/////////////////////////// CNoticeData Class 구현 ///////////////////////////////////////////
CNoticeData::CNoticeData()   // 프라이머리 키는 리스트에 추가할때 생성되도록한다.
{
	CParentObject();

	CString strField;

	for (INT i = 0; i < NoticeDataField::INDEX_NUM; i++)
	{	
		strField = NoticeDataField::NoticeDataFieldName[i];
		AddField(strField);
	}
}

CNoticeData::CNoticeData(vector<CString> vFieldNames)   // 프라이머리 키는 리스트에 추가할때 생성되도록한다.
{
	CParentObject();

	m_vFieldNames.clear();
	m_mapFieldData.clear();

	for (auto& iter : vFieldNames)
	{
		AddField(iter, BLANK_STRING);
	}
}

CNoticeData::~CNoticeData()
{
}

bool CNoticeData::IsARSFpg(CString strFpgFileName)
{
	return (strFpgFileName.Find(ID_ARS_TAG) != -1);

	//CString strFileName = CFileUtils::ExtractOnlyFileName(strFpgFileName);

	//CString strARSTag = strFileName.Left(4);

	//return (strARSTag.CompareNoCase(ID_ARS_TAG) == 0);
}

bool CNoticeData::IsARSFpg(void)
{
	CString strFileName = CFileUtils::ExtractOnlyFileName(this->GetValue(NoticeDataField::_TEMPLATE_));

	CString strARSTag = strFileName.Left(4);

	return (strARSTag.CompareNoCase(ID_ARS_TAG) == 0);
}

 

bool CNoticeData::IsNoticeAlias(CString strAlias)
{
	for (INT i = 0; i < NoticeDataField::INDEX_NUM; i++)
	{
		if (strAlias.CompareNoCase(NoticeDataFieldName[i]) == 0)
			return true;
	}

	return false;
}
CString CNoticeData::MakeContentsString(void)
{
	CString strContents;

	for (int i = NoticeDataField::_TIME_; i < NoticeDataField::INDEX_NUM; i++)
	{
		if (GetValue(i) != BLANK_STRING)
		{
			strContents += NoticeDataFieldName[i] + _T(" : ") + GetValue(i) + _T(" | ");
		}
	}

	SetValue(NoticeDataField::_CONTENTS_, strContents);

	return strContents;
}

void CNoticeData::Serialize(CArchive& ar)
{
	CParentObject::Serialize(ar, g_dwVersion);

}
void CNoticeData::Serialize(CArchive& ar, DWORD dwVersion)
{
	CParentObject::Serialize(ar, dwVersion);
}

/////////////////////////// CNoticeData Class 구현 끝///////////////////////////////////////////


/////////////////////////// CNoticeDataList Class 구현 ///////////////////////////////////////////

CNoticeDataList::CNoticeDataList(void)
{
	CListTemplate<CNoticeData>();

	CNoticeData channelData;

	SetFieldNames(channelData.GetFieldNames());
}

CNoticeDataList::~CNoticeDataList(void)
{
}
 
void CNoticeDataList::Serialize(CArchive& ar)
{
	CListTemplate<CNoticeData>::Serialize(ar, g_dwVersion);

}
void CNoticeDataList::Serialize(CArchive& ar, DWORD dwVersion)
{
	CListTemplate<CNoticeData>::Serialize(ar, dwVersion);

}

int CNoticeDataList::GetEnableCount(void)
{
	int nCount = 0;
	int nSize = Size();
	for (int i = 0; i < nSize; i++)
	{
		if (GetAt(i).GetValue(NoticeDataField::_ABLE_).CompareNoCase(TRUE_STRING2) == 0)
		{
			nCount++;
		}
	}

	return nCount;
}

void CNoticeDataList::Copy(CListTemplate<CNoticeData> &dataList)
{
	Clear();

	for (int i = 0; dataList.Size(); i++)
	{
		AddData(dataList.GetAt(i));
	}
}

void CNoticeDataList::UpdateDataList(CNoticeDataList &dataList)
{
	for (int i = 0; i < dataList.Size(); i++)
	{
		CNoticeData Data = dataList.GetAt(i);

		UpdateData(Data);
	}
}

void CNoticeDataList::SortData(INT nIndex, BOOL bAscend)
{
	CString strCurKeyString;

	if (m_nCurIndex >= 0 && Size() > m_nCurIndex)
	{
		strCurKeyString = m_vecKey[m_nCurIndex];
	}

	//MAP_IT(CString, CNoticeData)    map_It;
	//VEC_PAIR(CString, CString)    vec_Pair;
	//VEC_PAIR_IT(CString, CString) vec_Pair_It;

	//VEC_PAIR(CString, INT)    vec_Pair_Int;
	//VEC_PAIR_IT(CString, INT) vec_Pair_Int_It;

	std::vector<std::pair<CString, CString>> vec_Pair;
	std::vector<std::pair<CString, INT>> vec_Pair_Int;

	switch (nIndex)
	{

	case 1://소팅 케이스 구분용

		for (auto& iter : m_mapData ) //: map_It = m_mapData.begin(); map_It != m_mapData.end(); ++map_It)
		{
			vec_Pair_Int.emplace_back(std::make_pair(iter.first, GETINT(iter.second.GetValue(nIndex))));
		}

		if (!bAscend)
		{
			sort(vec_Pair_Int.begin(), vec_Pair_Int.end(), GreaterSecond<CString, INT>());
		}
		else
		{
			sort(vec_Pair_Int.begin(), vec_Pair_Int.end(), LessSecond<CString, INT>());
		}
		m_vecKey.clear();

		for (auto& iter : vec_Pair_Int) // vec_Pair_Int_It = vec_Pair_Int.begin(); vec_Pair_Int_It != vec_Pair_Int.end(); ++vec_Pair_Int_It)
		{
			m_vecKey.emplace_back(iter.first);
		}
		break;

	default:
		for (auto& iter : m_mapData)// map_It = m_mapData.begin(); map_It != m_mapData.end(); ++map_It)
		{
			vec_Pair.emplace_back(std::make_pair(iter.first,iter.second.GetValue(nIndex)));
		}

		if (!bAscend)
		{
			sort(vec_Pair.begin(), vec_Pair.end(), GreaterSecond<CString, CString>());
		}
		else
		{
			sort(vec_Pair.begin(), vec_Pair.end(), LessSecond<CString, CString>());
		}
		m_vecKey.clear();

		for (auto& iter : vec_Pair)//.begin(); vec_Pair_It != vec_Pair.end(); ++vec_Pair_It)
		{
			m_vecKey.emplace_back(iter.first);
		}
		break;
	}

	m_nCurIndex = GetIndexByKey(strCurKeyString);
}

void CNoticeDataList::SortData(CString strRefField, BOOL bAscend)
{
	CString strCurKeyString;

	if (m_nCurIndex >= 0 && Size() > m_nCurIndex)
	{
		strCurKeyString = m_vecKey[m_nCurIndex];
	}

//	MAP_IT(CString, CNoticeData) map_It = m_mapData.begin();

	auto iter = m_mapData.begin();

	if (iter == m_mapData.end()) return; // 아무것도 없으면 

	INT nIndex = iter->second.FindIndex(strRefField);

	SortData(nIndex, bAscend);
}

/////////////////////////// CNoticeDataList Class 구현 끝///////////////////////////////////////////

//////////////////////////////////////////////////// CStatus ////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////
CStatus::CStatus() : CParentObject()
{

	m_pFontButtonLarge = new CFont;
	m_pFontButtonMedium = new CFont;
	m_pFontEditLarge = new CFont;
	m_pFontEditMedium = new CFont;
	m_pFontStaticLarge = new CFont;
	m_pFontStaticMedium = new CFont;
	m_pFontStaticTimer = new CFont;
	m_pFontEditScore = new CFont;

	m_pNoticeDataList = new CNoticeDataList();

	m_strTemplateFileName = BLANK_STRING;

	m_nRepeatCount = 1;
	m_nLeftUpRepeatCount = 1;

	m_nPosOffsetX = 0;
	m_nPosOffsetY = 0;

	SetFont(_T("Tahoma"), CSize(-30, 20), FW_BOLD, m_pFontButtonLarge);
	SetFont(_T("Tahoma"), CSize(-30, 10), FW_BOLD, m_pFontButtonMedium);
	SetFont(_T("Tahoma"), CSize(-60, 60), FW_BOLD, m_pFontEditLarge);
	SetFont(_T("Tahoma"), CSize(-30, 10), FW_BOLD, m_pFontEditMedium);
	SetFont(_T("Tahoma"), CSize(-30, 20), FW_BOLD, m_pFontStaticLarge);
	SetFont(_T("Tahoma"), CSize(-30, 10), FW_BOLD, m_pFontStaticMedium);
	SetFont(_T("Tahoma"), CSize(-30, 10), FW_BOLD, m_pFontStaticTimer);
	SetFont(_T("Tahoma"), CSize(-30, 10), FW_BOLD, m_pFontEditScore);

	for (int i = DISP_NOTICE; i < DISP_NUM; i++)
	{
		m_bDispState[i] = FALSE;
	}
}

CStatus::~CStatus()
{
	SAFE_DELETE(m_pNoticeDataList);

	SAFE_DELETE(m_pFontButtonLarge);
	SAFE_DELETE(m_pFontButtonMedium);
	SAFE_DELETE(m_pFontEditLarge);
	SAFE_DELETE(m_pFontEditMedium);
	SAFE_DELETE(m_pFontStaticLarge);
	SAFE_DELETE(m_pFontStaticMedium);
	SAFE_DELETE(m_pFontStaticTimer);
	SAFE_DELETE(m_pFontEditScore);

}

void CStatus::SetFont(CString strFontName, CSize sizeFont, LONG lFontWeight, CFont* pFont)
{
	LOGFONT logfont;
	logfont.lfHeight = sizeFont.cx;
	logfont.lfWidth = sizeFont.cy;
	logfont.lfWeight = lFontWeight;
	logfont.lfItalic = 0;
	logfont.lfEscapement = 0;
	logfont.lfOrientation = 0;
	logfont.lfUnderline = 0;
	logfont.lfStrikeOut = 0;
	logfont.lfCharSet = DEFAULT_CHARSET;
	logfont.lfOutPrecision = OUT_TT_PRECIS;
	logfont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
	logfont.lfQuality = DEFAULT_QUALITY;
	logfont.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;

	wcscpy_s(logfont.lfFaceName, strFontName);

	pFont->CreateFontIndirect(&logfont);
}
 
void CStatus::Serialize(CArchive& ar)
{
	Serialize(ar, g_dwVersion);
}

void CStatus::Serialize(CArchive& ar, DWORD dwVersion)
{
	TRACE(_T("Entering CStatus::Serialize\n"));

	CParentObject::Serialize(ar, dwVersion);

	if (ar.IsStoring())
	{
		ar << m_nRepeatCount;
		ar << m_nLeftUpRepeatCount;
		ar << m_strLeftUpLogoFileName;
		ar << m_strKBSLogoFileName;

		ar << m_bUseOffset;
		ar << m_nPosOffsetX;
		ar << m_nPosOffsetY;
	}
	else
	{
		ar >> m_nRepeatCount;
		
		if (m_dwVersion > 1)
		{
			ar >> m_nLeftUpRepeatCount;
			ar >> m_strLeftUpLogoFileName;
		}

		if (m_dwVersion > 2)
		{
			ar >> m_strKBSLogoFileName;
		}

		if (m_dwVersion > 3)
		{
			ar >> m_bUseOffset;
			ar >> m_nPosOffsetX;
			ar >> m_nPosOffsetY;
		}

	}

	m_pNoticeDataList->Serialize(ar, dwVersion);

}

BOOL CStatus::IsOnAir(void)
{
	for (int i = 0; i < NUM_OF_DISPLAY_MENU; i++)
	{
		if (m_bDispState[i] == TRUE) return TRUE;
	}
	return FALSE;
}

void CStatus::SetDispStateForPage(int nDispState, BOOL bValue, INT nPageNumber)
{
	switch (nPageNumber)
	{

	case NORMAL_PAGE_NUMBER:
		for (int i = DISP_NOTICE; i < DISP_AGE; i++)
		{
			m_bDispState[i] = FALSE;
		}
		break;

	case AGE_PAGE_NUMBER:
		for (int i = DISP_AGE; i < DISP_LEFTUPSIDE; i++)
		{
			m_bDispState[i] = FALSE;
		}
		break;

	case LEFTUPSIDE_PAGE_NUMBER:
		for (int i = DISP_LEFTUPSIDE; i < DISP_KBS_LOGO; i++)
		{
			m_bDispState[i] = FALSE;
		}
		break;

	case KBS_LOGO_PAGE_NUMBER:
		for (int i = DISP_KBS_LOGO; i < DISP_NUM; i++)
		{
			m_bDispState[i] = FALSE;
		}
		break;

	default:
		break;

	}
	m_bDispState[nDispState] = bValue;
}