#pragma once

using namespace std;

#include <vector>
#include "NoticeData.h"


//#define _NOTICEDATAGRID_COL_NUM_ = 0;
//#define  _COMBOBOX_COL_NUM_ = -1;
static INT  _CHECKBOX_COL_NUM_ = -1;

class CNoticeDataGrid : public CListTemplateGrid<CNoticeData>
{

public:
	CNoticeDataGrid();
	virtual ~CNoticeDataGrid();

private:
	CStatus* m_pStatus;

public:

	CStatus* GetStatus(void) { return m_pStatus; }

	void SetStatus(CStatus* pStatus) { m_pStatus = pStatus; }

	virtual CNoticeDataList* GetList(void) { return reinterpret_cast<CNoticeDataList*>(m_pList); }
	virtual void SetList(CNoticeDataList* pList) { m_pList = pList; }

	void UpdateRowData(long row, BOOL bSave);
	void UpdateGridData(BOOL bSave);

	int	InsertRow(long row);
	void UpdateNumber(void);

	void ClearGrid(BOOL bDataClear = TRUE);

	void SetDataSelectedCell(CString strData);
	void SetDataSelectedCell(int nSelectedCol, CString strData);


	void DrawSelection(int nRow, int nPrevRow);
	void SetGridColor(COLORREF clrRef);

public:
	DECLARE_MESSAGE_MAP()

public:

	//***** Over-ridable Notify Functions *****
	virtual void OnSetup();
	virtual void SetEditable();

#ifdef _WIN64
	//cell type notifications
	virtual int OnCellTypeNotify(long ID, int col, long row, long msg, LONG_PTR param);
	//celltype notification handlers
	virtual int OnCheckbox(long ID, int col, long row, long msg, LONG_PTR param);
	virtual int OnDropList(long ID, int col, long row, long msg, LONG_PTR param);
#else
	//cell type notifications
	virtual int OnCellTypeNotify(long ID, int col, long row, long msg, long param);
	//celltype notification handlers
	virtual int OnCheckbox(long ID, int col, long row, long msg, long param);
	virtual int OnDropList(long ID, int col, long row, long msg, long param);
#endif

	virtual int  OnEditFinish(int col, long row, CWnd* edit, LPCTSTR string, BOOL cancelFlag);
	virtual void OnLClicked(int col, long row, int updn, RECT *rect, POINT *point, BOOL processed);
	virtual void OnRClicked(int col, long row, int updn, RECT *rect, POINT *point, BOOL processed);
	virtual void OnDClicked(int col, long row, RECT *rect, POINT *point, BOOL processed);
	virtual int  OnMenuStart(int col, long row, int section);
	virtual void OnMenuCommand(int col, long row, int section, int item);

};

