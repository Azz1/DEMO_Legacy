#if !defined( _MATRIX_HPP)
#define _MATRIX_HPP 1

#include "..\srcpool\Vector.hpp"

// BASE MATRIX CLASS

template <class T> class bMatrix
	{
	protected:
		bVector<T> *data;

		void Init(int m, int n);

	public :
		int m,n;

		bMatrix()
			{
			m = n = 0;
			data = NULL;
			}

		bMatrix(int m, int n);
		bMatrix(int m, int n, T d[]);
		bMatrix(const bMatrix<T> &m);
		bMatrix(int n);

		~bMatrix()
			{
			if( data != NULL )
				delete [] data;
			}

		void Reset(int m, int n);
		void Reset(int m, int n, T d[]);
		void Reset(const bMatrix<T> &m);
		void Reset(int n);

		int demm(){ return m;}
		int demn(){ return n;}

		void operator = (const bMatrix<T> &m);
		void operator = (const T d[]);
		bVector<T> & operator [] (int i)
			{
			if(i < m  && i >= 0)
				return data[i];
			else
				{
				Error("Out of range.");
				return data[0];
				}
			}

		virtual int operator == (const bMatrix<T> &m);
		virtual int operator != (const bMatrix<T> &m);

		friend bMatrix<T> Turn(const bMatrix<T> & m1);
		friend bMatrix<T> Sub(const bMatrix<T> & m1, int i, int j, int w, int l);
		friend bMatrix<T> Union(const bMatrix<T> & m1, const bMatrix<T> & m2);
	};

template <class T> bMatrix<T>::bMatrix(int m, int n)
	{
	Init(m, n);
	}

template <class T> void bMatrix<T>::Init(int m, int n)
	{
	if(m < 0)
		Error("Bad Matrix Size.");

	bMatrix<T>::m = m;
	bMatrix<T>::n = n;
	data = new bVector<T>[m];
	if(data == NULL)
		Error("Memory Allocation Failure.");

	for(int i = 0; i < m; i++)
		data[i].Init(n);
	}

template <class T> bMatrix<T>::bMatrix(int m, int n, T d[])
	{
	Init(m, n);

	for(int i = 0; i < m; i++)
		data[i] = d+i*n;
	}

template <class T> bMatrix<T>::bMatrix(const bMatrix<T> &m)
	{
	Init(m.m, m.n);

	for(int i = 0; i < m.m; i++)
		data[i] = m.data[i];
	}

template <class T> bMatrix<T>::bMatrix(int n)
	{
	Init(n, n);
	}

template <class T> void bMatrix<T>::Reset(int m, int n)
	{
	if( data != NULL ) delete [] data;
	Init(m, n);
	}

template <class T> void bMatrix<T>::Reset(int m, int n, T d[])
	{
	if( data != NULL ) delete [] data;
	Init(m, n);

	for(int i = 0; i < m; i++)
		data[i] = d+i*n;
	}

template <class T> void bMatrix<T>::Reset(const bMatrix<T> &m)
	{
	if( data != NULL ) delete [] data;
	Init(m.m, m.n);

	for(int i = 0; i < m.m; i++)
		data[i] = m.data[i];
	}

template <class T> void bMatrix<T>::Reset(int n)
	{
	if( data != NULL ) delete [] data;
	Init(n, n);
	}

template <class T> void bMatrix<T>::operator = (const bMatrix<T> &m)
	{
	if(bMatrix<T>::m != m.m)
		Error("Size not match.");

	for(int i = 0; i < m.m; i++)
		data[i] = m.data[i];
	}

template <class T> void bMatrix<T>::operator = (const T d[])
	{
	for(int i = 0; i < m; i++)
		data[i] = d+i*n;
	}

template <class T> bMatrix<T> Turn(const bMatrix<T> & m1)
	{
	bMatrix<T> result(m1.n,m1.m);

	int i = 0;
	int j = 0;
	for(i = 0; i < m1.m; i++)
		for(j = 0; j < m1.n; j++)
			result.data[j][i] = m1.data[i][j];

	return result;
	}

template <class T> bMatrix<T> Sub(const bMatrix<T> & m1, int i, int j, int w, int l)
	{
	if(i >= m1.m || j >= m1.n || i < 0 || j < 0)
		Error("Out of range.");

	if(i + w > m1.m)	w = m1.m - i;
	if(j + l > m1.n)	l = m1.n - j;

	bMatrix<T> result(w,l);

	int k = 0;
	int t = 0;
	for(k = 0; k < w; k++)
		for(t = 0; t < l; t++)
			result.data[k][t] = m1.data[i+k][j+t];

	return result;
	}

template <class T> bMatrix<T> Union(const bMatrix<T> & m1, const bMatrix<T> & m2)
	{
	if(m1.m != m2.m)
		Error("Size not match.");

	bMatrix<T> result(m1.m,m1.n+m2.n);

	for(int i = 0; i < m1.m; i++)
		{
                int j;
		for(j = 0; j < m1.n; j++)
			result.data[i][j] = m1.data[i][j];

		for(j = 0; j < m2.n; j++)
			result.data[i][m1.n+j] = m2.data[i][j];
		}
	return result;
	}

template <class T> int bMatrix<T>::operator == (const bMatrix<T> &m)
	{
	if(bMatrix<T>::m != m.m || bMatrix<T>::n != m.n)
		return 0;

	for(int i = 0; i < m.m; i++)
		if(data[i] != m.data[i])
			return 0;
	return 1;
	}

template <class T> int bMatrix<T>::operator != (const bMatrix<T> &m)
	{
	if(bMatrix<T>::m != m.m || bMatrix<T>::n != m.n)
		return 1;

	for(int i = 0; i < m.m; i++)
		if(data[i] != m.data[i])
			return 1;
	return 0;
	}

// NUMERIC MATRIX CLASS

template <class T> class mMatrix : public bMatrix<T>
	{
	public :
		mMatrix() {}
		mMatrix(int m, int n) : bMatrix<T>( m, n ) {}
		mMatrix(int m, int n, T d[]) : bMatrix<T>( m, n, d ) {}
		mMatrix(const bMatrix<T> &m) : bMatrix<T>( m ) {}
		mMatrix(int n);
		mMatrix(int m, int n, FILE * fp);

		void Reset(int m, int n) { bMatrix<T>::Reset(m,n); }
		void Reset(int m, int n, T d[]) { bMatrix<T>::Reset(m,n,d); }
		void Reset(const bMatrix<T> &m) { bMatrix<T>::Reset(m); }
		void Reset(int n);
		void Reset(int m, int n, FILE * fp);
		void Dump( FILE * fp );

		void operator += (const mMatrix<T> &m);
		void operator -= (const mMatrix<T> &m);
		void operator *= (const T &d);
		void operator /= (const T &d);

		virtual int operator == (const mMatrix<T> &m);
		virtual int operator != (const mMatrix<T> &m);

		friend mMatrix<T> operator + (mMatrix<T> & m1, mMatrix<T> & m2);
		friend mMatrix<T> operator - (mMatrix<T> & m1, mMatrix<T> & m2);
		friend mMatrix<T> operator * (mMatrix<T> & m1, mMatrix<T> & m2);
		friend mMatrix<T> operator * (mMatrix<T> & m1, const T & d);
		friend mMatrix<T> operator / (mMatrix<T> & m1, const T & d);

		void Show();
	};

template <class T> mMatrix<T>::mMatrix(int n) : bMatrix<T>( n )
	{
	for(int i = 0; i < n; i++)
		{
		for(int j = 0; j < i; j++)
			data[i][j] = data[j][i] = 0.0;
		data[i][i] = 1.0;
		}
	}

template <class T> mMatrix<T>::mMatrix(int m, int n, FILE * fp)
	{
	float val;

	Init(m, n);

	for(int i = 0; i < m; i++)
		for(int j = 0; j < n; j++)
			{
			fscanf(fp, "%f", &val);
			data[i][j] = (T)val;
			}
	}

template <class T> void mMatrix<T>::Reset(int n)
	{
	bMatrix<T>::Reset(n);

	for(int i = 0; i < n; i++)
		{
		for(int j = 0; j < i; j++)
			data[i][j] = data[j][i] = 0.0;
		data[i][i] = 1.0;
		}
	}

template <class T> void mMatrix<T>::Reset(int m, int n, FILE * fp)
	{
	float val;

	if( data != NULL ) delete [] data;
	Init(m, n);

	for(int i = 0; i < m; i++)
		for(int j = 0; j < n; j++)
			{
			fscanf(fp, "%f", &val);
			data[i][j] = (T)val;
			}
	}

template <class T> void mMatrix<T>::Dump( FILE * fp )
	{
	for( int i = 0; i < m; i ++ )
		{
		for( int j = 0; j < n; j ++ )
			fprintf( fp, "%g ", (float)data[i][j] );
		fprintf( fp, "\n" );
		}
	}

template <class T> void mMatrix<T>::Show()
	{
	for(int i = 0; i < m; i++)
		{
		for(int j = 0; j < n; j++)
			printf( "%g ", (float)data[i][j] );
		printf( "\n" );
		}
	}

template <class T> void mMatrix<T>::operator += (const mMatrix<T> &m)
	{
	if(m.m != mMatrix<T>::m)
		Error("Size not match.");

	for(int i = 0; i < m.m; i++)
		for(int j = 0; j < m.n; j ++)
			data[i][j] += m.data[i][j];
	}

template <class T> void mMatrix<T>::operator -= (const mMatrix<T> &m)
	{
	if(m.m != mMatrix<T>::m)
		Error("Size not match.");

	for(int i = 0; i < m.m; i++)
		for(int j = 0; j < m.n; j ++)
			data[i][j] -= m.data[i][j];
	}

template <class T> void mMatrix<T>::operator *= (const T &d)
	{
	for(int i = 0; i < m; i++)
		for(int j = 0; j < n; j ++)
			data[i][j] *= d;
	}

template <class T> void mMatrix<T>::operator /= (const T &d)
	{
	for(int i = 0; i < m; i++)
		for(int j = 0; j < n; j ++)
			data[i][j] /= d;
	}

template <class T> int mMatrix<T>::operator == (const mMatrix<T> &m)
	{
	if(bMatrix<T>::m != m.m || bMatrix<T>::n != m.n)
		return 0;

	for(int i = 0; i < m.m; i++)
		for(int j = 0; j < m.n; j ++)
			if( fabs(data[i][j] - m.data[i][j]) > FPS )
				return 0;
	return 1;
	}

template <class T> int mMatrix<T>::operator != (const mMatrix<T> &m)
	{
	if(bMatrix<T>::m != m.m || bMatrix<T>::n != m.n)
		return 1;

	for(int i = 0; i < m.m; i++)
		for(int j = 0; j < m.n; j ++)
			if( fabs(data[i][j] - m.data[i][j]) > FPS )
				return 1;
	return 0;
	}


template <class T> mMatrix<T> operator + (mMatrix<T> & m1, mMatrix<T> & m2)
	{
	if(m1.m != m2.m || m1.n != m2.n)
		Error("Size not match.");

	mMatrix<T> result(m1.m,m1.n);

	for(int i = 0; i < m1.m; i++)
		for(int j = 0; j < m1.n; j ++)
			result.data[i][j] = m1.data[i][j] + m2.data[i][j];

	return result;
	}

template <class T> mMatrix<T> operator - (mMatrix<T> & m1, mMatrix<T> & m2)
	{
	if(m1.m != m2.m || m1.n != m2.n)
		Error("Size not match.");

	mMatrix<T> result(m1.m,m1.n);

	for(int i = 0; i < m1.m; i++)
		for(int j = 0; j < m1.n; j ++)
			result.data[i][j] = m1.data[i][j] - m2.data[i][j];

	return result;
	}

template <class T> mMatrix<T> operator * (mMatrix<T> & m1, mMatrix<T> & m2)
	{
	if(m1.n != m2.m)
		Error("Size not match.");

	mMatrix<T> result(m1.m,m2.n);

	int i = 0;
	int j = 0;

	for(i = 0; i < m1.m; i++)
		for(j = 0; j < m2.n; j++)
			{
			result[i][j] = 0.0;
			for(int k = 0; k < m1.n; k++)
				result[i][j] += m1[i][k]*m2[k][j];
			}

	return result;
	}

template <class T> mMatrix<T> operator * (mMatrix<T> & m1, const T & d)
	{
	mMatrix<T> result(m1.m,m1.n);

	for(int i = 0; i < m1.m; i++)
		for(int j = 0; j < m1.n; j ++)
			result.data[i][j] = m1.data[i][j] * d;

	return result;
	}

template <class T> mMatrix<T> operator / (mMatrix<T> & m1, const T & d)
	{
	if(fabs(d) < FPS)
		Error("Divided by zero.");

	mMatrix<T> result(m1.m,m1.n);

	for(int i = 0; i < m1.m; i++)
		for(int j = 0; j < m1.n; j ++)
			result.data[i][j] = m1.data[i][j] / d;

	return result;
	}

typedef mMatrix<float>  fMatrix;

fMatrix Inverse(const fMatrix & m1);

#endif
