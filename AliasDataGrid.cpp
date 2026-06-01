
#include "pch.h"
#include "resource.h"
#include "AliasDataGrid.h"
#include "Notice2018Dlg.h"
#include "NoticeData.h"

#define DROPLIST_DYNAMIC_LOAD		 110


BEGIN_MESSAGE_MAP(CAliasDataGrid, CUGCtrl)
	//{{AFX_MSG_MAP(CXPThemeDemoGrid)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CAliasDataGrid::CAliasDataGrid() : CListTemplateGrid<CNoticeData>()
{

	m_defFont.CreateFont(20, 0, 0, 0, 500, 0, 0, 0, 0, 0, 0, 0, 0, _T("맑은 고딕"));
	m_boldFont.CreateFont(14, 0, 0, 0, 500, 0, 0, 0, 0, 0, 0, 0, 0, _T("굴림"));

//	m_pBackUpList = new CNoticeDataList;

	m_pAliasStringList = new CStringList;
	m_pImageAliasStringList = new CStringList;
}

CAliasDataGrid::~CAliasDataGrid()
{
//	SAFE_DELETE(m_pBackUpList);
	SAFE_DELETE(m_pAliasStringList);
	SAFE_DELETE(m_pImageAliasStringList);
}

/***************************************************
OnSetup
This function is called just after the grid window
is created or attached to a dialog item.
It can be used to initially setup the grid
****************************************************/
void CAliasDataGrid::OnSetup()
{

	m_nRows = 0;
	m_nCols = 1;
	m_pImageAliasStringList->RemoveAll();
	

	CString strFpgFileName = m_NoticeData.GetValue(NoticeDataField::_TEMPLATE_);
	
	if (CFileUtils::ExistFile(strFpgFileName))
	{
		m_pHDdaVinci->Open(strFpgFileName, 1, ALIAS_GRID_PAGE_NUMBER);
		m_pHDdaVinci->GetAlias(m_pAliasStringList, ALIAS_GRID_PAGE_NUMBER);

		m_nRows = m_pAliasStringList->GetCount() - 1;  // 연령 알리아스가 빠져야 되므로 1을 뺀다.

		SetNumberRows(m_nRows);	  // 이것을 미리 해놓아야지 타이틀 텍스트가 써진다.

		m_nRows = 0;
		for (int i = NoticeDataField::_TIME_; i < NoticeDataField::_TEMPLATENUMBER_; i++)
		{
			CString strBuffer = NoticeDataFieldName[i];
			if (m_pAliasStringList->Find(NoticeDataFieldName[i]) != NULL)
			{
				QuickSetText(-1, m_nRows++, NoticeDataFieldName[i]);

				if (m_pHDdaVinci->GetCGXObject(NoticeDataFieldName[i], ALIAS_GRID_PAGE_NUMBER)->GetType() != CG_CMD_OBJECT_TEXT)
				{
					m_pImageAliasStringList->AddTail(NoticeDataFieldName[i]);
				}
			}
		}
	}


	SetNumberRows(m_nRows);
	SetNumberCols(m_nCols);

	CUGCell cell;

	SetDefFont(&m_defFont);

	//setup the grid widths and heights
	SetTH_NumberRows(1);
	SetSH_NumberCols(1);

	SetTH_Height(0);
	SetSH_Width(80);

	SetDoubleBufferMode(TRUE);
	SetUserSizingMode(2);

	SetDefRowHeight(25);

	//헤더 타이틀 설정

	GetHeadingDefault(&cell);
	cell.SetFont(&m_boldFont);
	SetHeadingDefault(&cell);

	SetColWidth(0, 400); // 입력내용

	SetEditable();

//	BestFit(0, m_nCols, m_nRows, UG_BESTFIT_AVERAGE);
//	EnableUpdate(TRUE);
//	SetMultiSelectMode(TRUE);

	this->SetVScrollMode(UG_SCROLLTRACKING);

//	EnableMenu(TRUE);

}

void CAliasDataGrid::SetEditable()
{
	int nRows = 0;

	for (int i = NoticeDataField::_TIME_; i < NoticeDataField::_TEMPLATENUMBER_; i++)
	{
		if (m_pAliasStringList->Find(NoticeDataFieldName[i]) != NULL)
		{
			CUGCell cell;
			GetCell(0, nRows, &cell);
			IsImageAlias(NoticeDataFieldName[i]) ? cell.SetParam(FALSE) : cell.SetParam(CELLTYPE_IS_EDITABLE);
			cell.SetAlignment(UG_ALIGNVCENTER | UG_ALIGNCENTER);
			SetRowHeight(nRows, 25);
			SetCell(0, nRows, &cell);
			nRows++;
		}
	}

}

void CAliasDataGrid::SetNoticeData(CNoticeData noticeData)
{
	m_NoticeData = noticeData;

	RefreshGrid();
}

bool CAliasDataGrid::IsImageAlias(CString strAlias)
{
	return (m_pImageAliasStringList->Find(strAlias.Trim()) != NULL);
}

void CAliasDataGrid::RefreshGrid()
{
	OnSetup();

	UpdateGridData(FALSE);
}


void CAliasDataGrid::SetDataSelectedCell(CString strData)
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

	for (long i = nStartCol; i <= nEndCol; i++)
	{
		UpdateColData(i, TRUE);
	}

	RedrawRange(nStartCol, nStartRow, nEndCol, nEndRow);
}

void CAliasDataGrid::SetDataSelectedCell(int nSelectedCol, CString strData)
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

	for (long i = nStartCol; i <= nEndCol; i++)
	{
		UpdateColData(i, TRUE);
	}

	RedrawRange(nStartCol, nStartRow, nEndCol, nEndRow);
}
void CAliasDataGrid::DrawSelection(int nRow, int nPrevRow)
{
	COLORREF clrBack;
	IsWindowEnabled() ? clrBack = CELL_COLOR_WHITE : clrBack = CELL_COLOR_LIGHTGRAY;
	
	if (nPrevRow > -1)
	{
		SetBackColor(nPrevRow,clrBack);
	}
	else
	{
		for (int i = 0; i < GetNumRows(); i++)
		{
			SetBackColor(i,clrBack);
		}
	}

	for (int j = 0; j < GetNumberCols(); j++)
	{
		QuickSetBackColor(j, nRow, _COLOR_SELECT_);
	}
	RedrawAll();
}

void CAliasDataGrid::SetGridColor(COLORREF clrRef)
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

void CAliasDataGrid::UpdateRowData(long row, BOOL bSave)
{

	//CUGCell cell;
	//CString strBuffer;
	//INT nResult;
	//INT nCheck;

	//CNoticeData Data;

	//if (!bSave)
	//{
	//	Data = m_pList->GetAt(row);

	//	for (UINT j = 0; j < Data.GetFieldNum(); j++)
	//	{
	//		if (Data.GetFieldName(j) != Data.GetFieldName(NoticeDataField::_ABLE_))
	//		{
	//			QuickSetText(j, row, Data.GetValue(Data.GetFieldName(j)));
	//		}
	//		else
	//		{
	//			GetCell(j, row, &cell);
	//			BOOL bDQ = (BOOL)(Data.GetVarValue(j));
	//			bDQ ? cell.SetNumber(1) : cell.SetNumber(0);
	//			SetCell(j, row, &cell);
	//		}

	//	}
	//	//		DrawSelection(m_pList->GetCurrentDataIndex() < 0 ? 0 : m_pList->GetCurrentDataIndex(),-1);
	//}
	//else
	//{
	//	Data = m_pList->GetAt(row);

	//	for (UINT j = 0; j < Data.GetFieldNum(); j++)
	//	{
	//		if (Data.GetFieldName(j) != Data.GetFieldName(NoticeDataField::_ABLE_))
	//		{
	//			QuickGetText(j, row, &strBuffer);
	//			Data.SetValue(Data.GetFieldName(j), strBuffer);
	//		}
	//		else
	//		{
	//			GetCell(j, row, &cell);

	//			nResult = cell.GetNumber(&nCheck);

	//			if (nResult == UG_ERROR)
	//			{
	//				Data.SetVarValue(j, (LPARAM)0);
	//			}

	//			if (nResult == UG_SUCCESS)
	//			{
	//				Data.SetVarValue(j, (LPARAM)(nCheck));
	//			}

	//		}
	//	}

	//	//Data.CalcScore();

	//	if (Data.GetKey() != BLANK_STRING || !Data.IsEmpty())
	//	{
	//		m_pList->UpdateData(Data);
	//	}
	//}
}
void CAliasDataGrid::UpdateColData(long col, BOOL bSave)
{

	CUGCell cell;
	CString strBuffer;



	if (!bSave)
	{
		int nRow = 0;

		for (int i = NoticeDataField::_TIME_; i < NoticeDataField::_TEMPLATENUMBER_; i++)
		{
			if (m_pAliasStringList->Find(NoticeDataFieldName[i]) != NULL)
			{
				if (IsImageAlias(NoticeDataFieldName[i]))
				{
					strBuffer = m_NoticeData.GetValue(i);
					strBuffer = CFileUtils::ExtractFileName(m_NoticeData.GetValue(i));
					QuickSetText(0, nRow++,CFileUtils::ExtractFileName(m_NoticeData.GetValue(i)));
				}
				else
				{
					QuickSetText(0, nRow++, m_NoticeData.GetValue(i));
				}
				

			}
			
		}
	}
	else
	{
		int nLastRow = GetNumberRows();

		for (int nRow = 0; nRow <= nLastRow; nRow++)
		{
			CString strFieldName = QuickGetText(-1, nRow);
			CString strValue = QuickGetText(0, nRow);

			if (m_pAliasStringList->Find(strFieldName) != NULL)
			{
				if (!IsImageAlias(strFieldName))
				{
					m_NoticeData.SetValue(strFieldName, strValue);
				}				
			}

		}
		//if (m_NoticeData.IsEmpty())
		//{
		//	m_pList->UpdateData(m_NoticeData);
		//}
	}
}


void CAliasDataGrid::ClearGrid(BOOL bDataClear)
{
	CUGCell cell;

	for (INT nRow = 0; nRow < GetNumberRows(); nRow++)
	{
		for (INT nCol = 0; nCol < GetNumberCols(); nCol++)
		{
			QuickSetText(nCol, nRow, BLANK_STRING);
		}
	}
	if (bDataClear) m_pList->Clear();
	RedrawAll();
}

void CAliasDataGrid::UpdateGridData(BOOL bSave)
{

	CUGCell cell;
	CString strBuffer;

	if (!bSave)
	{
		ClearGrid(FALSE);
		for (UINT i = 0; i < 1; i++)
		{
			UpdateColData(i, bSave);
		}
		DrawSelection(m_pList->GetCurrentDataIndex() < 0 ? 0 : m_pList->GetCurrentDataIndex(), -1);
	}
	else
	{
		for (UINT i = 0; i < 1; i++)
		{
			UpdateColData(i, bSave);
		}

	}
}

int	CAliasDataGrid::InsertRow(long row){

	//CUGCell cell;

	//if (row > m_GI->m_numberRows)
	//	return UG_ERROR;

	////find the datasource
	//CUGDataSource * ds = NULL;
	//ds = m_GI->m_defDataSource;

	//int rt = ds->InsertRow(row);
	//if (rt == UG_SUCCESS)
	//{
	//	SetNumberRows(m_GI->m_numberRows + 1);
	//}

	////GetCell(_COMBOBOX_COL_NUM_, row, &cell);
	////cell.SetParam(DROPLIST_DYNAMIC_LOAD);
	////cell.SetCellType(UGCT_DROPLIST);
	////SetCell(_COMBOBOX_COL_NUM_, row, &cell);


	////QuickSetCellType(_CHECKBOX_COL_NUM_, row, UGCT_CHECKBOX);
	////QuickSetCellTypeEx(_CHECKBOX_COL_NUM_, row, UGCT_CHECKBOXCHECKMARK);
	////QuickSetAlignment(_CHECKBOX_COL_NUM_, row, UG_ALIGNCENTER | UG_ALIGNVCENTER);

	//CNoticeData Data;

	//m_pList->InsertData(row, Data);

	//UpdateGridData(FALSE);

	//return rt;
	return 0;
}

void CAliasDataGrid::UpdateNumber()
{
}

/***************************************************
****************************************************/

#ifdef _WIN64
int CAliasDataGrid::OnCellTypeNotify(long ID, int col, long row, long msg, LONG_PTR param){
#else
int CAliasDataGrid::OnCellTypeNotify(long ID, int col, long row, long msg, long param){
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
int CAliasDataGrid::OnDropList(long ID, int col, long row, long msg, LONG_PTR param)
#else
int CAliasDataGrid::OnDropList(long ID, int col, long row, long msg, long param)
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
int CAliasDataGrid::OnCheckbox(long ID, int col, long row, long msg, LONG_PTR param)
#else
int CAliasDataGrid::OnCheckbox(long ID, int col, long row, long msg, long param)
#endif
{
	//CUGCell cell;
	//GetCell(col, row, &cell);
	//int nCellTypeIndex = cell.GetCellType();
	//int nParam = cell.GetParam();
	//double dbCheck;
	//INT nCheckNumber;
	//INT nResult;
	//CString strBackNumber;
	//BOOL bValue;

	//nResult = cell.GetNumber(&dbCheck);

	//if (nResult == UG_ERROR)
	//{
	//	bValue = FALSE;
	//}
	//if (nResult == UG_SUCCESS)
	//{
	//	bValue = (dbCheck == 0 ? FALSE : TRUE);
	//}
	//UpdateRowData(row, TRUE);

	//CNoticeData Data = m_pList->GetAt(row);

	//Data.SetVarValue(NoticeDataField::_ABLE_, (LPARAM)(bValue));

	//m_pList->UpdateData(Data);

	return TRUE;
}

/***************************************************
****************************************************/
int CAliasDataGrid::OnEditFinish(int col, long row, CWnd* edit, LPCTSTR string, BOOL cancelFlag){

	CUGCell cell;
	INT nIndex = -1;
	BOOL bResult = TRUE;
	GetCell(GetCurrentCol(), GetCurrentRow(), &cell);
	int nCellTypeIndex = cell.GetCellType();

	CString strBuffer;

	QuickSetText(col, row, string);

	INT nID = this->GetDlgCtrlID();

	CString strTemp = CString(string);
	GRID_ARG GridArg;

	strTemp.Trim();

	m_pList->SetCurrentDataIndex(row);

	UpdateColData(col, TRUE);

	return bResult;
}

/***************************************************
****************************************************/
void CAliasDataGrid::OnLClicked(int col, long row, int updn, RECT *rect, POINT *point, BOOL processed)
{
	if (updn != 1)   // 마우스 업(1)일 때만 처리 ? 다운(0)과 업(1) 두 번 호출되므로 중복 방지
		return;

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
void CAliasDataGrid::OnRClicked(int col, long row, int updn, RECT *rect, POINT *point, BOOL processed){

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
void CAliasDataGrid::OnDClicked(int col, long row, RECT *rect, POINT *point, BOOL processed){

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

int CAliasDataGrid::OnMenuStart(int col, long row, int section)
{
	if (section == UG_GRID && col >= 0)
	{
		CMenu* pMenu = GetPopupMenu();

		EmptyMenu();

		//AddMenuItem(POPUP_MENU_CUT, _T("Cut"));
		//AddMenuItem(POPUP_MENU_COPY, _T("Copy"));
		//AddMenuItem(POPUP_MENU_PASTE, _T("Paste"));

		//pMenu->AppendMenu(MF_SEPARATOR);
		//AddMenuItem(POPUP_MENU_INSERT_ROW, _T("Insert Row"));
		//AddMenuItem(POPUP_MENU_DELETE_ROW, _T("Delete Row"));

		//pMenu->AppendMenu(MF_SEPARATOR);

		//AddMenuItem(POPUP_MENU_SORT_BACKNUMBER_ASC, _T("Sort Back Number Ascend"));
		//AddMenuItem(POPUP_MENU_SORT_BACKNUMBER_DES, _T("Sort Back Number Descend"));
		//AddMenuItem(POPUP_MENU_SORT_NAME_ASC, _T("Sort Name Ascend"));
		//AddMenuItem(POPUP_MENU_SORT_NAME_DES, _T("Sort Name Descend"));

		//pMenu->AppendMenu(MF_SEPARATOR);

		//AddMenuItem(POPUP_MENU_SELECTED_GROUP_APPLY, _T("Selected Cell Apply Group Name"));

		//pMenu->AppendMenu(MF_SEPARATOR);

		//AddMenuItem(POPUP_MENU_NAME_COPY,_T("Name Copy"));

		//AddMenuItem(POPUP_MENU_SELECTED_CLEAR, _T("Selected Cell Clear"));

		//AddMenuItem(POPUP_MENU_CLEAR, _T("Clear All"));

		//if (!m_pBackUpList->IsEmpty())
		//{
		//	AddMenuItem(POPUP_MENU_RESTORE, _T("Restore"));
		//}
		//else
		//{
		//	pMenu->AppendMenu(MF_GRAYED, POPUP_MENU_RESTORE, _T("Restore"));
		//}
	}
	return TRUE;
}
void CAliasDataGrid::OnMenuCommand(int col, long row, int section, int item)
{
	//CString strGroupName;

	//CNotice2018Dlg *pDlg = reinterpret_cast<CNotice2018Dlg*>(AfxGetMainWnd());



	//if (section == UG_GRID)
	//{
	//	CNoticeData tempObject;

	//	switch (item)
	//	{
	//	//case POPUP_MENU_CUT: CutSelected(); break;

	//	//case POPUP_MENU_COPY: CopySelected(); break;

	//	//case POPUP_MENU_PASTE: Paste(); break;

	//	//case POPUP_MENU_INSERT_ROW: InsertRow(GetCurrentRow()); SetEditable(); break;

	//	//case POPUP_MENU_DELETE_ROW: DeleteRow(GetCurrentRow()); SetEditable(); break;

	//		//case POPUP_MENU_SORT_BACKNUMBER_ASC: m_pList->SortData(tempObject.GetFieldName(PlayerDataIndex::BACKNUMBER), TRUE); UpdateGridData(FALSE); break;

	//		//case POPUP_MENU_SORT_BACKNUMBER_DES: m_pList->SortData(tempObject.GetFieldName(PlayerDataIndex::BACKNUMBER), FALSE); UpdateGridData(FALSE); break;

	//	//case POPUP_MENU_SORT_NAME_ASC: m_pList->SortData(tempObject.GetFieldName(NoticeDataField::_EVENTNAME_), TRUE); UpdateGridData(FALSE); break;

	//	//case POPUP_MENU_SORT_NAME_DES: m_pList->SortData(tempObject.GetFieldName(NoticeDataField::_EVENTNAME_), FALSE); UpdateGridData(FALSE); break;

	//		//case POPUP_MENU_SELECTED_GROUP_APPLY:
	//		//	if (IDYES == MessageBox(_T("선택된 셀의 데이터의 그룹을 변경 하시겠습니까?"), _T("경고"), MB_YESNO | MB_ICONEXCLAMATION))
	//		//	{
	//		//		*((CPlayerDataList*)m_pBackUpList) = *((CPlayerDataList*)m_pList);

	//		//		pDlg->GetDlgItem(IDC_COMBO_GROUP_NAMES)->GetDlgItem(1001)->GetWindowText(strGroupName);

	//		//		SetDataSelectedCell(PlayerDataIndex::GROUP_NAME, strGroupName);
	//		//	}
	//		//	break;

	//	//case POPUP_MENU_SELECTED_CLEAR:
	//	//	if (IDYES == MessageBox(_T("선택된 셀의 데이터를 모두 지우시겠습니까?"), _T("경고"), MB_YESNO | MB_ICONEXCLAMATION))
	//	//	{
	//	//		*((CNoticeDataList*)m_pBackUpList) = *((CNoticeDataList*)m_pList);
	//	//		SetDataSelectedCell(BLANK_STRING);
	//	//	}
	//	//	break;

	//	//case POPUP_MENU_CLEAR:
	//	//	if (IDYES == MessageBox(_T("그리드의 데이터를 모두 지우시겠습니까?"), _T("경고"), MB_YESNO | MB_ICONEXCLAMATION))
	//	//	{
	//	//		*((CNoticeDataList*)m_pBackUpList) = *((CNoticeDataList*)m_pList);
	//	//		m_pList->Clear();
	//	//		UpdateGridData(FALSE);
	//	//	}
	//	//	break;

	//	//case POPUP_MENU_RESTORE:
	//	//	*((CNoticeDataList*)m_pList) = *((CNoticeDataList*)m_pBackUpList);
	//	//	m_pBackUpList->Clear();
	//	//	UpdateGridData(FALSE);
	//	//	break;

	//	default:
	//		break;
	//	}

	//}
}
