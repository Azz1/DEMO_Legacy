// Scurve.cpp

#include "diagram.hpp"

void Diagram::Get_dp( fCurve & p, mMatrix<float> & dp, mVector<float> & L, int n )
	{
	mVector<float> U(n), a(n);
	mMatrix<float> C(n,2), b(n,2);

	int i;

	C[0][0] = 3.0 * ( p[1][0] - p[0][0] ) / L[0];
	C[0][1] = 3.0 * ( p[1][1] - p[0][1] ) / L[0];
	C[n-1][0] = 3.0 * ( p[n-1][0] - p[n-2][0] ) / L[n-2];
	C[n-1][1] = 3.0 * ( p[n-1][1] - p[n-2][1] ) / L[n-2];

	U[0] = 1.0;
	U[n-1] = 0.0;

	for( i = 1; i < n-1; i ++ )
		{
		U[i] = L[i-1] / ( L[i] + L[i-1]);

		C[i][0] = 3.0 * ( ( 1.0 - U[i] ) * ( p[i][0] - p[i-1][0] ) / L[i-1]
				+ U[i] * ( p[i+1][0] - p[i][0] ) / L[i] );

		C[i][1] = 3.0 * ( ( 1.0 - U[i] ) * ( p[i][1] - p[i-1][1] ) / L[i-1]
				+ U[i] * ( p[i+1][1] - p[i][1] ) / L[i] );
		}

	a[0] = -U[0] / 2.0;
	b[0][0] = C[0][0] / 2.0;
	b[0][1] = C[0][1] / 2.0;

	for( i = 1; i < n; i ++ )
		{
		double mid = 2.0 + ( 1.0 - U[i] ) * a[i-1];

		a[i] = -U[i] / mid;

		b[i][0] = ( C[i][0] - ( 1.0 - U[i] ) * b[i-1][0] ) / mid;
		b[i][1] = ( C[i][1] - ( 1.0 - U[i] ) * b[i-1][1] ) / mid;
		}

	dp[n-1][0] = b[n-1][0];
	dp[n-1][1] = b[n-1][1];

	for( i = n-2; i >= 0; i -- )
		{
		dp[i][0] = a[i] * dp[i+1][0] + b[i][0];
		dp[i][1] = a[i] * dp[i+1][1] + b[i][1];
		}
	}

int Diagram::Scurve( CDC *dc, LPRECT rect, int s, COLORREF color )
	{
	CPen   * savePen;
	CPen	 Pen(PS_SOLID, 1, color);
	fCurve & p = l[s];
	int n = p.GetSize();

	mMatrix<float> dp(n);
	mVector<float> L(n);
	double t,dt;
	double x,y,x0,y0;
	int i,c;

	for( i = 0; i<n-1; i++ )
		L[i] = sqrt( ( p[i+1][0] - p[i][0] ) * ( p[i+1][0] - p[i][0] )
				+ ( p[i+1][1] - p[i][1] ) * ( p[i+1][1] - p[i][1] ) );

	Get_dp( p, dp, L, n );

	for( i = 0; i < n-1; i++ )
		{
		c = 0;
		t = 0.0;
		dt = L[i] / 100;
		x0 = p[i][0];
		y0 = p[i][1];

		savePen = dc->SelectObject(&Pen);
		dc->SetROP2( R2_COPYPEN );

		while( c <= 100 )
			{
			double l1 = L[i];
			double l2 = l1 * l1;
			double l3 = l2 * l1;

			if( GetInputState() )
				{
				dc->SelectObject(savePen);
				return 0;
				}

			x =   ( 2*p[i][0] - 2*p[i+1][0] + dp[i][0] * l1 + dp[i+1][0] * l1 ) * t * t * t / l3
				+ ( - 3*p[i][0] + 3*p[i+1][0] - 2*dp[i][0]*l1 - dp[i+1][0]*l1 ) * t * t / l2
				+ dp[i][0] * t
				+ p[i][0];

			y =   ( 2*p[i][1] - 2*p[i+1][1] + dp[i][1] * l1 + dp[i+1][1] * l1 ) * t * t * t / l3
				+ ( - 3*p[i][1] + 3*p[i+1][1] - 2*dp[i][1]*l1 - dp[i+1][1]*l1 ) * t * t / l2
				+ dp[i][1] * t
				+ p[i][1];

			dc->MoveTo( rect->left+x0, rect->bottom-y0 );
			dc->LineTo( rect->left+x, rect->bottom-y );

			x0 = x;
			y0 = y;

			t += dt;
			c ++;
			}
		}
	dc->SelectObject(savePen);
	return 1;
	}

int Diagram::Dline( CDC *dc, LPRECT rect, int s, COLORREF color )
	{
	CPen   * savePen;
	CPen	 Pen(PS_SOLID, 1, color);
	fCurve & p = l[s];
	int n = p.GetSize();
	int i;

	savePen = dc->SelectObject(&Pen);
	dc->SetROP2( R2_COPYPEN );
	for( i = 0; i < n-1; i++ )
		{
		dc->MoveTo( rect->left+p[i][0],   rect->bottom-p[i][1] );
		dc->LineTo( rect->left+p[i+1][0], rect->bottom-p[i+1][1] );
		}
	dc->SelectObject(savePen);
	return 1;
	}

// End of file
