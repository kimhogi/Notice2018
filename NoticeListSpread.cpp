//

#include "stdafx.h"
#include "Notice2018.h"
#include "NoticeListSpread.h"
#include ".\noticelistspread.h"

#define _ABLE_POS_            1
#define _NUMBER_POS_          0
#define _TEMPLATE_POS_        2
#define _EVENTTIME_POS_       3
#define _EVENTNAME_POS_       4
#define _SUBTITLE1_POS_       5
#define _SUBTITLE2_POS_       6
#define _ENDINGTITLE1_POS_    7
#define _ENDINGTITLE2_POS_    8
#define _ENDINGTITLE3_POS_    9
#define _PICTO_POS_          10

// CNoticeListSpread

IMPLEMENT_DYNAMIC(CNoticeListSpread, CListTemplateSpread<CNoticeData>)
CNoticeListSpread::CNoticeListSpread()
{
	CListTemplateSpread<CNoticeData>();
}

CNoticeListSpread::~CNoticeListSpread()
{
	Free();
}
//
//
BEGIN_MESSAGE_MAP(CNoticeListSpread, CListTemplateSpread<CNoticeData>)
END_MESSAGE_MAP()


// CNoticeListSpread 메시지 처리기입니다.


BOOL CNoticeListSpread::Attach(CWnd* pParentWnd, UINT nID)
{
	return CListTemplateSpread<CNoticeData>::Attach(pParentWnd, nID);
}

void CNoticeListSpread::OnSetUp(void)
{
	SetBool(SSB_AUTOCLIPBOARD, TRUE);

	m_nMaxCols = NoticeDataField::INDEX_NUM;
	m_nMaxRows = 10000;

	SetMaxCols(m_nMaxCols);
	SetMaxRows(m_nMaxRows);

	SetOperationMode(SS_OPMODE_NORMAL);
	SetTabStripPolicy(SS_TABSTRIPPOLICY_NEVER);

	SetTypeStaticText(&m_staticCellType, SS_TEXT_CENTER | SS_TEXT_VCENTER);
	SetTypeCheckBox(&m_cellChekBox, BS_CENTER | SSS_ALIGN_VCENTER, _T(""),
		NULL, BT_NONE,
		NULL, BT_NONE,
		NULL, BT_NONE,
		NULL, BT_NONE,
		NULL, BT_NONE,
		NULL, BT_NONE);

	//SetRowHeaderCols(1);

	HFONT hTitlefont = CreateFont(20, 0, 0, 0, 500, 0, 0, 0, 0, 0, 0, 0, 0, _T("Arial"));
	FLOAT fTitleHeight = 10.0f;

	//SetData(SS_HEADER, SS_HEADER, _T("No"));
	//SetFont(SS_HEADER, SS_HEADER, hTitlefont, FALSE);

	SetData(_ABLE_POS_, SS_HEADER, _T("사용")); SetFont(_ABLE_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_ABLE_POS_, 5);
	SetData(_NUMBER_POS_, SS_HEADER, _T("No")); SetFont(_NUMBER_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_NUMBER_POS_, 5);
	SetData(_TEMPLATE_POS_, SS_HEADER, _T("템플릿")); SetFont(_TEMPLATE_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_TEMPLATE_POS_, 15);
	SetData(_EVENTTIME_POS_, SS_HEADER, _T("경기시간")); SetFont(_EVENTTIME_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_EVENTTIME_POS_, 15);
	SetData(_EVENTNAME_POS_, SS_HEADER, _T("종목")); SetFont(_EVENTNAME_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_EVENTNAME_POS_, 15);
	SetData(_SUBTITLE1_POS_, SS_HEADER, _T("서브1")); SetFont(_SUBTITLE1_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_SUBTITLE1_POS_, 15);
	SetData(_SUBTITLE2_POS_, SS_HEADER, _T("서브2")); SetFont(_SUBTITLE2_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_SUBTITLE2_POS_, 15);
	SetData(_ENDINGTITLE1_POS_, SS_HEADER, _T("엔딩1")); SetFont(_ENDINGTITLE1_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_ENDINGTITLE1_POS_, 15);
	SetData(_ENDINGTITLE2_POS_, SS_HEADER, _T("엔딩2")); SetFont(_ENDINGTITLE2_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_ENDINGTITLE2_POS_, 15);
	SetData(_ENDINGTITLE3_POS_, SS_HEADER, _T("엔딩3")); SetFont(_ENDINGTITLE3_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_ENDINGTITLE3_POS_, 15);
	SetData(_PICTO_POS_, SS_HEADER, _T("픽토")); SetFont(_PICTO_POS_, SS_HEADER, hTitlefont, FALSE); SetColWidth(_PICTO_POS_, 15);
}

BOOL CNoticeListSpread::UpdateData(BOOL bSaveAndValidate /* = TRUE */)
{
	CNoticeData noticeData;

	if (!bSaveAndValidate)
	{
		ClearRange(1, 1, GetMaxCols(), GetMaxRows());
		for (int i = 0; i < m_pStatus->m_pNoticeDataList->Size(); i++)
		{
			noticeData = m_pStatus->m_pNoticeDataList->GetAt(i);
			//SetData(_ABLE_POS_, i + 1, noticeData.GetValue(NoticeDataField::_ABLE_));
			SetData(_NUMBER_POS_, i + 1, noticeData.GetValue(NoticeDataField::_NUMBER_));
			SetData(_TEMPLATE_POS_, i + 1, noticeData.GetValue(NoticeDataField::_TEMPLATE_));
			SetData(_EVENTTIME_POS_, i + 1, noticeData.GetValue(NoticeDataField::_EVENTTIME_));
			SetData(_EVENTNAME_POS_, i + 1, noticeData.GetValue(NoticeDataField::_EVENTNAME_));
			SetData(_SUBTITLE1_POS_, i + 1, noticeData.GetValue(NoticeDataField::_SUBTITLE1_));
			SetData(_SUBTITLE2_POS_, i + 1, noticeData.GetValue(NoticeDataField::_SUBTITLE2_));
			SetData(_ENDINGTITLE1_POS_, i + 1, noticeData.GetValue(NoticeDataField::_ENDINGTITLE1_));
			SetData(_ENDINGTITLE2_POS_, i + 1, noticeData.GetValue(NoticeDataField::_ENDINGTITLE2_));
			SetData(_ENDINGTITLE3_POS_, i + 1, noticeData.GetValue(NoticeDataField::_ENDINGTITLE3_));
			SetData(_PICTO_POS_, i + 1, noticeData.GetValue(NoticeDataField::_PICTO_));
		}
		SetCellTypeRange(_ABLE_POS_+1, -1, _ABLE_POS_+1, -1, &m_cellChekBox);
	}

	return TRUE;
}

BOOL CNoticeListSpread::ImportExcel(CString strXlsFileName, CString &strError)
{

	if (!CFileUtils::ExistFile(strXlsFileName))
	{
		strError = strXlsFileName + _T("  not Exist!!!");

		return FALSE;
	}

	Book* book = xlCreateBook();
	book->setKey(L"Korean Broadcasting System", L"windows-242f2f0500c5e30e67b9686fa6hbd0m4");

	BOOL bResult = TRUE;
	BOOL bNotTextFound = FALSE;
	//	double value;
	CNoticeData data;
	INT nYear, nMonth, nDay, nHour, nMin, nSec;
	CTime timeLog;
	CString strAble;
	CString strNumber;
	CString strTemplate;
	CString strEventtime;
	CString strEventname;
	CString strSubtitle1;
	CString strSubtitle2;
	CString strEndingtitle1;
	CString strEndingtitle2;
	CString strEndingtitle3;
	CString strPicto;
	//BYTE pRawData[_RAW_DATA_LENGTH_];

	try
	{
		m_pStatus->m_pNoticeDataList->ResetContents(TRUE);

		if (book->load(strXlsFileName))
		{
			Sheet* sheet = book->getSheet(0);

			if (sheet)
			{
				for (INT nRow = 1; nRow < sheet->lastRow(); nRow++)
				{
					data.ResetContents(TRUE);

					//strAble = sheet->readStr(nRow, _ABLE_POS_);
					strNumber = sheet->readStr(nRow, _NUMBER_POS_);
					strTemplate = sheet->readStr(nRow, _TEMPLATE_POS_);
					strEventtime = sheet->readStr(nRow, _EVENTTIME_POS_);
					strEventname = sheet->readStr(nRow, _EVENTNAME_POS_);
					strSubtitle1 = sheet->readStr(nRow, _SUBTITLE1_POS_);
					strSubtitle2 = sheet->readStr(nRow, _SUBTITLE2_POS_);
					strEndingtitle1 = sheet->readStr(nRow, _ENDINGTITLE1_POS_);
					strEndingtitle2 = sheet->readStr(nRow, _ENDINGTITLE2_POS_);
					strEndingtitle3 = sheet->readStr(nRow, _ENDINGTITLE3_POS_);
					strPicto = sheet->readStr(nRow, _PICTO_POS_);

					//data.SetValue(NoticeDataField::_ABLE_, strAble);
					data.SetValue(NoticeDataField::_NUMBER_, strNumber);
					data.SetValue(NoticeDataField::_TEMPLATE_, strTemplate);
					data.SetValue(NoticeDataField::_EVENTTIME_, strEventtime);
					data.SetValue(NoticeDataField::_EVENTNAME_, strEventname);
					data.SetValue(NoticeDataField::_SUBTITLE1_, strSubtitle1);
					data.SetValue(NoticeDataField::_SUBTITLE2_, strSubtitle2);
					data.SetValue(NoticeDataField::_ENDINGTITLE1_, strEndingtitle1);
					data.SetValue(NoticeDataField::_ENDINGTITLE2_, strEndingtitle2);
					data.SetValue(NoticeDataField::_ENDINGTITLE3_, strEndingtitle3);
					data.SetValue(NoticeDataField::_PICTO_, strPicto);

					//::ZeroMemory(pRawData, _RAW_DATA_LENGTH_);
					//data.SetRawData(HexStringToHex(strRawData, 0, strRawData.GetLength() / 2, pRawData), strRawData.GetLength() / 2);
					//data.ParseLogData(m_pStatus, strError);

					//book->dateUnpack(sheet->readNum(nRow, _TIME_POS_ - 1), &nYear, &nMonth, &nDay, &nHour, &nMin, &nSec);

					//timeLog = CTime(nYear, nMonth, nDay, nHour, nMin, nSec);
					//data.SetValue(NoticeDataField::_TIME_STAMP_, timeLog.Format(_T("%Y/%m/%d %H:%M:%S")));

					m_pStatus->m_pNoticeDataList->AddData(data);

				}
			}
			else
			{
				strError = strXlsFileName + _T(" Import Failed!!!");
			}
		}

	}
	catch (CException* e)
	{
		strError = CString(book->errorMessage());
		bResult = FALSE;
	}

	book->release();

	UpdateData(FALSE);

	strError = strXlsFileName + _T(" Import Success!!!");

	return bResult;
}

BOOL CNoticeListSpread::ImportExcel(CString& strError)
{
	CFileDialog dlg(TRUE, BLANK_STRING);
	dlg.m_pOFN->lpstrDefExt = _T("xls");
	dlg.m_pOFN->lpstrFilter = _T("Excel Files(*.xls)\0*.xls\0All Files(*.*)\0*.*\0\0");

	BOOL bResult = FALSE;

	if (dlg.DoModal() == IDOK)
	{
		CString strXlsFileName = dlg.GetPathName();

		bResult = ImportExcel(strXlsFileName, strError);
	}

	return bResult;
}



BOOL CNoticeListSpread::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CString strBuffer;
	CEdit   *pEdit;
	SS_COORD nCol;
	SS_COORD nRow;


	switch (pMsg->message)
	{

	case WM_KEYDOWN:		// WM_CHAR로 하면 control key들은 먹지 않는다..

		switch (pMsg->wParam)
		{
		case VK_RETURN:
			//			SetEditMode(FALSE);
			break;

		case _T('C'):
			if (GetKeyState(VK_CONTROL) < 0)
			{
				/*
				nCol = GetCurrentCol();
				nRow = GetCurrentRow();

				ClipboardCopy();*/

				//else
				//{
				//	strBuffer = GetStringData(nCol,nRow);

				//	if(OpenClipboard())
				//	{
				//		HGLOBAL clipbuffer;
				//		EmptyClipboard();

				//		WCHAR *buffer;

				//		INT nSize = (strBuffer.GetLength()+1)*sizeof(WCHAR);

				//		clipbuffer = GlobalAlloc(GMEM_DDESHARE | GMEM_MOVEABLE,nSize); // Unicode이므로 2를 곱해본다

				//		buffer = (WCHAR *)GlobalLock(clipbuffer);

				//		::ZeroMemory(buffer,nSize);

				//		wcscpy(buffer,strBuffer.GetBuffer());

				//		strBuffer.ReleaseBuffer();			

				//		GlobalUnlock(clipbuffer);
				//		SetClipboardData(CF_TEXT,clipbuffer);
				//		CloseClipboard();
				//	}

				//}
			}
			break;

		case _T('V'):

			/*
			nCol = GetCurrentCol();
			nRow = GetCurrentRow();

			if(GetKeyState(VK_CONTROL) < 0 && nCol > ChannelDataField::INDEX_NUM)
			{
			ClipboardPaste();

			UpdateRow(nRow-1,TRUE);

			//	UpdateDataSheet(GetActiveSheet(),TRUE);*/
			//			}
			break;

		case _T('X'):

			/*
			nCol = GetCurrentCol();
			nRow = GetCurrentRow();


			if(GetKeyState(VK_CONTROL) < 0 && nCol > AliasDataField::PREFIX)
			{
			ClipboardCut();

			UpdateRow(nRow-1,TRUE);

			//UpdateDataSheet(GetActiveSheet(),TRUE);
			}*/
			break;

		case VK_F2:
			GetParent()->SendMessage(WM_SUPER_INOUT, 0, 0);
			return TRUE;
			break;

		}
		break;
	}


	return TSpread::PreTranslateMessage(pMsg);
}