// XMLArchive.h: interface for the CXMLArchive class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_XMLARCHIVE_H__9D849A31_6DC4_11D6_BC05_0000E878C400__INCLUDED_)
#define AFX_XMLARCHIVE_H__9D849A31_6DC4_11D6_BC05_0000E878C400__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxtempl.h>
#pragma once
#import <msxml.dll>

extern BOOL SaveText2XML(CString strFileName, CString strData);


class CXMLNode;
class CXMLParser
{	
protected:
	IStream*		m_streamPtr;
public:
	CXMLParser(CString strXML);
	//CXMLParser(const CString& fileName, IStream* streamPtr = NULL);
	CXMLParser(const CString& fileName, IStream* streamPtr );
	virtual ~CXMLParser();
	CString GetString();
	int		GetStringLength();
	CString PreProcessReservWords( CString& strOrign);		// 060731 xml예약어(&,<,>)를 처리하기 위해 추가
		
	// Attributes
	CArray<CXMLNode*, CXMLNode*> m_nodeList;

	const CString				m_fileName;
	MSXML::IXMLDOMDocumentPtr	m_xmlDocPtr;
};

class CXMLNode : public CObject
{
friend class CXMLParser;
	
		// Private constructor, can only be constructed by CXMLArchive
	CXMLNode(MSXML::IXMLDOMNodePtr nodePtr, BOOL bParent = FALSE);

protected:
	MSXML::IXMLDOMNodePtr const	m_nodePtr;

public:
	CArray<CXMLNode*, CXMLNode*> m_nodeList;
	CArray<CXMLNode*, CXMLNode*> m_nodeAttributeList;

	CString m_nodeTagName;
	CString m_nodeValue;

public:
	virtual ~CXMLNode();
	CString GetChildName(int childIndex);
	CString GetString();
	int GetNoChildren();
	static CString Variant2String(VARIANT* variant);
};

#endif // !defined(AFX_XMLARCHIVE_H__9D849A31_6DC4_11D6_BC05_0000E878C400__INCLUDED_)
