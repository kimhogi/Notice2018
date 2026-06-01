
// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이 
// 들어 있는 포함 파일입니다.

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 거의 사용되지 않는 내용은 Windows 헤더에서 제외합니다.
#endif

#include "targetver.h"

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // 일부 CString 생성자는 명시적으로 선언됩니다.

// MFC의 공통 부분과 무시 가능한 경고 메시지에 대한 숨기기를 해제합니다.
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC 핵심 및 표준 구성 요소입니다.
#include <afxext.h>         // MFC 확장입니다.


#include <afxdisp.h>        // MFC 자동화 클래스입니다.

//#include <winsock.h>        // Sockets support   // 소켓
//#include <afxpriv.h>        // T2A macros        // 소켓


//#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // Internet Explorer 4 공용 컨트롤에 대한 MFC 지원입니다.
//#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>             // Windows 공용 컨트롤에 대한 MFC 지원입니다.
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxcontrolbars.h>     // MFC의 리본 및 컨트롤 막대 지원

#include <imm.h>

#include <afx.h>
#include <afxmt.h>


#ifdef _UNICODE
#if defined _M_IX86
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='x86' publicKeyToken='6595b64144ccf1df' language='*'\"")
#elif defined _M_X64
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='amd64' publicKeyToken='6595b64144ccf1df' language='*'\"")
#else
#pragma comment(linker,"/manifestdependency:\"type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif
#endif

#ifdef _DEBUG

bool _trace(TCHAR *format, ...);

bool _trace(CString strFormat, ...);

#define TRACE _trace

#else

//#define TRACE false && _trace

#endif

#include <afxmt.h>

#define __KBS_SPORTS__
#define __IMAGE_PROCESS__
#define __USE_IMAGE_DLG__
#define __ETCCTRL__
//#define __SOCKET__
//#define __SERIAL__
#define __HDDAVINCI_VS_2013__
//#define __HDDAVINCI_VS_2017__
//#define __UTB__
#define __UTG__
//#define __SPREAD__
#define __LIBXL__
#define __X_DATA__
//#define __J_DATA__
//#define __XTREAM_TOOLKIT__


/// 버전 관리
//static const DWORD g_dwVersion = 1;
//static const DWORD g_dwVersion = 2;  // 좌상단 반복횟수 추가
//static const DWORD g_dwVersion = 3;   // KBS 로고 파일이름 추가
static const DWORD g_dwVersion = 4; // XLiveOffSet YLiveOffSet bLive 추가

#include "SportsDef.h"
#include "SportsInclude.h"


