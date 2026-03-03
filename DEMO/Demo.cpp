// demo.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "demo.h"

#include "MainFrm.h"
#include "ChildFrm.h"
#include "demoDoc.h"
#include "demoView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CMenu pop;	
CArray<CMenu *, CMenu *>   pop1;
CArray<RegItems,RegItems> regitms;

/////////////////////////////////////////////////////////////////////////////
// CDemoApp

BEGIN_MESSAGE_MAP(CDemoApp, CWinApp)
	//{{AFX_MSG_MAP(CDemoApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
		// NOTE - the ClassWizard will add and remove mapping macros here.
		//    DO NOT EDIT what you see in these blocks of generated code!
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CDemoApp construction

CDemoApp::CDemoApp()
{
	// TODO: add construction code here,
	// Place all significant initialization in InitInstance

    //Change the name of the .INI file.
    //The CWinApp destructor will free the memory.
    m_pszProfileName=_tcsdup(_T("DEMO.INI"));
	if( !InitCOM() )
	{
		TRACE( "InitCOM failed!" );
	}
}

CDemoApp::~CDemoApp()
{
	DeinitCOM();
	for( int i = 0; i < pop1.GetSize(); i ++ )
		if( pop1[i] != NULL )
			delete pop1[i];
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CDemoApp object

CDemoApp theApp;

// This identifier was generated to be statistically unique for your app.
// You may change it if you prefer to choose a specific identifier.

// {5E5A4860-3754-11D0-B28B-444553540000}
static const CLSID clsid =
{ 0x5e5a4860, 0x3754, 0x11d0, { 0xb2, 0x8b, 0x44, 0x45, 0x53, 0x54, 0x0, 0x0 } };

/////////////////////////////////////////////////////////////////////////////
// CDemoApp initialization

BOOL CDemoApp::InitInstance()
{
	// Initialize OLE libraries
	if (!AfxOleInit())
	{
		AfxMessageBox(IDP_OLE_INIT_FAILED);
		return FALSE;
	}

	// Standard initialization
	// If you are not using these features and wish to reduce the size
	//  of your final executable, you should remove from the following
	//  the specific initialization routines you do not need.

#ifdef _AFXDLL
	Enable3dControls();			// Call this when using MFC in a shared DLL
#else
	Enable3dControlsStatic();	// Call this when linking to MFC statically
#endif

	LoadStdProfileSettings();  // Load standard INI file options (including MRU)

	// Register the application's document templates.  Document templates
	//  serve as the connection between documents, frame windows and views.

	CMultiDocTemplate* pDocTemplate;
	pDocTemplate = new CMultiDocTemplate(
		IDR_DEMOTYPE,
		RUNTIME_CLASS(CDemoDoc),
		RUNTIME_CLASS(CChildFrame), // custom MDI child frame
		RUNTIME_CLASS(CDemoView));
	pDocTemplate->SetContainerInfo(IDR_DEMOTYPE_CNTR_IP);
	AddDocTemplate(pDocTemplate);

	// Connect the COleTemplateServer to the document template.
	//  The COleTemplateServer creates new documents on behalf
	//  of requesting OLE containers by using information
	//  specified in the document template.
	m_server.ConnectTemplate(clsid, pDocTemplate, FALSE);

	// Register all OLE server factories as running.  This enables the
	//  OLE libraries to create objects from other applications.
	COleTemplateServer::RegisterAll();
		// Note: MDI applications register all server objects without regard
		//  to the /Embedding or /Automation on the command line.

	// create main MDI Frame window
	CMainFrame* pMainFrame = new CMainFrame;
	if (!pMainFrame->LoadFrame(IDR_MAINFRAME))
		return FALSE;
	m_pMainWnd = pMainFrame;

	LoadRegFile();

	// Parse command line for standard shell commands, DDE, file open
	CCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

	// Check to see if launched as OLE server
	if (cmdInfo.m_bRunEmbedded || cmdInfo.m_bRunAutomated)
	{
		// Application was run with /Embedding or /Automation.  Don't show the
		//  main window in this case.
		return TRUE;
	}

	// When a server application is launched stand-alone, it is a good idea
	//  to update the system registry in case it has been damaged.
	m_server.UpdateRegistry(OAT_DISPATCH_OBJECT);
	COleObjectFactory::UpdateRegistryAll();

	// Dispatch commands specified on the command line
	if (!ProcessShellCommand(cmdInfo))
		return FALSE;

	// The main window has been initialized, so show and update it.
	pMainFrame->ShowWindow(m_nCmdShow);
	pMainFrame->UpdateWindow();

	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAboutDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//{{AFX_MSG(CAboutDlg)
		// No message handlers
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
		// No message handlers
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// App command to run the dialog
void CDemoApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CDemoApp commands

int CDemoApp::LoadRegFile()
{
	int       i, m, n, sn;
	FILE     *fp;
	char 	  buf[100], ItmN[20];

	n = m = sn = 0;
	pop.CreatePopupMenu();

	fp = fopen( "DEMO.CFG", "rt" );
	if( fp != NULL )
		{
		while( ! feof( fp ) )
			{
			fgets( buf, 99, fp );
			if( buf[0] == '[' )
				{
				sscanf( buf+1, "%s %d", ItmN, &sn );
				ItmN[strlen(ItmN)-1] = '\0';
				CMenu * p = new CMenu;;
				pop1.Add( p );
				m = pop1.GetSize()-1;
				pop1[m]->CreatePopupMenu();
				for( i = 0; i < sn; i ++ )
					{
					RegItems	r;
					fscanf( fp, "%s %d %lx %x %x %x %x %x %x %x %x %x %x",
							 r.name,
							&r.subsel,
							&r.guid.Data1,
							&r.guid.Data2,
							&r.guid.Data3,
							&r.guid.Data4[0],
							&r.guid.Data4[1],
							&r.guid.Data4[2],
							&r.guid.Data4[3],
							&r.guid.Data4[4],
							&r.guid.Data4[5],
							&r.guid.Data4[6],
							&r.guid.Data4[7]
						   );

					int k = regitms.Add( r );
					pop1[m]->AppendMenu( MF_STRING, IDM_ITEMS+n+1, r.name );
					n ++;
					} // for 
				pop.AppendMenu( MF_POPUP, (UINT)pop1[m]->m_hMenu, ItmN );
				}  // if
			} // while 
		fclose( fp );
		return 0;
		}
	TRACE( "Error open file DEMO.CFG !" );
	return -1;
}

BOOL CDemoApp::InitCOM()
{
	//Check COM Build Version
	DWORD coVersion = CoBuildVersion();
	if( HIWORD( coVersion ) != rmm || 
		LOWORD( coVersion ) < rup )
	{
		TRACE( "Bad version of COM!" );
		return FALSE;
	}

	// Initialize COM
	HRESULT hErr = CoInitialize( NULL );
	if( FAILED( GetScode(hErr) ) )
	{
		TRACE( "Failed to initialize OLE!" );
		return FALSE;
	}
	return TRUE;
}

void CDemoApp::DeinitCOM()
{
	CoUninitialize();
}
