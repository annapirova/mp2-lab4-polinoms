#pragma once

#include "iostream"
#include "monom.h"
using namespace std;

template<typename T>
struct node {
	T val;
	node<T>* next;
public:
	node(T x) {
		val = x;
		next = nullptr;
	};
	node(const node& n) {
		val = n.val;
		next = new node(n.next);
	}
	friend ostream& operator<<(ostream& out, const node<T>& n) {
		out << val;
		return out;
	};
	bool operator<(const node& n) {
		if (val < n.val)
			return true;
		else
			return false;
	}	
};



template<typename T>
class list {
protected:
	node<T>* first;
	//node<T> *tail;
public:
	list<T>();
	list<T>(const list<T>& l);
	void push_front(T x);
	void push_back(T x);
	void push_after(T x, T afr_value);
	void push_before_condition(T x) {};
	void deleatfirst();
	~list<T>();
	T& pop_front();
	void inverse() {};
	void erace(T x);
	list& operator=(const list& l);
	bool operator==(const list& l) const;
};


template<>
bool list<Monom>::operator==(const list& l) const{
	node<Monom>* tmp = first;
	node<Monom>* tmpl = l.first;
	while (tmp && tmpl) {
		if (tmp->val.coef == 0 && tmpl->val.coef == 0) {
			tmp = tmp->next;
			tmpl = tmpl->next;
			continue;
		}
		else if (tmp->val.coef == 0 && tmpl->val.coef != 0) {
			tmp = tmp->next;
			continue;
		}
		else if (tmpl->val.coef == 0 && tmp->val.coef != 0) {
			tmpl = tmpl->next;
		    continue;
		}
		if (tmp->val != tmpl->val)
			return false;
		tmp = tmp->next;
		tmpl = tmpl->next;
			
	}
}

template <typename T>
list<T>::list<T>() {
	first = nullptr;
}

template <typename T>
list<T>::list<T>(const list<T>& l) {
	if (l.first) {
		first = new node<T>(l.first->val);
		node<T>* tmp = first;
		node<T>* tmpl = l.first;
		while (tmpl->next) {
			tmp->next = new node<T>(tmpl->next->val);
			tmp = tmp->next;
			tmpl = tmpl->next;
		}
	}
	else
		first = nullptr;
}

template<typename T>
list<T>& list<T>::operator=(const list<T>& l){
	
	while (first)
		deleatfirst();
	
	if (l.first) {
		first = new node<T>(l.first->val);
		node<T>* tmp = first;
		node<T>* tmpl = l.first;
		while (tmpl->next) {
			tmp->next = new node<T>(tmpl->next->val);
			tmp = tmp->next;
			tmpl = tmpl->next;
		}
	}
	else
		first = nullptr;
	return *this;
}


//template<>
//void list<Monom>::push_before_condition(Monom x){
//		node<Monom>* tmp = first;
//		node<Monom>* nnode = new node<Monom>(x);
//		node<Monom>* tmp_prev = tmp;
//		while (tmp->next != nullptr && tmp->val < nnode->val ) {
//			tmp_prev = tmp;
//			tmp = tmp->next;
//		}
//		while (tmp->next != nullptr && tmp->val < nnode->val && tmp->val.getx() < nnode->val.getx() && tmp->val.gety() < nnode->val.gety() && tmp->val.getz() < nnode->val.getz()) {
//			tmp_prev = tmp;
//			tmp = tmp->next;
//		}
//		if (tmp->val == nnode->val) {
//			if (tmp->next == nullptr && tmp->val < nnode->val) {
//				push_back(nnode->val + tmp->val);
//				tmp_prev->next = nnode;
//				return;
//			}
//			else if (tmp_prev == tmp) {
//				push_front(nnode->val + tmp->val);
//				first->next = tmp->next;
//				return;
//			}
//			nnode->val = nnode->val + tmp->val;
//			tmp_prev->next = nnode;
//			nnode->next = tmp->next;
//			
//			return;
//		}
//		if (tmp->next == nullptr && tmp->val < nnode->val) {
//			push_back(x);
//			return;
//		}
//		else if(tmp_prev == tmp){
//			push_front(x);
//			return;
//		}
//	    tmp_prev->next = nnode;
//		nnode->next = tmp;
//		while (first && first->val.coef)
//			deleatfirst();
//}


template<>
void list<Monom>::push_before_condition(Monom x) {
	node<Monom>* tmp = first;
    node<Monom>* nnode = new node<Monom>(x);
	node<Monom>* prev = tmp;
	while (tmp && tmp->val.degree < nnode->val.degree) {
		prev = tmp;
		tmp = tmp->next;
	}
	if (!tmp) {
		push_back(x);
		return;
	}
	if (nnode->val.degree == tmp->val.degree) {
		node<Monom>* sum = new node<Monom>(nnode->val + tmp->val);
		sum->next = tmp->next;
		tmp = sum;
	}
	else {
		prev->next = nnode;
		nnode->next = tmp;
	}
}



template<>
void list<Monom>::erace(Monom x) {
	node<Monom>* tmp = first;
	if (first->val == x) {
		tmp->val = tmp->val - x;
		if (tmp->val.getcoef() == 0)
			deleatfirst();
		return;
	}
	while (tmp->next != nullptr && tmp->next->val.getd() != x.getd()) {
		tmp = tmp->next;
	}
	tmp->next->val = tmp->next->val - x;
	if (tmp->val.getcoef() == 0) {
		tmp->next = tmp->next->next;
	}
}


template<typename T>
void list<T>::push_front(T x) {
	node<T>* tmp = first;
	first = new node<T>(x);
	first->next = tmp;
}


template<typename T>
void list<T>::push_back(T x) {
	node<T>* nnode = new node<T>(x);
	if (first == nullptr)
		first = nnode;
	else {
		node<T>* tmp = first;
		while (tmp->next != nullptr) {
			tmp = tmp->next;
		}
		tmp->next = nnode;
	}
}

template<typename T>
void list<T>::push_after(T x, T after_value) {
		node<T>* nnode = new node<T>(x);
		node<T>* tmp = first;
		while (tmp->val != after_value && tmp->next != nullptr) {
			tmp = tmp->next;
		}
		if (tmp == nullptr)
			return;
		node<T>* tmp_skp = (tmp->next);
		tmp->next = nnode;
		nnode->next = tmp_skp;
}
template<typename T>
void list<T>::deleatfirst() {
	if (first) {
		node<T>* tmp = first;
		first = first->next;
		delete tmp;
	}
	else {
		first = nullptr;
		return;
	}
}

template<typename T>
T& list<T>::pop_front()
{
	return first->val;
}

template<typename T>
void list<T>::erace(T x)
{
	node<T>* tmp = first;
	if (tmp == x) {
		deleatfirst();
		return;
	}
	while (tmp->next && tmp->next->val != x) {
		tmp = tmp->next;
	}
	if (tmp->next == nullptr)
		return;
	tmp->next = tmp->next->next;
}




template<typename T>
list<T>::~list() {
	while (first)
		deleatfirst();
}





