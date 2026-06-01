// XMLArchive.cpp: implementation of the CXMLArchive class.
//
//////////////////////////////////////////////////////////////////////


#include "stdafx.h"


#include <atlbase.h>
#include "XMLParserye.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif



// 060731 xml예약어(&,<,>)를 처리하기 위해 추가
// LNS에서 사용하는 예약어가 늘어나면 아래 스트링 배열에 추가후 PreProcessReserveWords() 에서 처리해줘야 함.
#define RESERVE_CNT  4
CString AReservWords[ RESERVE_CNT] = { _T("<TEXT"), _T("</TEXT>"), _T("<IMAGE>"), _T("</IMAGE>")};


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

#define SAFE_RELEASE(p)			{ if (p) { (p)->Release(); (p)=NULL; } }

BOOL SaveText2XML(CString strFileName, CString strData)
{
	CFile file;
	if (file.Open(strFileName, CFile::modeCreate | CFile::modeWrite))
	{

#ifdef  _UNICODE
USES_CONVERSION;
		char* pTemp = T2A(strData);
		file.Write(pTemp, strlen(pTemp));
#else
		file.Write(strData, strData.GetLength());
#endif
		file.Close();
		
		return TRUE;
	}
	return FALSE;
}

// 060731 xml예약어(&,<,>)를 처리하기 위해 추가
// xml 문자열을 돌면서 예약어 변환처리, 이때 LNS에서 사용하는 예약어는 건너 뜀.
CString CXMLParser::PreProcessReservWords( CString& strOrign)
{	
	int nOffset = 0;
	int nResvOffset = 0;
	CString strReturn;
	// 전체 문자열을 검색
	int i, j;
	for(  i = 0; i < strOrign.GetLength(); ++i)
	{		
		if( strOrign[ i] == _T('<'))	// '<'는 특별히 처리: xml 태그에 사용하므로.
		{
			for(  j = 0; j < RESERVE_CNT; ++j)
			{
				nResvOffset = strOrign.Find( AReservWords[ j], i); //LNS 예약어와 < 의 위치 비교
				if( nResvOffset == i && j == 0)		// "<TEXT"는 사이에 attribute가 들어가므로 특별히 처리
				{				
					nOffset = strOrign.Find( _T( '>'), i);
					if( nOffset > -1)					
					{
						strReturn += strOrign.Mid( i, nOffset - i + 1);		// '>'가 있는곳까지 리턴용 문자열에 붙임
						i = nOffset;										// 인덱스 점프
					}
					else			/// '>' 가 없을경우. 에러이므로 리턴용 문자열 다 채우고 종료 
					{
						strReturn += strOrign.Mid( i, strOrign.GetLength() - i);					
						i = strOrign.GetLength();	// 인덱스를 종료 인덱스로 바꿈 
					}
					break;					
				}
				else if( nResvOffset == i)			// "<TEXT를 제외한 나머지 LNS에서 사용하는 예약어 처리
				{
					strReturn += AReservWords[ j];
					i += AReservWords[ j].GetLength() - 1;
					break;
				}
			}
			if( j == RESERVE_CNT)	// LNS 예약어에 없으므로 '<'를 xml 규약에 따라 변환
			{
				strReturn += _T( "&lt;");
			}				
		}
		else if( strOrign[ i] == _T( '>'))	// '>'은 "&gt;"
		{
			strReturn += _T( "&gt;");
		}
		else if( strOrign[ i] == _T( '&'))	// '&'은 "&amp;"
		{
			strReturn += _T( "&amp;");
		}
		else								// 일반 문자는 그냥 더함 
			strReturn += strOrign[ i];		
	}	
	return strReturn;	
}


// statics
CXMLParser::CXMLParser(CString strXML)
{
	// Get reference of XML document
	::CoInitialize(NULL);

	VARIANT_BOOL varResult = VARIANT_FALSE;		
	MSXML::IXMLDOMElement*	pXMLElement = NULL;
	MSXML::IXMLDOMNodeList* pXMLNodeList = NULL;
	MSXML::IXMLDOMNode*     pXMLNode = NULL;
	long					lCount;

	try
	{
		m_xmlDocPtr = MSXML::IXMLDOMDocumentPtr(__uuidof(MSXML::DOMDocument));

		if (m_xmlDocPtr == NULL)
		{
			::AfxMessageBox(_T("Can't get reference to XML parser, Ensure that msxml.dll is installed"));
			throw;
		}
		
		// 예약 문자 처리 060731 KBB		
		strXML = PreProcessReservWords( strXML);		
		
		// 예약 문자 처리 060731 KBB

		//if (strXML.IsEmpty() || strXML.GetAt(0) != _T('<'))
		{
			strXML = _T("<?xml version='1.0' encoding='EUC-KR'?><PARENT>") + strXML;
		}

		//if (strXML.IsEmpty() || strXML.GetAt(strXML.GetLength()-1) != _T('>'))
		{
			strXML += _T("</PARENT>");
		}
		

		// Don't want async
		m_xmlDocPtr->put_async(VARIANT_FALSE);
		m_xmlDocPtr->put_preserveWhiteSpace( VARIANT_TRUE);
		varResult = m_xmlDocPtr->loadXML(strXML.operator LPCTSTR());
		
		if (varResult == VARIANT_FALSE) 
			throw(_T("태그가 잘못되었습니다."));

		HRESULT hr = m_xmlDocPtr->get_documentElement(&pXMLElement);
		if (FAILED(hr)) throw;

		hr = pXMLElement->get_childNodes(&pXMLNodeList);
		if (FAILED(hr)) throw;

		hr = pXMLNodeList->get_length(&lCount);
		if (FAILED(hr)) throw;

		// Display the node value from every attribute in the 
		// child nodes.
		for (int i = 0; i < lCount; i++)
		{
			hr = pXMLNodeList->get_item(i, &pXMLNode);
			if (FAILED(hr)) throw;

			m_nodeList.Add(new CXMLNode(pXMLNode, TRUE));
			
			SAFE_RELEASE(pXMLNode);
		}
	}
	catch (TCHAR* szError)
	{
		AfxMessageBox(szError);

		varResult = VARIANT_FALSE;
		SAFE_RELEASE(pXMLElement);
		SAFE_RELEASE(pXMLNodeList);
		SAFE_RELEASE(pXMLNode);
	}
	catch (_com_error e)
	{
		varResult = VARIANT_FALSE;
		SAFE_RELEASE(pXMLElement);
		SAFE_RELEASE(pXMLNodeList);
		SAFE_RELEASE(pXMLNode);
	}

	SAFE_RELEASE(pXMLElement);
	SAFE_RELEASE(pXMLNodeList);
	SAFE_RELEASE(pXMLNode);
	
}

CXMLParser::CXMLParser(const CString& fileName, IStream* streamPtr)
: m_fileName(fileName)
, m_streamPtr(streamPtr)
{
	// Get reference of XML document	
	::CoInitialize(NULL);

	VARIANT_BOOL varResult = VARIANT_FALSE;		
	MSXML::IXMLDOMElement*       pXMLElement = NULL;
	MSXML::IXMLDOMNodeList*      pXMLNodeList = NULL;
	MSXML::IXMLDOMNode*          pXMLNode = NULL;
	long						 lCount;

	try
	{
		m_xmlDocPtr = MSXML::IXMLDOMDocumentPtr(__uuidof(MSXML::DOMDocument));

		if (m_xmlDocPtr == NULL)
		{
			::AfxMessageBox(_T("Can't get reference to XML parser, Ensure that msxml.dll is installed"));
			throw;
		}

		// Don't want async
		m_xmlDocPtr->put_async(VARIANT_FALSE);
		m_xmlDocPtr->put_preserveWhiteSpace( VARIANT_TRUE);
		if (m_streamPtr == NULL)
		{
			varResult = m_xmlDocPtr->load(_variant_t(fileName));
		}
		else
		{
			LARGE_INTEGER largeZero;

			largeZero.QuadPart = 0;

			m_streamPtr->Seek(largeZero, 0, NULL);
			varResult = m_xmlDocPtr->load(_variant_t(m_streamPtr));
		}		

		HRESULT hr = m_xmlDocPtr->get_documentElement(&pXMLElement);
		if (FAILED(hr)) throw;

		hr = pXMLElement->get_childNodes(&pXMLNodeList);
		if (FAILED(hr)) throw;

		hr = pXMLNodeList->get_length(&lCount);
		if (FAILED(hr)) throw;

		// Display the node value from every attribute in the 
		// child nodes.
		for (int i = 0; i < lCount; i++)
		{
			hr = pXMLNodeList->get_item(i, &pXMLNode);
			if (FAILED(hr)) throw;

			m_nodeList.Add(new CXMLNode(pXMLNode));
			
			SAFE_RELEASE(pXMLNode);
		}
	}
	catch (_com_error e)
	{
		varResult = VARIANT_FALSE;
		SAFE_RELEASE(pXMLElement);
		SAFE_RELEASE(pXMLNodeList);
		SAFE_RELEASE(pXMLNode);
	}

	SAFE_RELEASE(pXMLElement);
	SAFE_RELEASE(pXMLNodeList);
	SAFE_RELEASE(pXMLNode);
}

CXMLParser::~CXMLParser()
{
	while(m_nodeList.GetSize() != 0)
	{
		delete m_nodeList.GetAt(0);
		m_nodeList.RemoveAt(0);
	}

	::CoUninitialize();
}

CString CXMLParser::GetString()
{
	CString strData;
	for (int i = 0; i < m_nodeList.GetSize(); i++)
	{
		CXMLNode* pNode = m_nodeList.GetAt(i);
		strData += pNode->GetString();
	}
	return strData;
}

int	CXMLParser::GetStringLength()
{
	int iCount = 0;

	CString strData;
	for (int i = 0; i < m_nodeList.GetSize(); i++)
	{
		CXMLNode* pNode = m_nodeList.GetAt(i);

		if (pNode->m_nodeTagName.CompareNoCase(_T("IMAGE")) == 0)
		{
			iCount ++;
		}
		else
		{
			strData += pNode->GetString();
		}
	}	
	iCount += strData.GetLength();


	return iCount;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Class CXMLNode
//

CXMLNode::CXMLNode(MSXML::IXMLDOMNodePtr nodePtr, BOOL bParent) 
{
	MSXML::IXMLDOMNodeList* pXMLNodeList = NULL;
	MSXML::IXMLDOMNode* pXMLNode = NULL;
	MSXML::IXMLDOMNamedNodeMap*  pXMLNamedNodeMap = NULL;

	long lCount;

	try
	{
		HRESULT hr;

		BSTR bstr;
		hr = nodePtr->get_nodeName(&bstr);
		if (FAILED(hr)) throw;			
		m_nodeTagName = bstr;
		::SysFreeString(bstr);

		VARIANT varValue;
		hr = nodePtr->get_nodeValue(&varValue);
		if (FAILED(hr)) throw;
		m_nodeValue = Variant2String(&varValue);

		hr = nodePtr->get_attributes(&pXMLNamedNodeMap);
		if (FAILED(hr)) throw;

		// Retrieve the total count of attributes.
		if (pXMLNamedNodeMap)
		{
			hr = pXMLNamedNodeMap->get_length(&lCount);
			if (FAILED(hr)) throw;

			for (int iAttribute = 0; iAttribute < lCount; iAttribute++)
			{
				hr = pXMLNamedNodeMap->get_item(iAttribute, &pXMLNode);
				if (FAILED(hr)) throw;

				m_nodeAttributeList.Add(new CXMLNode(pXMLNode));		

				SAFE_RELEASE(pXMLNode);
			}
			SAFE_RELEASE(pXMLNamedNodeMap);
		}

		hr = nodePtr->get_childNodes(&pXMLNodeList);
		if (FAILED(hr)) throw;
		
		hr = pXMLNodeList->get_length(&lCount);
		if (FAILED(hr)) throw;

		if (bParent && lCount == 0)
		{
			m_nodeTagName = _T("TEXT");
			m_nodeValue = _T("");
			m_nodeList.Add(new CXMLNode(nodePtr));
		}
		else
		{
			for (int i = 0; i < lCount; i++)
			{
				hr = pXMLNodeList->get_item(i, &pXMLNode);
				if (FAILED(hr)) throw;

				m_nodeList.Add(new CXMLNode(pXMLNode));		

				SAFE_RELEASE(pXMLNode);
			}
		}
		SAFE_RELEASE(pXMLNodeList);
	}
	catch (_com_error e)
	{
		SAFE_RELEASE(pXMLNodeList);
		SAFE_RELEASE(pXMLNode);
		SAFE_RELEASE(pXMLNamedNodeMap);
	}

	SAFE_RELEASE(pXMLNodeList);
	SAFE_RELEASE(pXMLNode);
	SAFE_RELEASE(pXMLNamedNodeMap);
}

CXMLNode::~CXMLNode()
{
	while(m_nodeList.GetSize() != 0)
	{
		delete m_nodeList.GetAt(0);
		m_nodeList.RemoveAt(0);
	}

	while(m_nodeAttributeList.GetSize() != 0)
	{
		delete m_nodeAttributeList.GetAt(0);
		m_nodeAttributeList.RemoveAt(0);
	}
}

CString CXMLNode::GetChildName(int childIndex)
{
	CString childName;
	childName.Empty();

	CXMLNode* pNode = m_nodeList.GetAt(childIndex);
	if (pNode)
	{
		childName = pNode->m_nodeTagName;
	}

	return childName;
}

int CXMLNode::GetNoChildren()
{
	return m_nodeList.GetSize();
}

CString CXMLNode::GetString()
{
	CString strData;

	strData = m_nodeValue;
	
	for (int i = 0; i < m_nodeList.GetSize(); i++)
	{
		CXMLNode* pNode = m_nodeList.GetAt(i);
		strData += pNode->GetString();
	}	
	return strData;
}

CString CXMLNode::Variant2String(VARIANT* variant)
{
	CString strValue;

	switch(variant->vt)
	{
		case VT_ERROR:{	
						//strcpy(szValue, "Error");					
						break;
					  }
		case VT_I2:{	strValue.Format(_T("%d"), variant->iVal);
						break;
				   }
		case VT_I4:{	strValue.Format(_T("%d"), variant->lVal);
						break;
				   }
		case VT_R4:{	strValue.Format(_T("%f"), variant->fltVal);
						break;
				   }	
		case VT_R8:{	strValue.Format(_T("%f"), variant->dblVal);
						break;
				   }
		case VT_CY:{	COleCurrency c(*variant);
						//CString s = c.Format();//ie. 1.00
						//strcpy(szValue, s.GetBuffer(s.GetLength()));
						//s.ReleaseBuffer();
						strValue = c.Format();
						break;
				   }
		case VT_DATE:{	COleDateTime t(variant->date);
						//CString s = t.Format( "%B %d, %Y" );//Day of Week, Month Day, Year
						//strcpy(szValue, s.GetBuffer(s.GetLength()));
						//s.ReleaseBuffer();
						strValue = t.Format(_T("%B %d, %Y") );//Day of Week, Month Day, Year
						break;
					 }
		case VT_BSTR:{  //CString str = V_BSTRT( &varValue );//convert BSTR to CString
						//strcpy(szValue, str.GetBuffer(str.GetLength()));
						//str.ReleaseBuffer();
						strValue = V_BSTRT(variant);
						break;
					}
		case VT_BOOL:{	//if(variant->boolVal)
						//	strcpy(szValue, "TRUE");
						//else
						//	strcpy(szValue, "FALSE");
						strValue = (variant->boolVal == TRUE) ? _T("TRUE") : _T("FALSE");
						break;
					 }
		case VT_UI1:{	//strcpy(szValue, (char*)variant->bVal);
						strValue = (char*)variant->bVal;
						break;
					}

		default:{
					//szValue[0] = '\0';
					break;
				}

	}
	return strValue;
}

