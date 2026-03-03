// Points.hpp
#if !defined(_POINTS_HPP)
#define _POINTS_HPP   1

#include "..\srcpool\mat.h"

class fPoint
	{
	private:
		float p[2];
	public:
		fPoint(){p[0] = p[1] = 0.0;}
		fPoint(float x, float y){p[0] = x; p[1] = y;}
		fPoint( const fPoint& other){p[0] = other.p[0]; p[1] = other.p[1];}

		float & operator [](int j)
			{
			return p[j];
			}

		void operator = (const fPoint& other)
			{
			p[0] = other.p[0]; p[1] = other.p[1];
			}

		BOOL operator ==(const fPoint& other) const
			{
			return (fabs(other.p[0]-p[0]) < FPS) && (fabs(other.p[1]-p[1]) < FPS);
			}
	};


class fCurve : public CArray<fPoint,fPoint>
	{
	public:
		fCurve(){}
		fCurve( const fCurve& other)
		{
			Copy(other);
		}
		
		void operator = (const fCurve& other)
		{
			RemoveAll();
			Copy(other);
		}

		BOOL operator ==(const fCurve& other) const { return &other == this; }
	};

class fLevel : public CArray<fCurve,fCurve>
	{
	public:
		fLevel(){}
		fLevel( const fLevel& other)
		{
			Copy(other);
		}
		
		void operator = (const fLevel& other)
		{
			RemoveAll();
			Copy(other);
		}

		void Copy( const fLevel& src )
		{
			for( int i=0; i<src.GetSize(); i++ )
				Add(src[i]);
		}

		BOOL operator ==(const fLevel& other) const { return &other == this; }
	};



#endif
