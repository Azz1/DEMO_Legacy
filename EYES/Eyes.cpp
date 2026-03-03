// Eyes.cpp

#include "Eyes.hpp"
#include <math.h>

BOOL 
DrawRect( HDC hDC, int sx, int sy, int ex, int ey )
	{
	MoveToEx( hDC, sx, sy, NULL );
	LineTo( hDC, ex, sy );
	LineTo( hDC, ex, ey );
	LineTo( hDC, sx, ey );
	return LineTo( hDC, sx, sy );
	}

void 
Eyes :: Attach( HINSTANCE hinst, HWND hwnd )
	{
	POINT   p;

	hInst   = hinst;
	hWnd    = hwnd;
	pflag   = 0;
	hMenu   = GetMenu( hWnd );
	SetMenu( hWnd, NULL );

	//hHook = SetWindowsHookEx( WH_GETMESSAGE, (HOOKPROC)EyesHookProc, hInst, NULL );
	state      = 0;
	lbdown     = 0;
	rate		  = 1;

	exitflag = 0;
	GetCursorPos( &p );
	hThread = CreateThread( NULL, 1024, (LPTHREAD_START_ROUTINE)EyesThread, (LPVOID)&p, 0, &Tid );
	}

void 
Eyes :: Release()
	{
	//UnhookWindowsHookEx( hHook );
	exitflag = 1;
	}

void 
Eyes :: DecideEyeExt()
	{
	int  len, wid;
	RECT rect;

	GetClientRect( hWnd, &rect );
	len = rect.right - rect.left;
	wid = rect.bottom - rect.top;

	PenWidth = len / 30;
	if( PenWidth == 0 ) PenWidth = 1;

	xL  = len / 4;
	xR  = 3 * len / 4;
	yL  = yR = wid / 2;

	a  = xL - 3 * PenWidth - 3;
	b  = yL - 3 * PenWidth - 3;
	if( b <= 0 ) b = 1;

	aP = a / 5;
	bP = b / 5;
	if( aP < 3 ) aP = 3;
	if( bP < 3 ) bP = 3;

	A  = rate * a;
	B  = rate * b;

	pxl = pyl = pxr = pyr = -1;
	}

void 
Eyes :: GetPupil( int x, int y, int * xe, int * ye )
	{
	long    xn, yn;
	double  alpha;

	xn = (long) ((double)( (long)a * x ) / (double)A);
	yn = (long) ((double)( (long)b * y ) / (double)B);

	if( (double)( xn * xn )/(double)( a * a )
				  + (double)( yn * yn )/(double)( b * b ) > 1.0 )
		{
		if( x == 0 )
			{
			xn = 0;
			yn = ( y > 0 )? b : -b;
			}
		else
			{
			alpha = atan2( (double)( (long)A * y ),
							(double)( (long)B * x ) );

			xn = (long) (a * cos( alpha ));
			yn = (long) (b * sin( alpha ));
			}
		}

	* xe = (int)xn;
	* ye = (int)yn;
	}

void 
Eyes :: DrawEyes( HDC hDC, int which, int xe, int ye )
	{
	int    	x ,y;
	HPEN   	hOldPen;
	HBRUSH  saveBrush;
	HBRUSH  brush;

	if( ! which )
		{
		x = xL;	   y = yL;
		xe += xL;  ye += yL;
		if( xe == pxl && ye == pyl )
			return;
		pxl = xe;  pyl = ye;
		}
	else
		{
		x = xR;    y = yR;
		xe += xR;  ye += yR;
		if( xe == pxr && ye == pyr )
			return;
		pxr = xe;  pyr = ye;
		}

	hOldPen = (struct HPEN__*)SelectObject( hDC, CreatePen( PS_SOLID, PenWidth,
							  RGB( 0, 0, 0 ) ) );

	Ellipse( hDC, x - a - 2*PenWidth - 3, y - b - 2*PenWidth - 3,
				 x + a + 2*PenWidth + 3, y + b + 2*PenWidth + 3 );
	brush = CreateSolidBrush(RGB(0, 0, 0));
	saveBrush = (struct HBRUSH__*)SelectObject(hDC, brush );
	Ellipse( hDC, xe - aP, ye - bP, xe + aP, ye + bP );
	DeleteObject( SelectObject( hDC,saveBrush ) );

	DeleteObject( SelectObject( hDC, hOldPen ) );
	}

void 
Eyes :: Paint( HDC hDC, long posx, long posy )
	{
	RECT   rc;
	int    px, py, xe, ye, x, y;

	GetWindowRect( hWnd, & rc );

	px  = posx - rc.left;
	py  = posy - rc.top;

	x   = px - xL;
	y   = py - yL;

	GetPupil( x, y, &xe, &ye );
	DrawEyes( hDC, 0, xe, ye );

	x   = px - xR;
	y   = py - yR;
	GetPupil( x, y, &xe, &ye );
	DrawEyes( hDC, 1, xe, ye );
	}

void 
Eyes :: DoPaint()
	{
	HDC	      hdc;
	PAINTSTRUCT	ps;
	POINT			pos;

	DecideEyeExt();
	hdc = BeginPaint(hWnd,&ps);

	GetCursorPos( &pos );
	Paint( hdc, pos.x, pos.y );

	EndPaint( hWnd, &ps );
	}

void 
Eyes :: DoChange()
	{
	long  style;

	pflag = 1;
	style = GetWindowLong( hWnd, GWL_STYLE );

	if( ! state )
		{
		state = 1;
		SetWindowLong( hWnd, GWL_STYLE,
				  ( style & (~WS_POPUP) ) | WS_OVERLAPPEDWINDOW );
		SetMenu( hWnd, hMenu );
		}
	else
		{
		state = 0;
		SetWindowLong( hWnd, GWL_STYLE,
				  ( style & (~WS_OVERLAPPEDWINDOW) ) | WS_POPUP );
		SetMenu( hWnd, NULL );
		}
	}

void 
Eyes :: DoSee( long posx, long posy )
	{
	HDC	hdc;

	if( pflag )
		{
		pflag = 0;
		return;
		}

	hdc = GetDC(hWnd);

	Paint( hdc, posx, posy );

	ReleaseDC(hWnd,hdc);
	}

int 
Eyes :: DoMove()
	{
	HDC         hDC;
	HANDLE      oldPen;
	POINT	    point;
	int 	    wid, len;

	if( ! state )
		{
		if( lbdown )
			{
			hDC    = CreateDC( "DISPLAY", NULL, NULL, NULL );
			oldPen = SelectObject( hDC, CreatePen( PS_SOLID, 1,
							RGB(255,255,255) ) );
			SetROP2( hDC, R2_XORPEN );

			DrawRect( hDC, oldrect.left, oldrect.top,
						  oldrect.right, oldrect.bottom );

			GetCursorPos( & point );

			len 	       = oldrect.right - oldrect.left;
			wid 	       = oldrect.bottom - oldrect.top;

			oldrect.left   = point.x - dx;
			oldrect.top    = point.y - dy;
			oldrect.right  = oldrect.left + len;
			oldrect.bottom = oldrect.top + wid;

			DrawRect( hDC, oldrect.left, oldrect.top,
					     oldrect.right, oldrect.bottom );

			DeleteObject(SelectObject(hDC, oldPen));
			DeleteDC( hDC );

			}
		}
	return state;
	}


int 
Eyes :: DoLBDown()
	{
	HDC         hDC;
	HANDLE      oldPen;
	POINT	    point;

	SetCapture(hWnd);
	if( ! state )
		{
		lbdown = 1;

		hDC    = CreateDC( "DISPLAY", NULL, NULL, NULL );
		GetWindowRect( hWnd, &oldrect );
		GetCursorPos( & point );

		dx = point.x - oldrect.left;
		dy = point.y - oldrect.top;

		oldPen = SelectObject( hDC, CreatePen( PS_SOLID, 1,
							RGB(255,255,255) ) );
		SetROP2( hDC, R2_XORPEN );
		DrawRect( hDC, oldrect.left, oldrect.top,
						  oldrect.right, oldrect.bottom );
		DeleteObject(SelectObject(hDC, oldPen));

		DeleteDC( hDC );
		}

	return state;
	}

int 
Eyes :: DoLBUp()
	{
	HDC         hDC;
	HANDLE      oldPen;
	int 	    wid, len;

	if( ! state && lbdown )
		{
		lbdown = 0;

		hDC    = CreateDC( "DISPLAY", NULL, NULL, NULL );
		oldPen = SelectObject( hDC, CreatePen( PS_SOLID, 1,
							RGB(255,255,255) ) );
		SetROP2( hDC, R2_XORPEN );

		DrawRect( hDC, oldrect.left, oldrect.top,
						  oldrect.right, oldrect.bottom );

		len    = oldrect.right - oldrect.left;
		wid    = oldrect.bottom - oldrect.top;

		InvalidateRect( hWnd, NULL, TRUE );
		MoveWindow( hWnd, oldrect.left, oldrect.top, len, wid, TRUE );

		DeleteObject(SelectObject(hDC, oldPen));
		DeleteDC( hDC );
		pflag = 1;
		}

	ReleaseCapture();
	return state;
	}

void 
Eyes :: DoSize()
	{
	pflag = 1;
	}

void 
Eyes :: DoShow()
	{
	SetWindowPos( hWnd, NULL, 0,0,0,0,
						SWP_HIDEWINDOW
					 | SWP_NOMOVE
					 | SWP_NOSIZE
					 | SWP_NOZORDER );
	MessageBeep(0);
	Sleep(40);
	SetWindowPos( hWnd, NULL, 0,0,0,0,
						SWP_SHOWWINDOW
					 | SWP_NOMOVE
					 | SWP_NOSIZE
					 | SWP_NOZORDER );
	}

void 
Eyes :: DoClose()
	{
	SendMessage( hWnd, WM_DESTROY, NULL, NULL );
	}

void 
Eyes :: DoCommand( WPARAM wParam, LPARAM lParam )
	{
	switch( LOWORD(wParam) )
		{
		case IDM_EXIT:
			SendMessage( hWnd, WM_CLOSE, 0, 0L );
			break;

		case IDM_RATE:
			DialogBox( hInst, "RateBox", hWnd, (DLGPROC)RateProc );
			break;

		case IDM_ABOUT:
			DialogBox( hInst, "AboutBox", hWnd,	(DLGPROC)AboutProc );
			break;

		default:
			DefWindowProc( hWnd, WM_COMMAND, wParam, lParam );
		}
	}


// End of file

