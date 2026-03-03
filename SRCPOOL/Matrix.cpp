// Matrix.cpp

#include "..\srcpool\Matrix.hpp"

void Error( const char *str )
	{
	throw str;
	}

fMatrix Inverse(const fMatrix & m1)
	{
	if(m1.m != m1.n)
		Error("Bad matrix dimension.");

	fMatrix   I(m1.m);
	fMatrix   mid(Union(m1,I));

	for(int i = 0; i < m1.m; i++)
		{
		float div = mid[i][i];
		if(fabs(div) < FPS)
			Error("Bad matrix, divide by zero.");

		for(int j = i; j < mid.n; j++)
			mid[i][j] /= div;

		for(int k = 0; k < mid.m; k++)
			{
			int l;
			if(k != i)
				{
				float mul = mid[k][i];
				for(l = i; l < mid.n; l++)
					mid[k][l] -= mid[i][l]*mul;
				}
			}
		}
	fMatrix result(Sub(mid,0,m1.n,m1.m,m1.n));
	return result;
	}


// End of file
