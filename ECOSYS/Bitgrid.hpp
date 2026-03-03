#if !defined(_BITGRID_HPP)
#define _BITGRID_HPP 1

#include "BitSet.hpp"

class BitGrid : public BitSet
	{
	private:
		unsigned long Width;

	public:
		BitGrid(unsigned long x_dim,unsigned long y_dim)
					: BitSet(x_dim*y_dim)
			{
			Width = x_dim;
			}

		void Include(unsigned long x_pos,unsigned long y_pos)
			{
			BitSet::Include(y_pos*Width + x_pos);
			}

		void Exclude(unsigned long x_pos,unsigned long y_pos)
			{
			BitSet::Exclude(y_pos*Width + x_pos);
			}

		int IsSet(unsigned long x_pos,unsigned long y_pos)
			{
			if(  x_pos < 0 || x_pos >= Width || y_pos < 0 ) 
			  return 0;
			return BitSet :: operator [] (y_pos*Width + x_pos);
			}
	};
#endif
