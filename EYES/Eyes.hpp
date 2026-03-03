// Eyes.hpp

#if !defined(_EYES_HPP)
#define _EYES_HPP	1

#include <windows.h>
#include <stdio.h>
#include "eyes.h"

class Eyes
	{
	private:
		HINSTANCE  hInst;
		HWND    	  hWnd;
		HMENU   	  hMenu;
		HANDLE	  hThread;
		DWORD		  Tid;
		//HHOOK	  	  hHook;

		int    state;
		int    lbdown;
		int    pflag;

		int    PenWidth;

		int    xL,  yL,  xR,  yR;
		int    pxl, pyl, pxr, pyr;
		int    a,   b,   A,   B,   aP,   bP;

		// Move arguments
		RECT   oldrect;
		int    dx, dy;

		void DecideEyeExt();
		void GetPupil( int x, int y, int * xe, int * ye );
		void DrawEyes( HDC hDC, int which, int xe, int ye );
		void Paint( HDC hDC, long posx, long posy );

	public:
		int    rate;
		int	 exitflag;

		Eyes() {};
		~Eyes() {};

		void Attach( HINSTANCE hinst, HWND hwnd );
		void Release();

		HWND    GethWnd()    { return hWnd; }
		//HHOOK	  GethHook()	{ return hHook; }
		int     GetState()   { return state; }

		void DoChange();
		void DoPaint();
		void DoSee( long posx, long posy );
		void DoCommand( WPARAM wParam, LPARAM lParam );

		int  DoMove();
		int  DoLBDown();
		int  DoLBUp();
		void DoSize();
		void DoShow();

		void DoClose();
	};

extern "C"
{
LRESULT CALLBACK  EyesProc (HWND hWnd, UINT Message,
	 WPARAM wParam, LPARAM lParam);

//LRESULT CALLBACK EyesHookProc (int nCode, WPARAM wParam, LPARAM lParam);
DWORD EyesThread( LPVOID param );

BOOL CALLBACK AboutProc( HWND hDlg, UINT message,
				WPARAM wParam, LPARAM lParam );
BOOL CALLBACK RateProc( HWND hDlg, UINT message,
				WPARAM wParam, LPARAM lParam );
}

#endif

// End of file
