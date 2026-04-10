#ifndef SUMMITSTREAM_H
#define SUMMITSTREAM_H

#include <iostream>
#include <string>
#include "Talk.h"
#include "List.h"
#include "Search.h"

using namespace std;

class SummitStream {
		
	public:
		//constructors
		SummitStream();

		//destructor
		~SummitStream();

		bool addTalk(Talk*);

		const List<Talk*>& getAllTalks();
		
		void getTalks(const Search& search, List<Talk*>& talks);
		

		
	
	private:
		// all conferences
		List<Talk*> talks;
		
	
};
#endif