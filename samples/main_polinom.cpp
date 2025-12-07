#include "polinom.h"
#include "Tlist.h"
#include <iostream>
//using namespace std;

void main()
{
	polynom p;
	Monom h(1, 2, 4 , 1), g(1, 2, 4 , 5), l(1, 2 , 4, 1), k(1, 2, 3, 1) , bi(1, 1, 1, 1) ;
	p.add(k);
	p.add(g);

	polynom x;

	//std::cout << x;

	p.add(l);
	p.add(h);
	p.add(k);
	p.add(g);
	p.add(bi);
	polynom p2(p);
	x = p2 * p;
	std::cout << x ;

//	cout << p * p;

//	list<Monom> l;
//	l.deleatfirst();
//	l.push_front();

}