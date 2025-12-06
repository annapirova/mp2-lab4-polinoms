// класс Полином - упорядоченный односвязный список Мономов
// поддерживает операции Печать, Вставка монома, Удаление монома,  
// Поиск монома, Сложение полиномов(слияние упорядоченных списков), 
// Умножение полиномов

#pragma once


#include "monom.h"
#include "Tlist.h"
#include <iostream>
using namespace std;



class polynom: private list<Monom> {
	using list<Monom>::first;
public:
	polynom() : list<Monom>() { first = new node<Monom>( Monom(0, 0, 0, 0)); };
	polynom(const polynom& p);
	void clear();
	void add(const Monom& m);
	friend ostream& operator<<(ostream& out, const polynom& p);
	polynom operator+(const polynom& p);
	void remove(const Monom& m);
	polynom operator-(const polynom& p);
	polynom operator*(const polynom& p);
	polynom operator*(const Monom& m);
	polynom& operator=(const polynom& p);
};

polynom::polynom(const polynom& p): list<Monom>(p) {
}

void polynom::clear() {
	//list<Monom>::
	//while (first) {
	//	deleatfirst();
	//}
}
void polynom::add(const Monom& m) {
	if (!first) {
		push_front(m);
	}
	else
		push_before_condition(m);
		
}
void polynom::remove(const Monom& m){
	if (!first)
		return;
	erace(m);
}


//////переделать

//polynom polynom::operator+(const polynom& p) {
//	polynom res(*this);
//	node<Monom>* tmp = p.first;
//	while (tmp->next) {
//		res.add(tmp->val);
//		tmp = tmp->next;
//	}
//	res.add(tmp->val);
//	return res;
//}

//polynom polynom::operator+(const polynom& p) {
//	polynom res(*this);
//	node<Monom>* tmp1 = first;
//	node<Monom>* tmp2 = p.first;
//	node<Monom>* tmp_res = res.first;
//	while (tmp1->next && tmp2->next) {
//		if (tmp1->val < tmp2->val) {
//			//res.push_back(tmp1->val);
//			tmp_res->next = tmp1;
//			tmp1 = tmp1->next;
//			tmp_res = tmp_res->next;
//		}
//		else if (tmp1->val == tmp2->val) {
//			Monom m(0,0,0,0);
//			node<Monom>* sum = new node<Monom>(m);
//			sum->val = tmp1->val + tmp2->val;
//			tmp_res->next = sum ;
//			tmp1 = tmp1->next;
//			tmp2 = tmp2->next;
//			tmp_res = tmp_res->next;
//		}
//		else {
//			tmp_res->next = tmp2;
//			tmp2 = tmp2->next;
//			tmp_res = tmp_res->next;
//		}
//	}
//	while (tmp1->next || tmp2->next) {
//		if (tmp1->next && !(tmp2->next)) {
//			tmp_res->next = tmp1;
//			tmp1 = tmp1->next;
//			tmp_res = tmp_res->next;
//		}
//		else if (!tmp1->next && tmp2->next) {
//			tmp_res->next = tmp2;
//			tmp2 = tmp2->next;
//			tmp_res = tmp_res->next;
//		}
//	}
//	return res;
//}


polynom polynom::operator+(const polynom& p) {
	if (first && !p.first)
		return *this;
	else if(!first && p.first)
		return p;
	polynom res;
	node<Monom>* tmp1 = first;
	node<Monom>* tmp2 = p.first;
	node<Monom>* tmp_res = res.first;
	do {
		if (tmp1->val < tmp2->val) {
			//Monom n(tmp1->val);
			tmp_res->next = new node<Monom>(Monom(tmp1->val));
			tmp1 = tmp1->next;
			tmp_res = tmp_res->next;
		}
		else if (tmp1->val == tmp2->val) {
			Monom m(0,0,0,0);
			node<Monom>* sum = new node<Monom>(m);
			sum->val = tmp1->val + tmp2->val;
			tmp_res->next = sum ;
			tmp1 = tmp1->next;
			tmp2 = tmp2->next;
			tmp_res = tmp_res->next;
		}
		else {
			tmp_res->next = new node<Monom>(Monom(tmp2->val));
			tmp2 = tmp2->next;
			tmp_res = tmp_res->next;
		}
	} while (tmp1 && tmp2);
	do{
		if (tmp1 && !(tmp2)) {
			tmp_res->next = new node<Monom>(Monom(tmp1->val));
			tmp1 = tmp1->next;
			tmp_res = tmp_res->next;
		}
		else if (!tmp1 && tmp2) {
			tmp_res->next = new node<Monom>(Monom(tmp2->val));
			tmp2 = tmp2->next;
			tmp_res = tmp_res->next;
		}
	} while (tmp1 || tmp2);
	deleatfirst();
	return res;
}




polynom polynom::operator-(const polynom& p){
	polynom res(*this);
	node<Monom>* tmp = p.first;
	while (tmp->next) {
		res.remove(tmp->val);
		tmp = tmp->next;
	}
	res.remove(tmp->val);
	return res;
}

ostream& operator<<(ostream& out, const polynom& p)
{
	if (!p.first) {
		out << 0;
		return out;
	}
	node<Monom>* tmp = p.first;
	while (tmp->next != nullptr) {
		if (tmp->next->val.coef < 0)
			cout << tmp->val << " - ";
		else
			cout << tmp->val << " + ";
		tmp = tmp->next;
	}
	cout << tmp->val;
	return out;
};

polynom& polynom::operator=(const polynom& p){
	list<Monom>::operator=(p);
	return *this;
}


polynom polynom::operator*(const Monom& m)
{
	polynom res(*this);
	node<Monom>* tmp = res.first;
	while (tmp->next) {
		tmp->val = tmp->val * m;
		tmp = tmp->next;
	}
	tmp -> val = tmp->val * m;
	return res;
}


polynom polynom::operator*(const polynom& p)
{
	polynom res, r;
	Monom m;
	res.add(m);
	node<Monom>* tmp = p.first;
	while (tmp != nullptr) {
		r = (*this) * tmp->val;
		res = res + r;
		tmp = tmp->next;
	}
	while (res.first->val.coef == 0)
		res.deleatfirst();
	return res;
}