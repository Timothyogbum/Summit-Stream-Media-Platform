#include "List.h"
#include "Talk.h"

// We are telling the compiler what classes it should generate.

// On the final exam, you will not have the source code for the List class.
template class List<Talk*>;

template <class T>
List<T>::List(){
	elements = new T[MAX_ARRAY];
	numElements = 0;
}

template <class T>
List<T>::~List(){
	delete [] elements;
}

template <class T>
void List<T>::clear(){ numElements = 0; }

template <class T>
List<T>& List<T>::operator+=(const T& t){
	if (numElements >= MAX_ARRAY)   return *this;
  	elements[numElements++] = t;
	return *this;
}

template <class T>
List<T>& List<T>::operator-=(const T& t){
	int index = 0;
	while (index < numElements){
		if (t == elements[index]){
			--numElements;
			break;
		}
		++index;
	}

	while (index < numElements){
		elements[index] = elements[index + 1];
		++index;
	}
	return *this;
}

template <class T>
int List<T>::getSize() const{
	return numElements;
}

template <class T>
bool List<T>::isFull() const {
	return numElements >= MAX_ARRAY;
}

template <class T>
const T& List<T>::operator[](int index) const{
	if (index < 0 || index >= numElements) {
		cerr<<"List index out of bounds"<<endl;
		exit(1);
	}
	return elements[index];
}

template <class T>
T& List<T>::operator[](int index){
	if (index < 0 || index >= numElements) {
		cerr<<"List index out of bounds"<<endl;
		exit(1);
	}
	return elements[index];
}


template <class T>
ostream& operator<<(ostream& output, const List<T>& arr){
	for (int i = 0; i < arr.size; ++i){
		output<<arr.elements[i]<<endl;
	}
	return output;
}
