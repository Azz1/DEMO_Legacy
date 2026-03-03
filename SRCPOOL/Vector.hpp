#if !defined( _VECTOR_HPP)
#define _VECTOR_HPP 1

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "..\srcpool\mat.h"

extern void Error( const char *str);

// BASE ARRAY CLASS

template <class T> class bMatrix;
template <class T> class bVector
	{
	protected:
		friend class bMatrix<T>;

		T *data;

		void Init(int n)
			{
			if(n < 0)
				Error("Bad vector Size.");

			bVector<T>::n = n;
			data = new T[n];
			if(data == NULL)
				Error("Memory Allocation Failure.");
			}

	public :
		int n;

		bVector()
			{
			n = 0; data = NULL;
			}

		bVector(int n)
			{
			Init(n);
			}

		bVector(int n,T *d);
		bVector(const bVector<T> &v);

		~bVector()
			{
			if( data != NULL )
				delete [] data;
			}

		void Reset( int n );
		int dem(){ return n;}

		void operator = (const bVector<T> &v);
		void operator = (const T *d);
		T & operator [] (int j)
			{
			if(j < n  && j >= 0)
				return data[j];
			else
				{
				Error("Out of range.");
				return data[0];
				}
			}

		virtual int operator == (const bVector<T> &v);
		virtual int operator != (const bVector<T> &v);
	};

template <class T> bVector<T>::bVector(int n,T *d)
	{
	Init(n);

	for(int j = 0; j < n; j++)
		data[j] = d[j];
	}

template <class T> bVector<T>::bVector(const bVector<T> &v)
	{
	Init(v.n);

	for(int j = 0; j < n; j++)
		data[j] = v.data[j];
	}

template <class T> void bVector<T>::Reset( int n )
	{
	if( data != NULL ) delete [] data;
	Init( n );
	}

template <class T> void bVector<T>::operator = (const bVector<T> &v)
	{
	if(n != v.n)
		Error("Size not match.");

	for(int j = 0; j < n; j++)
		data[j] = v.data[j];
	}

template <class T> void bVector<T>::operator = (const T *d)
	{
	for(int j = 0; j < n; j++)
		data[j] = d[j];
	}

template <class T> int bVector<T>::operator == (const bVector<T> &v)
	{
	if(n != v.n)
		return 0;

	for(int j = 0; j < n; j++)
		if(data[j] != v.data[j])
			return 0;
	return 1;
	}

template <class T> int bVector<T>::operator != (const bVector<T> &v)
	{
	if(n != v.n)
		return 1;

	for(int j = 0; j < n; j++)
		if(data[j] != v.data[j])
			return 1;
	return 0;
	}

// NUMERIC ARRAY CLASS

template <class T> class mMatrix;
template <class T> class mVector : public bVector<T>
	{
	public :
		friend class mMatrix<T>;

		mVector() {}
		mVector(int n) : bVector<T>( n )	{}
		mVector(int n,T *d) : bVector<T>( n, d ) {}
		mVector(const mVector<T> &v) : bVector<T>( v ) {}
		mVector(int n,FILE * fp);
		void Load( FILE * fp );

		void operator += (const mVector<T> &v);
		void operator -= (const mVector<T> &v);
		void operator *= (const T &d);
		void operator /= (const T &d);

		virtual int operator == (const mVector<T> &v);
		virtual int operator != (const mVector<T> &v);

		friend mVector<T> operator + (mVector<T> & v1, mVector<T> & v2);
		friend mVector<T> operator - (mVector<T> & v1, mVector<T> & v2);
		friend mVector<T> operator * (mVector<T> & v1, const T & d);
		friend mVector<T> operator / (mVector<T> & v1, const T & d);

		void Show();
	};

template <class T> mVector<T>::mVector(int n,FILE * fp)
	{
	float val;

	Init(n);

	for(int j = 0; j < n; j++)
		{
		fscanf(fp, "%f", &val);
		data[j] = (T)val;
		}
	}

template <class T> void mVector<T>::Show()
	{
	for(int j = 0; j < n; j++)
		printf( "%g ", (float)data[j] );
	printf("\n");
	}

template <class T> void mVector<T>::Load(FILE * fp)
	{
	float val;

	for(int j = 0; j < n; j++)
		{
		fscanf(fp, "%f", &val);
		data[j] = (T)val;
		}
	}

template <class T> void mVector<T>::operator += (const mVector<T> &v)
	{
	if(v.n != n)
		Error("Size not match.");

	for(int j = 0; j < n; j++)
		data[j] += v.data[j];
	}

template <class T> void mVector<T>::operator -= (const mVector<T> &v)
	{
	if(v.n != n)
		Error("Size not match.");

	for(int j = 0; j < n; j++)
		data[j] -= v.data[j];
	}

template <class T> void mVector<T>::operator *= (const T &d)
	{
	for(int j = 0; j < n; j++)
		data[j] *= d;
	}

template <class T> void mVector<T>::operator /= (const T &d)
	{
	if(fabs(d) <= FPS)
		Error("Divided by zero.");

	for(int j = 0; j < n; j++)
		data[j] /= d;
	}

template <class T> int mVector<T>::operator == (const mVector<T> &v)
	{
	if(n != v.n)
		return 0;

	for(int j = 0; j < n; j++)
		if(fabs(data[j] - v.data[j]) > FPS)
			return 0;
	return 1;
	}

template <class T> int mVector<T>::operator != (const mVector<T> &v)
	{
	if(n != v.n)
		return 1;

	for(int j = 0; j < n; j++)
		if(fabs(data[j] - v.data[j]) > FPS)
			return 1;
	return 0;
	}


template <class T> mVector<T> operator + (mVector<T> & v1, mVector<T> & v2)
	{
	if(v1.n != v2.n)
		Error("Size not match.");

	mVector<T> result(v1.n);

	for(int j = 0; j < v1.n; j++)
		result[j] = v1[j] + v2[j];

	return result;
	}

template <class T> mVector<T> operator - (mVector<T> & v1, mVector<T> & v2)
	{
	if(v1.n != v2.n)
		Error("Size not match.");

	mVector<T> result(v1.n);

	for(int j = 0; j < v1.n; j++)
		result[j] = v1[j] - v2[j];

	return result;
	}

template <class T> mVector<T> operator * (mVector<T> & v1, const T & d)
	{
	mVector<T> result(v1.n);

	for(int j = 0; j < v1.n; j++)
		result[j] = v1[j] * d;

	return result;
	}

template <class T> mVector<T> operator / (mVector<T> & v1, const T & d)
	{
	if(fabs(d) < FPS)
		Error("Divided by zero.");

	mVector<T> result(v1.n);

	for(int j = 0; j < v1.n; j++)
		result[j] = v1[j] / d;

	return result;
	}

#endif
