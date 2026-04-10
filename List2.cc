#include "List2.h"
#include "Talk.h"

// do not remove these two lines, 
// they are needed to compile the List2 object file
// We are telling the compiler what classes it should generate.
template class List2<int>;
template class List2<string>;
template class List2<Talk*>;

// TODO complete all functions. Note that, on the final, you will 
// not have the source code for the List class to copy from. 
// So make sure you understand how to implement this. 

template <class T>
List2<T>::List2() : numElements(0){
	elements = new T[MAX_ARRAY];
}

template <class T>
List2<T>::~List2(){
	delete [] elements;
}


template <class T>
List2<T>& List2<T>::operator+=(const T& t){
	if (!isFull()){
		elements[numElements] = t;
		numElements++;
	}
	return *this;
}


template <class T>
int List2<T>::getSize() const{
	return numElements;
}

template <class T>
bool List2<T>::isFull() const {
	if (numElements == MAX_ARRAY){
		return true;
	} else {
	return false;
	}	
}

template <class T>
const T& List2<T>::operator[](int index) const{
	if (index < 0 || index >= numElements){
		throw "Index Out Of Bounds";
	}
	return elements[index];
}

template <class T>
T& List2<T>::operator[](int index){
	if (index < 0 || index >= numElements){
		throw "Index Out Of Bounds";
	}
	return elements[index];
}
