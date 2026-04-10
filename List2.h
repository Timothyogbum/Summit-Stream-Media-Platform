#ifndef LIST2_H
#define LIST2_H

#include <iostream>
#include <string>
#include "defs.h"

using namespace std;

template <class T>
class List2 {

	public:
		//constructor
		List2();
				
		//destructor
		~List2();
		
		//add to the back of the array
		List2<T>& operator+=(const T&);
		
		// return the element at the index, if index out of bounds throw an exception
		// (any exception is fine, you can throw a string or an int or whatever you want)
		const T& operator[](int index) const;
		T& operator[](int index);


		int getSize() const;
		bool isFull() const;
	
	private:
		int numElements;
		T* elements;
	
};

#include "List2.cc"
#endif