#ifndef LIST_H
#define LIST_H

#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include "defs.h"


using namespace std;

template <class T>
class List {

	public:
		//constructor
		List();
				
		//destructor
		~List();
		
		//other
		void clear();
		List<T>& operator+=(const T&);
		List<T>& operator-=(const T&);
		const T& operator[](int index) const;
		T& operator[](int index);
		int getSize() const;
		bool isFull() const;
	
	private:
		int numElements;
		T* elements;
	
};

#include "List.cc"
#endif