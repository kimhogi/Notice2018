#pragma once

// CNoticeListSpread
#include "NoticeData.h"

using namespace libxl;

class CNoticeListSpread : public CListTemplateSpread < CNoticeData >
{
	DECLARE_DYNAMIC(CNoticeListSpread)

public:
	CNoticeListSpread();
	virtual ~CNoticeListSpread();

private:
	CStatus* m_pStatus;

	SS_CELLTYPE m_staticCellType;
	SS_CELLTYPE m_cellChekBox;


protected:
	DECLARE_MESSAGE_MAP()

public:
	void SetStatus(CStatus* pStatus) { m_pStatus = pStatus; }
	BOOL Attach(CWnd* pParentWnd, UINT nID);
	void OnSetUp(void);

	BOOL UpdateData(BOOL bSaveAndValidate);

	BOOL ImportExcel(CString strXlsFileName, CString& strError);
	BOOL ImportExcel(CString& strError);

	virtual BOOL PreTranslateMessage(MSG* pMsg);
};
