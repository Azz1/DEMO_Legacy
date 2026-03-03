// Setup.cpp : implementation file
//

#include "..\demo\stdafx.h"
#include "show.h"
#include "Setup.h"

/////////////////////////////////////////////////////////////////////////////
// CSetupDialog dialog


CSetupDialog::CSetupDialog(int idd, DemoObject * pd, CWnd* pParent /*=NULL*/)
	: CDialog(idd, pParent)
{
	pdemo = pd;
	IDD   = idd;
	//{{AFX_DATA_INIT(CSetupDialog)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void CSetupDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	if(GetDlgItem(IDC_IEDIT1) != NULL)
		DDX_Text(pDX, IDC_IEDIT1, iParam[0]);
	if(GetDlgItem(IDC_IEDIT2) != NULL)
		DDX_Text(pDX, IDC_IEDIT2, iParam[1]);
	if(GetDlgItem(IDC_IEDIT3) != NULL)
		DDX_Text(pDX, IDC_IEDIT3, iParam[2]);
	if(GetDlgItem(IDC_IEDIT4) != NULL)
		DDX_Text(pDX, IDC_IEDIT4, iParam[3]);
	if(GetDlgItem(IDC_IEDIT5) != NULL)
		DDX_Text(pDX, IDC_IEDIT5, iParam[4]);
	if(GetDlgItem(IDC_FEDIT1) != NULL)
		DDX_Text(pDX, IDC_FEDIT1, fParam[0]);
	if(GetDlgItem(IDC_FEDIT2) != NULL)
		DDX_Text(pDX, IDC_FEDIT2, fParam[1]);
	if(GetDlgItem(IDC_FEDIT3) != NULL)
		DDX_Text(pDX, IDC_FEDIT3, fParam[2]);
	if(GetDlgItem(IDC_FEDIT4) != NULL)
		DDX_Text(pDX, IDC_FEDIT4, fParam[3]);
	if(GetDlgItem(IDC_FEDIT5) != NULL)
		DDX_Text(pDX, IDC_FEDIT5, fParam[4]);
	if(GetDlgItem(IDC_FEDIT6) != NULL)
		DDX_Text(pDX, IDC_FEDIT6, fParam[5]);
	if(GetDlgItem(IDC_FEDIT7) != NULL)
		DDX_Text(pDX, IDC_FEDIT7, fParam[6]);
	if(GetDlgItem(IDC_FEDIT8) != NULL)
		DDX_Text(pDX, IDC_FEDIT8, fParam[7]);
	if(GetDlgItem(IDC_FEDIT9) != NULL)
		DDX_Text(pDX, IDC_FEDIT9, fParam[8]);
	if(GetDlgItem(IDC_FEDIT10) != NULL)
		DDX_Text(pDX, IDC_FEDIT10,fParam[9]);
	//{{AFX_DATA_MAP(CSetupDialog)
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CSetupDialog, CDialog)
	//{{AFX_MSG_MAP(CSetupDialog)
	ON_BN_CLICKED(IDC_RESET, OnReset)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CSetupDialog message handlers

void CSetupDialog::OnReset() 
{
	// TODO: Add your control notification handler code here
	int i;
	for( i=0; i<5; i++ )
		pdemo->iParam[i] = iParam[i] = pdemo->oldiParam[i];
	for( i=0; i<10; i++ )
		pdemo->fParam[i] = fParam[i] = pdemo->oldfParam[i];
	UpdateData(FALSE);
	pdemo->pCWnd->InvalidateRect(NULL);
}

void CSetupDialog::OnCancel() 
{
	// TODO: Add extra cleanup here
	int i;
	for( i=0; i<5; i++ )
		pdemo->iParam[i] = oldiParam[i];
	for( i=0; i<10; i++ )
		pdemo->fParam[i] = oldfParam[i];
	pdemo->pCWnd->InvalidateRect(NULL);

	CDialog::OnCancel();
}

void CSetupDialog::OnOK() 
{
	CDialog::OnOK();

	// TODO: Add extra validation here
	int i;
	for( i=0; i<5; i++ )
		pdemo->iParam[i] = iParam[i];
	for( i=0; i<10; i++ )
		pdemo->fParam[i] = fParam[i];
	pdemo->pCWnd->InvalidateRect(NULL);
}

static FARPROC lpStandardProc = NULL;
static CSetupDialog * pdlg = NULL;
BOOL CALLBACK EditProc( HWND hWnd, UINT wMsg,
				WPARAM wParam, LPARAM lParam );

BOOL CSetupDialog::OnInitDialog() 
{
	// TODO: Add extra initialization here

	pdlg = this;
	SetWindowText(pdemo->Name+"SetupDialog");
	int i;
	for( i = 0; i < 5; i ++ )
	{
		oldiParam[i] = iParam[i] = pdemo->iParam[i];
		CWnd * hw = GetDlgItem( IDC_IEDIT1+i );
		if( hw != NULL && pdemo->iStep[i] != 0 )
			lpStandardProc = (FARPROC)SetWindowLong( hw->m_hWnd,
									GWL_WNDPROC,
									(LONG)EditProc );
	}
	
	for( i = 0; i < 10; i++ )
	{
		oldfParam[i] = fParam[i] = pdemo->fParam[i];
		CWnd * hw = GetDlgItem( IDC_FEDIT1+i );
		if( hw != NULL && pdemo->fStep[i] != 0.0 )
			lpStandardProc = (FARPROC)SetWindowLong( hw->m_hWnd,
									GWL_WNDPROC,
									(LONG)EditProc );
	}

	return CDialog::OnInitDialog();
}

BOOL CALLBACK EditProc( HWND hWnd, UINT wMsg,
				WPARAM wParam, LPARAM lParam )
{
	int     idd, i;
	int 	ipa = 0;
	float	Par;

	switch( wMsg )
	{
		case WM_VSCROLL:
			if( LOWORD(wParam) != SB_LINEUP && LOWORD(wParam) != SB_LINEDOWN )
			{
				pdlg->pdemo->OnShowOther();
				break;
			}

	        idd = GetDlgCtrlID(hWnd);
			CString buf;
			pdlg->GetDlgItemText( idd, buf );
			sscanf( buf, "%f", &Par );

		    if( idd < IDC_FEDIT1 ) 
			{
				ipa = 1;		// int param 
				i = idd - IDC_IEDIT1;
			}
			else
			{
				ipa = 2;		// real param
				i = idd - IDC_FEDIT1;
			}

			if( ipa == 1 )
			{
				if( pdlg->pdemo->iStep[i] >= -0.01 )
				{
					if( LOWORD(wParam) == SB_LINEDOWN )
						Par -= pdlg->pdemo->iStep[i];
					else if( LOWORD(wParam) == SB_LINEUP )
						Par += pdlg->pdemo->iStep[i];
				}
				else
				{
					if( LOWORD(wParam) == SB_LINEDOWN )
						Par /= (-pdlg->pdemo->iStep[i]);
					else if( LOWORD(wParam) == SB_LINEUP )
						Par *= (-pdlg->pdemo->iStep[i]);
				}
				buf.Format( "%d", (int)Par );
				pdlg->pdemo->iParam[i] = pdlg->iParam[i] = (int) Par;
			}
			else if( ipa == 2 )
			{
				if( pdlg->pdemo->fStep[i] >= -0.01 )
				{
					if( LOWORD(wParam) == SB_LINEDOWN )
						Par -= pdlg->pdemo->fStep[i];
					else if( LOWORD(wParam) == SB_LINEUP )
						Par += pdlg->pdemo->fStep[i];
				}
				else
				{
					if( LOWORD(wParam) == SB_LINEDOWN )
						Par /= (-pdlg->pdemo->fStep[i]);
					else if( LOWORD(wParam) == SB_LINEUP )
						Par *= (-pdlg->pdemo->fStep[i]);
				}
				buf.Format( "%f", Par );
				pdlg->pdemo->fParam[i] = pdlg->fParam[i] = Par;
			}
			pdlg->SetDlgItemText( idd, buf );
			pdlg->pdemo->pCWnd->InvalidateRect( NULL );
			
			break;
	}
	return (BOOL)CallWindowProc( (long (__stdcall *)(struct HWND__ *,unsigned int,unsigned int,long))lpStandardProc, hWnd, wMsg, wParam, lParam );
}