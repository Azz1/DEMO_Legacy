// CREATURE.HPP

#if !defined(_CREATURE_HPP)
#define _CREATURE_HPP 1
#include "WorkList.hpp"

class Creature
	{
	protected:
		int Energy;
		int Age;
		int AgeRep;

		int PosX,PosY;

	public:
		// public list of all creatures
		static WorkList CList;
		static HDC	hDC;

		// constructor
		Creature(HDC hdc, int e,int x,int y);

		static  void Empty();

		virtual int Move() = 0;

		virtual void Draw() = 0;

		virtual void Erase() = 0;
	};

#endif
