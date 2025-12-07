// класс или структура Монома (double коэффициент, целая свернутая степень)
#pragma once

#include<iostream>
using namespace std;

typedef unsigned short int ui;
class Monom {
public:
	double coef;
	ui degree;
	Monom(double c=0, ui x=0, ui y = 0, ui z = 0) : coef(c){
		degree = x * 400 + y * 20 + z;
	};
	Monom(const Monom& m) {
		coef = m.coef;
		degree = m.degree;
	}
	bool operator<(Monom& m) {
		if (getx() + gety() + getz() < m.getx() + m.gety() + m.getz())
			return true;
		return false;
	};
	bool operator>(Monom& m) {
		if (getx() + gety() + getz() > m.getx() + m.gety() + m.getz())
			return true;
		return false;
	};
	bool operator!=(const Monom& m) {
		if (coef != m.coef && degree != m.degree)
			return true;
		else
			return false;
	}
	const bool operator==(const Monom& m) const{
		if (coef == m.coef && degree == m.degree)
			return true;
		else
			return false;
	}
	double getcoef() {
		return coef;
	}
	ui getx() const{
		return degree / 400;
	}
	ui gety() const{
		return (degree % 400) / 20;
	}
	ui getz() const{
		return degree % 20;
	}
	ui getd() {
		return degree;
	}
	friend ostream& operator<<(ostream& out, Monom& m) {
		if (m.coef == 0)
			return out;
		if (m.coef != 0 && m.coef != 1 && m.coef > 0)
			out << m.coef;
		else if (m.coef != 0 && m.coef != 1 && m.coef < 0)
			out << m.coef * (-1);
		if (m.getx() != 0)
			out << "x" << m.getx();
		if(m.gety() != 0)
			out << "y" << m.gety();
		if (m.getz() != 0)
			out << "z" << m.getz();
		return out;
	}
	Monom operator+(const Monom& m) {
		if (degree != m.degree)
			throw length_error ("different degree of monoms");
		Monom res(0, getx(), gety(), getz());
		res.coef = coef + m.coef;
		return res;
	}
	Monom operator-(const Monom& m) {
		if (degree != m.degree)
			throw length_error("different degree of monoms");
		Monom res(0, getx(), gety(), getz());
		res.coef = coef - m.coef;
		return res;
	}
	Monom operator*(const Monom& m) {
		if (400 * (getx() + m.getx()) + 20 * (gety() + m.gety()) + getz() + m.getz() >= 65536)
			throw length_error("NO");
		Monom res(coef * m.coef, getx() + m.getx(), gety() + m.gety(), getz() + m.getz());
		return res;

	}
};

