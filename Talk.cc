
#include "Talk.h"
#include <sstream>

Talk::Talk(const string& title, const string& speaker, const string& keywords, const string& audio, const string& video):speaker(speaker), title(title), audio(audio), keywords(keywords), video(video){
}


void Talk::print(ostream& ost) const{
    ost << "Title       : "<<title<<endl;
	ost << "Speaker     : "<<speaker<<endl;
	ost << "Keywords    : "<<keywords<<endl;
}

ostream& operator<<(ostream& ost, const Talk& s){
	s.print(ost);
	return ost;
}


