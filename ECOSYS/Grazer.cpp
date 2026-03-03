// Grazer.cpp

#include "Grazer.hpp"
#include <stdlib.h>

int Grazer :: Count = 0;
int Grazer :: MaxEnergy = 600;
int Grazer :: MaxAge = 7;
int Grazer :: MaxSense = 3;
int Grazer :: ReproAge = 2;
int Grazer :: RepEnergy = 100;
int Grazer :: FoodValue = 150;
int Grazer :: NoMoveGenes = 8;

int Grazer :: MoveTable[8][2] =
	{{-3,-3},{0,-3},{3,-3},
	 {-3,0},        {3,0},
	 {-3,3}, {0,3}, {3,3}};

FoodGrid * Grazer :: FoodSupply = NULL;
int Grazer :: MaxX = 0;
int Grazer :: MaxY = 0;

Grazer :: Grazer(HDC hdc, int x,int y) : Creature(hdc, 1500,x,y)
	{
	for(int i = 0; i < NoMoveGenes; ++i)
		Movement[i] = 1;

	MoveCount = (unsigned char)NoMoveGenes;

	Sense = 0;

	++ Count;

	Draw();
	}

Grazer :: Grazer(const Grazer & G) : Creature(G.hDC,G.Energy,G.PosX,G.PosY)
	{
	for(int i = 0; i < NoMoveGenes; ++i)
		Movement[i] = G.Movement[i];

	MoveCount = G.MoveCount;

	Sense = G.Sense;

	int choice = RandVal(10);
	int move;

	switch(choice)
		{
		case 1:
		case 2:
		case 3:
			move = RandVal(NoMoveGenes) - 1;

			if(1 == RandVal(2))
				{
				if(Movement[move] == 1)
					{
					Movement[move] ++;
					MoveCount ++;
					}
				}
			else
				{
				if(Movement[move] == 2)
					{
					Movement[move] --;
					MoveCount --;
					}
				}
			break;

		case 4:
			if(1 == RandVal(2))
				{
				if(Sense < MaxSense)
					Sense ++;
				}
			else
				{
				if(Sense > 0)
					Sense --;
				}
		}
	Count ++;
	Draw();
	}

Grazer :: ~Grazer()
	{
	if(CList.Delete(this))
		{
		AfxMessageBox((LPSTR)"Error: Creature can not be deleted from list.", MB_OK );
		}
	Erase();
	-- Count;
	}

void Grazer :: SetRegion(FoodGrid * food,int xmax,int ymax)
	{
	FoodSupply = food;

	MaxX = xmax;
	MaxY = ymax;
	}

int Grazer :: Move()
	{
	++ Age;
	++ AgeRep;

	if((AgeRep >= ReproAge) && (Energy >= RepEnergy))
		{
		AgeRep = 0;

		Energy /= 2;

		Grazer * newG = new Grazer(*this);

		if(newG == NULL)
			{
			AfxMessageBox((LPSTR)"Error: Grazer Repro.", MB_OK );
			}
		}

	int i,x,y,newx,newy,m,move;

	if(Sense > 0)
		{
		int move_value,j,ix,iy;
		int hi_value = -1;

		move = 0;

		for(i = 0; i < NoMoveGenes; ++i)
			{
			move_value = 0;

			x = PosX;
			y = PosY;

			for(j = 0; j < Sense; j++)
				{
				x += MoveTable[i][0];
				y += MoveTable[i][1];

				if(x < 1)
					x = MaxX;
				if(x > MaxX)
					x = 1;
				if(y < 1)
					y = MaxY;
				if(y > MaxY)
					y = 1;

				for(ix = x - 1; ix <= x+1; ix ++)
					for(iy = y - 1; iy <= y+1; iy ++)
						if(FoodSupply->IsSet(ix,iy))
							++ move_value;
				}

			if(move_value > hi_value)
				{
				hi_value = move_value;
				move = i;
				}
			else
				if((move_value == hi_value) &&
					     (Movement[i] >= Movement[move]))
					if((Movement[i] > Movement[move])
						   ||(RandVal(2) == 1))
						move = i;
			}
		}
	else
		{
		unsigned char weight = Movement[0];
		m = RandVal(MoveCount);

		move = 0;

		while(m > weight)
			{
			++ move;
			weight += Movement[move];
			}
		}
	if((move == 0) || (move == 2) || (move == 5) || (move == 7))
		Energy -= 5;
	else
		Energy -= 3;

	// did it die?
	if((Age == MaxAge) || (Energy <= 0))
		return 1;

	newx = PosX + MoveTable[move][0];
	newy = PosY + MoveTable[move][1];

	Erase();

	PosX = newx;
	PosY = newy;

	if(PosX < 1)
		PosX = MaxX;
	if(PosX > MaxX)
		PosX = 1;
	if(PosY < 1)
		PosY = MaxY;
	if(PosY > MaxY)
		PosY = 1;

	for(x = PosX - 1; x <= PosX + 1; ++x)
		for(y = PosY - 1; y <= PosY + 1; ++y)
			if(FoodSupply->IsSet(x,y))
				{
				Energy += FoodValue;
				FoodSupply->Exclude(x,y);
				}
	Draw();

	return 0;
}

void Grazer :: Draw()
	{
	int x,y;
	COLORREF c;

	switch( Sense )
		{
		case 0:
			c = RGB(255, 255, 0);
			break;
		case 1:
			c = RGB(255, 150, 255);
			break;
		default:
			c = RGB(255, 255, 255);
			break;
		}

	for(x = PosX -1; x <= PosX + 1; ++x)
		for(y = PosY - 1; y <= PosY + 1; ++y)
			SetPixel(hDC, x, y, c);
	}


void Grazer :: Erase()
	{
	int x,y;
	for(x = PosX -1; x <= PosX + 1; ++x)
		for(y = PosY - 1; y <= PosY + 1; ++y)
			SetPixel(hDC, x, y, RGB(0, 0, 0));
	}


void Grazer :: SetValues( int maxage, int repage, int maxeng, int repeng, int fv )
	{
	MaxAge    = maxage;	// 7 default
	ReproAge  = repage;	// 2 default
	MaxEnergy = maxeng;	// 600 default
	RepEnergy = repeng;	// 100 default
	FoodValue = fv;		// 150 default
	}

void Grazer :: Empty()
	{
	Creature :: Empty();
	Count = 0;
	}

// End of file