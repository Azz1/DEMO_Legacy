// Eyesmain.cpp

#include "Eyes.hpp"

HINSTANCE hInst    = NULL;
HACCEL 	 hAccTable = NULL;
Eyes   	 eyes;

int WINAPI 
WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
		LPSTR lpszCmdLine, int nCmdShow )
{
	 WNDCLASS	wndClass;
	 MSG		msg;
	 HWND	hWnd;

	 /*
	  * Register window class style if first
	  * instance of this program.
	  */
	 hInst = hInstance;

	 wndClass.style		= CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
	 wndClass.lpfnWndProc	= EyesProc;
	 wndClass.cbClsExtra 	= 0;
	 wndClass.cbWndExtra	= 0;
	 wndClass.hInstance 	= hInstance;
	 wndClass.hIcon	 	= LoadIcon( NULL, "DEMO_ICON" );
	 wndClass.hCursor	= LoadCursor(NULL, IDC_ARROW );
	 wndClass.hbrBackground	= (struct HBRUSH__*)GetStockObject(WHITE_BRUSH );
	 wndClass.lpszMenuName	= szEyeMenuName;
	 wndClass.lpszClassName	= szEyeWndClass;

	 if (!RegisterClass(&wndClass))
		return FALSE;

	 // Create and display the window.

	 hWnd = CreateWindow(szEyeWndClass, szEyeWndClass,
			WS_POPUP,
			CW_USEDEFAULT, CW_USEDEFAULT,
			4*EA, 2*EB,
			HWND_DESKTOP,NULL, hInstance, NULL);

	 if( !hWnd )
		return FALSE;

	 hAccTable = LoadAccelerators( hInst, "EyesMenu" );

	 ShowWindow(hWnd, nCmdShow);
	 UpdateWindow(hWnd);

	 while (GetMessage(&msg, NULL, 0, 0))
		{
		if( ! TranslateAccelerator( hWnd, hAccTable, &msg ) )
			{
			TranslateMessage(&msg );
			DispatchMessage(&msg );
			}
		}
	 return msg.wParam;
}

LRESULT CALLBACK 
EyesProc (HWND hWnd, UINT Message, WPARAM  wParam, LPARAM lParam)
	 {
	 switch(Message)
		{
		case WM_CREATE:
			eyes.Attach( hInst, hWnd );
			break;

		case WM_DESTROY:
			eyes.Release();
			PostQuitMessage(0);
			break;

		case WM_COMMAND: 
			eyes.DoCommand( wParam, lParam );
			break;

		case WM_PAINT:
			if( ! eyes.GetState() || IsIconic(hWnd) )
				eyes.DoShow();
			eyes.DoPaint();
			break;

		case WM_LBUTTONDBLCLK:
			eyes.DoChange();
			break;

		case WM_LBUTTONDOWN:
			if( eyes.DoLBDown() )
				return DefWindowProc(hWnd,Message,wParam,lParam);
			break;

		case WM_LBUTTONUP:
			if( eyes.DoLBUp() )
				return DefWindowProc(hWnd,Message,wParam,lParam);
			break;

		case WM_MOUSEMOVE:
			if( eyes.DoMove() )
				return DefWindowProc(hWnd,Message,wParam,lParam);
			break;

		case WM_SIZE:
			eyes.DoSize();
			break;

		case WM_ERASEBKGND:
			if( ! eyes.GetState() || IsIconic(hWnd) )
				break;
		
		default:
			return DefWindowProc(hWnd,Message,wParam,lParam);
		}
	 return NULL;
	 }

DWORD 
EyesThread( LPVOID param )
	{
	POINT oldp, p;

	oldp.x = ((LPPOINT)param) -> x;
	oldp.y = ((LPPOINT)param) -> y;

	while( eyes.exitflag == 0 )
		{
		Sleep( 80 );
		GetCursorPos( &p );
		if( ! IsIconic(eyes.GethWnd()) && (p.x != oldp.x || p.y != oldp.y) )
			{
			eyes.DoSee( p.x, p.y );
			oldp.x = p.x;
			oldp.y = p.y;
			}
		}
	return TRUE;
	}

/*
LRESULT CALLBACK  
EyesHookProc (int nCode, WPARAM wParam, LPARAM lParam)
	 {
	 LPMSG msg = (LPMSG)lParam;

	 if( nCode >= 0 )
		{
		if( msg->message == WM_MOUSEMOVE )
			eyes.DoSee( msg->pt.x, msg->pt.y );
		}
	 return CallNextHookEx( eyes.GethHook(), nCode, wParam, lParam );
	 }
*/

BOOL CALLBACK  
AboutProc( HWND hDlg, UINT message,	WPARAM wParam, LPARAM lParam )
	{
	switch( message )
		{
		case WM_INITDIALOG:
			return TRUE;
		case WM_COMMAND:
			if( LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL )
				{
				EndDialog( hDlg, TRUE );
				return TRUE;
				}
			break;
		}
	return FALSE;
	}

BOOL CALLBACK  
RateProc( HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam )
	{
	static int  oldval;
	int  r;
	char buf[20];

	switch( message )
		{
		case WM_INITDIALOG:
			oldval = eyes.rate;
			sprintf( buf, "%d", oldval );
			SetDlgItemText( hDlg, IDC_RATE, (LPSTR)buf );
			return TRUE;
		case WM_COMMAND:
			if( LOWORD(wParam) == IDOK )
				{
				GetDlgItemText( hDlg, IDC_RATE, (LPSTR)buf, sizeof(buf) );
				sscanf( buf, "%d", &r );
				if( r <= 0 )	r = 1;
				eyes.rate = r;
				EndDialog( hDlg, TRUE );
				InvalidateRect( eyes.GethWnd(), NULL, TRUE );
				}
			else if( LOWORD(wParam) == IDCANCEL )
				{
				EndDialog( hDlg, TRUE );
				}
			return TRUE;
		}
	return FALSE;
	}

// End of file

