#ifndef TESTCONTROL_H
#define TESTCONTROL_H

#include <iostream>
#include <string>
#include <random>
#include <unordered_set>
#include <sstream>
#include "SummitStream.h"
#include "View.h"
#include "Tester.h"
#include "SearchFactory.h"
#include "List2.h"


using namespace std;

class TestControl {
		
	public:
		void launch();
	
	private:
		void initWithTalks(SummitStream& summitStream, vector<string>& titles, vector<string>& speakers, 
			vector<string>& keywords, vector<string>& audio);
		
        int testConstList(const List2<int>&);
        int testListTemplate();
        float testPrintSearch();
		int testAddTalks();
		int testGetTalksBySpeaker();
		int testGetTalksByKeyword();
		int testGetTalksBySpeakerOrKeyword();
		int testPlayCurrentTalks();
		int test2to7AndMark();
        int test1to7AndMark();

		

		View view;
		Tester tester;
		SearchFactory pf;	

		const vector<string> allSpeakers = {"Brad Pitt", 
                                  "Angelina Jolie", 
                                  "Leonardo DiCaprio", 
                                  "Scarlett Johansson", 
                                  "Tom Hanks", 
                                  "Meryl Streep", 
                                  "Johnny Depp", 
                                  "Jennifer Lawrence", 
                                  "Robert Downey Jr.", 
                                  "Emma Stone", 
                                  "Will Smith", 
                                  "Natalie Portman"};

		const vector<string> allKeywords = {"C++", 
                                  "memory management", 
                                  "allocators", 
                                  "templates", 
                                  "generic programming", 
                                  "concurrency", 
                                  "profiling", 
                                  "performance optimization", 
                                  "AI", 
                                  "machine learning", 
                                  "deep learning", 
                                  "neural networks", 
                                  "systems", 
                                  "garbage collection",
                                  "robotics"};
		

		
	
};
#endif