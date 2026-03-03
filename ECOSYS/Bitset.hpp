// bitset.hpp

#if !defined(_BITSET_HPP)
#define _BITSET_HPP 1

#include <stddef.h>
#include <string.h>

class BitSet
	{
	protected:
		unsigned long Length;
		unsigned char * Data;

		BitSet()
			{
			Length  = 0L;
			Data	= NULL;
			}

	public:
		
		BitSet(unsigned long size);

		BitSet(BitSet & bs);

		~BitSet(void);

		void operator = (BitSet &bs);

		unsigned long Size()
			{
			return Length;
			}

		void Include(unsigned long bit)
			{
			if(bit < Length)
				Data[bit>>3] |= (unsigned char)(1 << (bit&7L));
			}

		void Exclude(unsigned long bit)
			{
			if(bit < Length)
				Data[bit>>3] &= ~(unsigned char)(1 << (bit&7L));
			}

		void AllOn()
			{
			memset(Data, '\xff', (int)(Length + 7)/8);
			}

		void AllOff()
			{
			memset(Data, '\x00', (int)(Length + 7)/8);
			}

		BitSet operator & (BitSet & bs);
		BitSet operator &= (BitSet & bs);

		BitSet operator + (BitSet & bs);
		BitSet operator += (BitSet & bs);

		BitSet operator | (BitSet & bs);
		BitSet operator |= (BitSet & bs);

		BitSet operator - (BitSet & bs);
		BitSet operator -= (BitSet & bs);

		BitSet operator ~ ();

		int operator == (BitSet & bs);

		int operator != (BitSet & bs);

		int operator [] (unsigned long bit)
			{
			if(bit < Length)
				return (int)(Data[(int)(bit/8)] & (1 << ((int)bit & 7)));
			else
				return 0;
			}
	};
#endif
