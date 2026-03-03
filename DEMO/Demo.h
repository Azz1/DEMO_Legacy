// demo.h : main header file for the DEMO application
//

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include <afxtempl.h>
#include <ole2ver.h>
#include "comdemo.h"
#include "resource.h"       // main symbols

/////////////////////////////////////////////////////////////////////////////
// CDemoApp:
// See demo.cpp for the implementation of this class
//

#define IDM_ITEMS	200

class CDemoApp : public CWinApp
{
public:
	CDemoApp();
	~CDemoApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDemoApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation
	COleTemplateServer m_server;
		// Server object for document creation

	//{{AFX_MSG(CDemoApp)
	afx_msg void OnAppAbout();
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	void DeinitCOM();
	BOOL InitCOM();
	int LoadRegFile();
};


struct RegItems
{
	char name[30];
	int	 subsel;
	GUID guid;
};

extern CMenu pop;
extern CArray<RegItems,RegItems> regitms;

/////////////////////////////////////////////////////////////////////////////
