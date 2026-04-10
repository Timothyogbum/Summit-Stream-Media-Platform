#ifndef SEARCH_H
#define SEARCH_H

#include <iostream>
#include <string>
#include "Talk.h"

using namespace std;

class Search {
	// TODO implement this
	friend ostream& operator<<(ostream&, const Search&);
	public:
		virtual ~Search(){};
		virtual bool matches(const Talk*)  const= 0;
		virtual void print(ostream& ost) const = 0;
	
};

class S_Search: virtual public Search{
	public:
		S_Search(const string& speaker);
		virtual ~S_Search(){};

		virtual bool matches(const Talk* talk) const;
		virtual void print(ostream& ost) const;

	protected:
		string speaker;
};

class K_Search: virtual public Search{
	public:
		K_Search(const string& keyword);
		virtual ~K_Search(){};

		virtual bool matches(const Talk* talk) const;
		virtual void print(ostream& ost) const;

	protected:
		string keyword;
};

class SK_Search: virtual public K_Search, virtual public S_Search{
	public:
		SK_Search(const string& speaker, const string& keyword);
		virtual ~SK_Search(){};

		virtual bool matches(const Talk* talk) const;
		virtual void print(ostream& ost) const;
};


#endif