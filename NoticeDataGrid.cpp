
#include "pch.h"
#include "resource.h"
#include "NoticeDataGrid.h"
#include "Notice2018Dlg.h"

#define DROPLIST_DYNAMIC_LOAD		 110


BEGIN_MESSAGE_MAP(CNoticeDataGrid, CUGCtrl)
	//{{AFX_MSG_MAP(CXPThemeDemoGrid)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CNoticeDataGrid::CNoticeDataGrid() : CListTemplateGrid<CNoticeData>()
{

//	CNoticeData tempObject;
	m_nCols = NoticeDataField::_COMMENT_ + 1;//  tempObject.GetFieldNum();
	m_nRows = 100;

	_CHECKBOX_COL_NUM_ = NoticeDataField::_ABLE_;

	m_pBackUpList = new CNoticeDataList;
}

CNoticeDataGrid::~CNoticeDataGrid()
{
	SAFE_DELETE(m_pBackUpList);
}

/***************************************************
OnSetup
This function is called just after the grid window
is created or attached to a dialog item.
It can be used to initially setup the grid
****************************************************/
void CNoticeDataGrid::OnSetup()
{
	CNoticeData tempObject;

	CUGCell cell;

	//setup the fonts
	m_defFont.CreateFont(20, 0, 0, 0, 500, 0, 0, 0, 0, 0, 0, 0, 0, _T("맑은 고딕"));
	m_boldFont.CreateFont(14, 0, 0, 0, 500, 0, 0, 0, 0, 0, 0, 0, 0, _T("굴림"));
	SetDefFont(&m_defFont);

	//setup the grid widths and heights
	SetTH_NumberRows(1);
	SetSH_NumberCols(0);

	SetTH_Height(20);
	SetSH_Width(0);

	SetNumberRows(m_nRows);
	SetNumberCols(m_nCols);

	SetDoubleBufferMode(TRUE);
	SetUserSizingMode(2);

	SetDefRowHeight(30);

	//헤더 타이틀 설정

	GetHeadingDefault(&cell);
	cell.SetFont(&m_boldFont);
	SetHeadingDefault(&cell);


	for (UINT i = 0; i <= NoticeDataField::_COMMENT_; i++)
	{
//0		CString strBuffer = tempObject.GetFieldName(i);
		QuickSetText(i, -1, NoticeDataFieldName[i]);
		//	SetColWidth(i,tempObject.GetFieldName(i).GetLength()*8);
	}

	SetColWidth(NoticeDataField::_NUMBER_, 30); // No
	SetColWidth(NoticeDataField::_ABLE_, 30); //사용
	SetColWidth(NoticeDataField::_TEMPLATE_, 200); // 템플릿
	SetColWidth(NoticeDataField::_CONTENTS_, 1000); // 시간정보
	SetColWidth(NoticeDataField::_COMMENT_, 400); // 시간정보

	int nRows = GetNumberRows();

	for (int j = 0; j < nRows ; j++)
	{
		QuickSetCellType(_CHECKBOX_COL_NUM_, j, UGCT_CHECKBOX);
		QuickSetCellTypeEx(_CHECKBOX_COL_NUM_, j, UGCT_CHECKBOXCHECKMARK);
		QuickSetAlignment(_CHECKBOX_COL_NUM_, j, UG_ALIGNVCENTER | UG_ALIGNCENTER);
	}

	SetEditable();

	BestFit(0, m_nCols, m_nRows, UG_BESTFIT_AVERAGE);
	EnableUpdate(TRUE);
	SetMultiSelectMode(TRUE);

	this->SetVScrollMode(UG_SCROLLTRACKING);

	EnableMenu(TRUE);

}

void CNoticeDataGrid::DrawSelection(int nRow, int nPrevRow)
{
	COLORREF clrBack;
	IsWindowEnabled() ? clrBack = CELL_COLOR_WHITE : clrBack = CELL_COLOR_LIGHTGRAY;

	if (nPrevRow > -1)
	{
		SetBackColor(nPrevRow, clrBack);
	}
	else
	{
		for (int i = 0; i < GetNumRows(); i++)
		{
			SetBackColor(i, clrBack);
		}
	}

	for (int j = 0; j < GetNumberCols(); j++)
	{
		QuickSetBackColor(j, nRow, _COLOR_SELECT_);
	}
	RedrawAll();
}


void CNoticeDataGrid::SetGridColor(COLORREF clrRef)
{   
//	IsWindowEnabled() ? clrRef = CELL_COLOR_WHITE : clrRef = CELL_COLOR_LIGHTGRAY;

	int nCols = GetNumberCols();
	int nRows = GetNumberRows();

	for (int i = 0; i < nRows; i++)
		for (int j = 0; j < nCols; j++)
		{
			QuickSetBackColor(j, i, clrRef);
		}

	RedrawAll();
}


void CNoticeDataGrid::SetEditable()
{
	CUGCell cell;
	int nRows = GetNumberRows();
	int nCols = GetNumberCols();

	for (int j = 0; j < nRows; j++)
	{
		SetRowHeight(j, 30);
		for (int i = 0; i < nCols; i++)
		{
			if (i == _CHECKBOX_COL_NUM_)
			{
				cell.SetParam(CELLTYPE_IS_EDITABLE);
				SetCell(i, j, &cell);
				QuickSetCellType(_CHECKBOX_COL_NUM_, j, UGCT_CHECKBOX);
				QuickSetCellTypeEx(_CHECKBOX_COL_NUM_, j, UGCT_CHECKBOXCHECKMARK);
				QuickSetAlignment(_CHECKBOX_COL_NUM_, j, UG_ALIGNVCENTER | UG_ALIGNCENTER);
			}
			else
			{
				GetCell(i, j, &cell);
				(i != NoticeDataField::_COMMENT_) ? cell.SetParam(FALSE) : cell.SetParam(CELLTYPE_IS_EDITABLE);
				cell.SetAlignment(UG_ALIGNVCENTER | UG_ALIGNCENTER);
				SetCell(i, j, &cell);
			}
		}
	}

}

void CNoticeDataGrid::SetDataSelectedCell(CString strData)
{
	int nStartCol = -1;
	int nEndCol = -1;
	long nStartRow = -1;
	long nEndRow = -1;
	int nCol;
	long nRow;
	int nResult = EnumFirstSelected(&nCol, &nRow);

	if (nResult == UG_SUCCESS)
	{
		nStartCol = nCol;
		nStartRow = nRow;
	}

	while (nResult == UG_SUCCESS)
	{
		QuickSetText(nCol, nRow, strData);

		nResult = EnumNextSelected(&nCol, &nRow);

		if (nResult == UG_SUCCESS)
		{
			nEndCol = nCol;
			nEndRow = nRow;
		}
		//	UpdateRowData(nRow,TRUE);
	}

	for (long i = nStartRow; i <= nEndRow; i++)
	{
		UpdateRowData(i, TRUE);
	}

	RedrawRange(nStartCol, nStartRow, nEndCol, nEndRow);
}

void CNoticeDataGrid::SetDataSelectedCell(int nSelectedCol, CString strData)
{
	int nStartCol = -1;
	int nEndCol = -1;
	long nStartRow = -1;
	long nEndRow = -1;
	int nCol;
	long nRow;
	int nResult = EnumFirstSelected(&nCol, &nRow);

	if (nResult == UG_SUCCESS)
	{
		nStartCol = nCol;
		nStartRow = nRow;
	}

	while (nResult == UG_SUCCESS)
	{
		QuickSetText(nSelectedCol, nRow, strData);

		nResult = EnumNextSelected(&nCol, &nRow);

		if (nResult == UG_SUCCESS)
		{
			nEndCol = nCol;
			nEndRow = nRow;
		}
		//	UpdateRowData(nRow,TRUE);
	}

	for (long i = nStartRow; i <= nEndRow; i++)
	{
		UpdateRowData(i, TRUE);
	}

	RedrawRange(nStartCol, nStartRow, nEndCol, nEndRow);
}

void CNoticeDataGrid::UpdateRowData(long row, BOOL bSave)
{

	CUGCell cell;
	CString strBuffer;
	CString strValue; 
	INT nResult;
	INT nCheck;

	CNoticeData Data;

	if (!bSave)
	{
		Data = m_pList->GetAt(row);

		for (UINT i = 0; i <= NoticeDataField::_COMMENT_ ; i++)
		{
			if (i != NoticeDataField::_ABLE_)
			{
				if (i == NoticeDataField::_TEMPLATE_)
				{
					QuickSetText(i, row, CFileUtils::ExtractFileName(Data.GetValue(i)));
				}
				else
				{
					QuickSetText(i, row, Data.GetValue(i));
				}
				
			}
			else
			{
				GetCell(i, row, &cell);
				CString strAble = Data.GetValue(i);				
				(strAble.CompareNoCase(TRUE_STRING2) == 0) ? cell.SetNumber(1) : cell.SetNumber(0);
				SetCell(i, row, &cell);
			}

		}
		//		DrawSelection(m_pList->GetCurrentDataIndex() < 0 ? 0 : m_pList->GetCurrentDataIndex(),-1);
	}
	else
	{
		Data = m_pList->GetAt(row);

		for (int i = NoticeDataField::_ABLE_; i <= NoticeDataField::_COMMENT_; i++)
		{
			if (i == NoticeDataField::_ABLE_)
			{

				GetCell(NoticeDataField::_ABLE_, row, &cell);

				nResult = cell.GetNumber(&nCheck);

				if (nResult == UG_ERROR)
				{
					Data.SetVarValue(NoticeDataField::_ABLE_, (LPARAM)0);
				}

				if (nResult == UG_SUCCESS)
				{
					if (nCheck == 0)
					{
						Data.SetValue(NoticeDataField::_ABLE_, FALSE_STRING2);
					}
					else
					{
						Data.SetValue(NoticeDataField::_ABLE_, TRUE_STRING2);
					}
				}
			}
			else if (i == NoticeDataField::_COMMENT_)
			{
				strValue = QuickGetText(i, row);
				Data.SetValue(i, strValue);
			}

		}

	}

	if (Data.GetKey() != BLANK_STRING || !Data.IsEmpty())
	{
		m_pList->UpdateData(Data);
	}

}


void CNoticeDataGrid::ClearGrid(BOOL bDataClear)
{
	CUGCell cell;

	for (INT nRow = 0; nRow < GetNumberRows(); nRow++)
	{
		for (INT nCol = 0; nCol < GetNumberCols(); nCol++)
		{
			if (nCol == _CHECKBOX_COL_NUM_)
			{
				QuickSetCellType(nCol, nRow, UGCT_CHECKBOX);
				QuickSetCellTypeEx(nCol, nRow, UGCT_CHECKBOXCHECKMARK);
				QuickSetAlignment(nCol, nRow, UG_ALIGNCENTER | UG_ALIGNVCENTER);
				QuickSetNumber(nCol, nRow, 0.0);
			}

			QuickSetText(nCol, nRow, BLANK_STRING);
		}
	}
	if (bDataClear) m_pList->Clear();
	RedrawAll();
}

void CNoticeDataGrid::UpdateGridData(BOOL bSave)
{

	CUGCell cell;
	CString strBuffer;



	if (!bSave)
	{
		ClearGrid(FALSE);
		for (UINT i = 0; i < m_pList->Size(); i++)
		{
			UpdateRowData(i, bSave);
		}
		DrawSelection(m_pList->GetCurrentDataIndex() < 0 ? 0 : m_pList->GetCurrentDataIndex(), -1);
	}
	else
	{
		for (UINT i = 0; i < GetNumberRows(); i++)
		{
			UpdateRowData(i, bSave);
		}

	}
}

int	CNoticeDataGrid::InsertRow(long row){

	CUGCell cell;

	if (row > m_GI->m_numberRows)
		return UG_ERROR;

	//find the datasource
	CUGDataSource * ds = NULL;
	ds = m_GI->m_defDataSource;

	int rt = ds->InsertRow(row);
	if (rt == UG_SUCCESS)
	{
		SetNumberRows(m_GI->m_numberRows + 1);
	}

	QuickSetCellType(_CHECKBOX_COL_NUM_, row, UGCT_CHECKBOX);
	QuickSetCellTypeEx(_CHECKBOX_COL_NUM_, row, UGCT_CHECKBOXCHECKMARK);
	QuickSetAlignment(_CHECKBOX_COL_NUM_, row, UG_ALIGNCENTER | UG_ALIGNVCENTER);

	CNoticeData Data;

	m_pList->InsertData(row, Data);

	UpdateGridData(FALSE);

	return rt;
}

void CNoticeDataGrid::UpdateNumber()
{
	for (int i = 0; i < GetNumberRows(); i++)
	{
		QuickSetText(-1, i, GETSTR(i + 1));
	}
	RedrawAll();
}

/***************************************************
****************************************************/
#ifdef _WIN64
int CNoticeDataGrid::OnCellTypeNotify(long ID, int col, long row, long msg, LONG_PTR param){
#else
int CNoticeDataGrid::OnCellTypeNotify(long ID, int col, long row, long msg, long param){
#endif

	if (ID == UGCT_DROPLIST){
		return OnDropList(ID, col, row, msg, param);
	}

	if (ID == UGCT_CHECKBOX){
		return OnCheckbox(ID, col, row, msg, param);
	}

	return TRUE;
}

/***************************************************
****************************************************/
#ifdef _WIN64
int CNoticeDataGrid::OnDropList(long ID, int col, long row, long msg, LONG_PTR param)
#else
int CNoticeDataGrid::OnDropList(long ID, int col, long row, long msg, long param)
#endif
{

	//CUGCell cell;
	//GetCell(col, row, &cell);
	//int nCellTypeIndex = cell.GetCellType();
	//int nParam = cell.GetParam();

	//if (nParam == DROPLIST_DYNAMIC_LOAD)
	//{
	//	if (msg == UGCT_DROPLISTSTART)
	//	{
	//		CStringList* pList = (CStringList*)param;

	//		CString string;
	//		for (POSITION pos = m_pStatus->m_pSLGroupNames->GetHeadPosition(); pos != NULL;)
	//		{
	//			CString StringData = static_cast<CString>(m_pStatus->m_pSLGroupNames->GetNext(pos));
	//			pList->AddTail(StringData);
	//		}

	//	}
	//}
	//UpdateRowData(row, TRUE);
	////	GetParent()->SendMessage(UWM_DATA_CHANGED,0,0);
	return TRUE;
}

/***************************************************
****************************************************/
#ifdef _WIN64
int CNoticeDataGrid::OnCheckbox(long ID, int col, long row, long msg, LONG_PTR param)
#else
int CNoticeDataGrid::OnCheckbox(long ID, int col, long row, long msg, long param)
#endif
{
	CUGCell cell;
	GetCell(col, row, &cell);

	UpdateRowData(row, TRUE);

	return TRUE;
}

/***************************************************
****************************************************/
int CNoticeDataGrid::OnEditFinish(int col, long row, CWnd* edit, LPCTSTR string, BOOL cancelFlag){

	CUGCell cell;
	INT nIndex = -1;
	BOOL bResult = TRUE;
	GetCell(GetCurrentCol(), GetCurrentRow(), &cell);
	int nCellTypeIndex = cell.GetCellType();
	CNoticeData noticeData;
	CString strBuffer;

	QuickSetText(col, row, string);

	INT nID = this->GetDlgCtrlID();

	CString strTemp = CString(string);
	GRID_ARG GridArg;

	strTemp.Trim();

	m_pList->SetCurrentDataIndex(row);

	UpdateRowData(row, TRUE);

	return bResult;
}

/***************************************************
****************************************************/
void CNoticeDataGrid::OnLClicked(int col, long row, int updn, RECT *rect, POINT *point, BOOL processed)
{
//	if (updn != 0) return;	
	CUGCell cell;
	GetCell(col, row, &cell);
	int nCellTypeIndex = cell.GetCellType();

	GRID_ARG Grid_Arg;

	INT nID = this->GetDlgCtrlID();

	Grid_Arg.nCol = col;
	Grid_Arg.nRow = row;

	 
	AfxGetMainWnd()->SendMessage(WM_GRID_LBUTTON_CLICKED, (WPARAM)nID, (LPARAM)&Grid_Arg);

	DrawSelection(row, -1);

	return;

}

/***************************************************
****************************************************/
void CNoticeDataGrid::OnRClicked(int col, long row, int updn, RECT *rect, POINT *point, BOOL processed){

//	if (updn != 0) return;	
	CUGCell cell;
	GetCell(col, row, &cell);
	int nCellTypeIndex = cell.GetCellType();

	DrawSelection(row, -1);

	//if(nCellTypeIndex == m_nProgressIndex || nCellTypeIndex == m_nAdvProressIndex1 
	//	|| nCellTypeIndex == m_nAdvProressIndex2 || nCellTypeIndex == m_nAdvProressIndex3){
	//	long val;
	//	cell.GetNumber(&val);
	//	val -=cell.GetParam();;
	//	if(val < 0)
	//		val = 100;
	//	cell.SetNumber(val);
	//	SetCell(col,row,&cell);
	//	RedrawCell(col,row);
	//}
}

/***************************************************
****************************************************/
void CNoticeDataGrid::OnDClicked(int col, long row, RECT *rect, POINT *point, BOOL processed){

	CUGCell cell;
	GetCell(col, row, &cell);
	int nCellTypeIndex = cell.GetCellType();
	int nParam = cell.GetParam();
	CString string;
	if (cell.GetLabelText() != NULL)
		string = cell.GetLabelText();

	if (nParam == CELLTYPE_IS_EDITABLE || string == _T("CELLTYPE_IS_EDITABLE"))
	{
		StartEdit();
	}
}



/***************************************************
****************************************************/

int CNoticeDataGrid::OnMenuStart(int col, long row, int section)
{
	if (section == UG_GRID && col >= 0)
	{
		CMenu* pMenu = GetPopupMenu();

		EmptyMenu();

		AddMenuItem(POPUP_MENU_CUT, _T("Cut"));
		AddMenuItem(POPUP_MENU_COPY, _T("Copy"));
		AddMenuItem(POPUP_MENU_PASTE, _T("Paste"));

		pMenu->AppendMenu(MF_SEPARATOR);
//		AddMenuItem(POPUP_MENU_INSERT_ROW, _T("Insert Row"));
		AddMenuItem(POPUP_MENU_DELETE_ROW, _T("Delete Row"));

		pMenu->AppendMenu(MF_SEPARATOR);

		//AddMenuItem(POPUP_MENU_SORT_BACKNUMBER_ASC, _T("Sort Back Number Ascend"));
		//AddMenuItem(POPUP_MENU_SORT_BACKNUMBER_DES, _T("Sort Back Number Descend"));
//		AddMenuItem(POPUP_MENU_SORT_NAME_ASC, _T("Sort Name Ascend"));
//		AddMenuItem(POPUP_MENU_SORT_NAME_DES, _T("Sort Name Descend"));

//		pMenu->AppendMenu(MF_SEPARATOR);

		//AddMenuItem(POPUP_MENU_SELECTED_GROUP_APPLY, _T("Selected Cell Apply Group Name"));

//		pMenu->AppendMenu(MF_SEPARATOR);

		//AddMenuItem(POPUP_MENU_NAME_COPY,_T("Name Copy"));

//		AddMenuItem(POPUP_MENU_SELECTED_CLEAR, _T("Selected Cell Clear"));

		AddMenuItem(POPUP_MENU_CLEAR, _T("Clear All"));

		if (!m_pBackUpList->IsEmpty())
		{
			AddMenuItem(POPUP_MENU_RESTORE, _T("Restore"));
		}
		else
		{
			pMenu->AppendMenu(MF_GRAYED, POPUP_MENU_RESTORE, _T("Restore"));
		}
	}
	return TRUE;
}
void CNoticeDataGrid::OnMenuCommand(int col, long row, int section, int item)
{
	CString strGroupName;

	CNotice2018Dlg *pDlg = reinterpret_cast<CNotice2018Dlg*>(AfxGetMainWnd());



	if (section == UG_GRID)
	{
		CNoticeData tempObject;

		switch (item)
		{
		case POPUP_MENU_CUT: CutSelected(); break;

		case POPUP_MENU_COPY: CopySelected(); break;

		case POPUP_MENU_PASTE: Paste(); break;

		//case POPUP_MENU_INSERT_ROW: InsertRow(GetCurrentRow()); SetEditable(); break;

		case POPUP_MENU_DELETE_ROW: 

			DeleteRow(row);

			for (int i = 0; i < m_pList->Size(); i++)
			{
				CNoticeData noticeData = m_pList->GetAt(i);
				noticeData.SetValue(NoticeDataField::_NUMBER_, GETSTR(i + 1));
				m_pList->UpdateData(noticeData);
			}
			UpdateGridData(FALSE);

	//		SetEditable(); 
			
			break;

		case POPUP_MENU_CLEAR:
			if (IDYES == MessageBox(_T("그리드의 데이터를 모두 지우시겠습니까?"), _T("경고"), MB_YESNO | MB_ICONEXCLAMATION))
			{
				*((CNoticeDataList*)m_pBackUpList) = *((CNoticeDataList*)m_pList);
				m_pList->Clear();
				UpdateGridData(FALSE);
			}
			break;

		case POPUP_MENU_RESTORE:
			*((CNoticeDataList*)m_pList) = *((CNoticeDataList*)m_pBackUpList);
			m_pBackUpList->Clear();
			UpdateGridData(FALSE);
			break;

		default:
			break;
		}

	}
}
