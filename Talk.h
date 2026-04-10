#ifndef TALK_H
#define TALK_H

#include <iostream>
#include <string>

using namespace std;

class Talk  {
	friend ostream& operator<<(ostream&, const Talk&);	
	public:
		//constructors
		Talk(const string& title, const string& speaker, const string& keywords, const string& audio, const string& video = "videos/batman.txt");
		const string& getSpeaker()const {return speaker;}
		const string& getTitle()const {return title;}
		
		const string& getAudio()const {return audio;}
		const string& getVideoFile()const {return video;}

		bool contains(const string& keyword) const{
			return keywords.find(keyword) != string::npos;
		}
		
		void print(ostream&) const;
	
	private:
		string speaker;
		string title;
		string keywords;
		string audio;
		string video;
};
#endif