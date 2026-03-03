#if !defined(_GRAZER_HPP)
#define _GRAZER_HPP 1

#include "Creature.hpp"
#include "BitGrid.hpp"

#define RandVal(n) ((rand()%(n)))

class FoodGrid : public BitGrid
	{
	protected:
		long count;

	public:
		FoodGrid(int x_dim,int y_dim):BitGrid(x_dim, y_dim) { count = 0l; }

		long Population() { return count; }

		void Include(int x, int y)
			{
			count ++;
			BitGrid::Include(x, y);
			}

		void Exclude(int x, int y)
			{
			count --;
			BitGrid::Exclude(x, y);
			}
	};

class Grazer : public Creature
	{
	protected:
		unsigned char Movement[8];	// chance of movement in a given direction
		unsigned char MoveCount;	// sum of values in movement[]

		unsigned char Sense;		// distance at witch food is sensed

		static int Count;

		static int MaxEnergy;
		static int MaxAge;
		static int MaxSense;
		static int ReproAge;  		// age at witch a grazer can reproduce
		static int RepEnergy;           // energy required for reproduce
		static int FoodValue;           // energy obtained from eating food
		static int NoMoveGenes;

		static int MoveTable[8][2];

		static FoodGrid *FoodSupply;

	public:
		static int MaxX, MaxY;

		Grazer(HDC hdc,int x,int y);

		Grazer(const Grazer &G);

		~Grazer();

		static int Population()
			{
			return Count;
			}
		static void Empty();

		// set food supply and area dimensions
		static void SetRegion(FoodGrid * food,int xmax,int ymax);

		virtual int Move();

		virtual void Draw();

		virtual void Erase();

		static  void SetValues( int maxage, int repage, int maxeng, int repeng, int fv );
	};

extern int  Gprintf( HANDLE hInst, int x, int y, char far *fmt, ...);

#endif



